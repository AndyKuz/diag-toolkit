#include "parse.h"
#include "regdev.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static int resolve_reg(const char *stdin_regval, const char **reg_name, uint32_t *reg_off, bool *reg_ro) {
    /* stdin_regval can be a register value name or an offset*/
    uint32_t stdin_regoff;
    if (parse_u32(stdin_regval, &stdin_regoff) < 0) { // stdin is not a valid #, could be valid string, check
        for (size_t i = 0; i < regdev_nregs; i++) {
            if (strcmp(stdin_regval, regdev_regs[i].name) == 0) {
                *reg_name = regdev_regs[i].name;
                *reg_off  = regdev_regs[i].off;
                *reg_ro   = regdev_regs[i].ro;
                return 0;
            }
        }
    } else { // stdin_reg is a valid number
        /* KUZ: stdin_reg can either be a offset to a register or can just be a random offset.
            If it is the latter we need to make sure we are not in a ro block.
        */
        for (size_t i = 0; i < regdev_nregs; i++) {
            if (regdev_regs[i].off == stdin_regoff) { // it's a register offset
                *reg_name = regdev_regs[i].name;
                *reg_off  = regdev_regs[i].off;
                *reg_ro   = regdev_regs[i].ro;
                return 0;
            } else if (regdev_regs[i].off > stdin_regoff) { // we are in btwn this register and the prev one
                *reg_name = "";
                *reg_off  = stdin_regoff;
                *reg_ro   = regdev_regs[i-1].ro; // we are in the previous register allocated bits 
                return 0;
            }
        }
    }
    return -1;
}


static int dump_regs(struct regdev *regmap) {
    for (size_t i = 0; i < regdev_nregs; i++) {
        struct reg_desc curr_reg = regdev_regs[i];
        fprintf(stderr, "0x%02x ", curr_reg.off); // offset
        fprintf(stderr, "%-10s ", curr_reg.name); // name
        
        uint32_t regval;
        if (reg_read32(regmap, curr_reg.off, &regval) < 0) {
            fprintf(stderr, "ERROR: could not read %s, %s\n", curr_reg.name, strerror(errno));
            return -1;
        }
        printf("0x%08x ", regval); // the 32 bit register value

        // now we print every fields value
        for (size_t j = 0; j < curr_reg.nfields; j++) {
            printf("%s=", curr_reg.fields[j].name); // field name

            uint32_t fieldval;
            if (field_read(regmap, &curr_reg, &curr_reg.fields[j], &fieldval) < 0) {
                fprintf(stderr, "ERROR: failed to read field %s, %s\n", curr_reg.fields[j].name, strerror(errno));
                return -1;
            }
            printf("%d ", fieldval); // field value decimal
        }
        printf("\n");
    }
    return 0;
}


static void usage(char *filename) {
    fprintf(stderr,
        "usage: %s [-f FILE] <command> [args]\n"
        "\n"
        "commands:\n"
        "  read    <REG | OFFSET>\n"
        "  write   <REG | OFFSET> <VALUE>\n"
        "  get     <REG.FIELD>\n"
        "  set     <REG.FIELD> <VALUE>\n"
        "  dump\n"
        "  scratch\n"
        "  poll    <REG.FIELD> <0 | 1> <TIMEOUT_MS>\n",
        filename);
}


int main(int argc, char **argv) {
    int   rc = 0;
    int   opt;
    bool  use_default_filepath = true;
    char *filepath = "/home/kuz/GIT/diag-toolkit/regdev.bin"; // default

    while ((opt = getopt(argc, argv, "+f:h")) != -1) {
        switch(opt) {
            case 'f':
                use_default_filepath = false;
                filepath = optarg;
                break;
            case 'h':
                usage(argv[0]);
                return 0;
        }
    }

    // open filepath and map it
    struct regdev regmap;
    if (regdev_open(&regmap, filepath) < 0) {
        fprintf(stderr, "ERROR: could not open/map filepath: %s, %s\n", filepath, strerror(errno));
        return -1;
    } 

    int arg_idx = use_default_filepath ? 1: 3; // idx changes if we passed in -f FILE or not
    if(strcmp(argv[arg_idx], "read") == 0) {
        const char *reg_name;
        uint32_t    reg_off;
        bool        reg_ro;
        if (resolve_reg(argv[arg_idx + 1], &reg_name, &reg_off, &reg_ro) < 0) {
            fprintf(stderr, "ERROR: invalid register or offset %s\n", argv[arg_idx + 1]);
            return -1;
        }

        uint32_t regval;
        if (reg_read32(&regmap, reg_off, &regval) < 0) {
            fprintf(stderr, "ERROR: could not read register at offset 0x%08x\n", reg_off);
            return -1;
        }

        if (reg_name[0] == '\0') { // reg is not mapped to a named register offset
            printf("0x%08x = 0x%08x\n", reg_off, regval);
        } else {
            printf("%s (0x%08x) =  0x%08x\n", reg_name, reg_off, regval);
        }
        return 0;

    } else if (strcmp(argv[arg_idx], "write") == 0) {

    } else if (strcmp(argv[arg_idx], "get") == 0) { 

    } else if (strcmp(argv[arg_idx], "set") == 0) {
    
    } else if (strcmp(argv[arg_idx], "dump") == 0) {
        dump_regs(&regmap);
    } else if (strcmp(argv[arg_idx], "scratch") == 0) {
        struct scratch_result res = {0};
        int ret = scratch_test(&regmap, &res);
        if (ret == -EIO) { // register write fail
            printf("scratch: FAIL \
                expected 0x%08x, \
                actual 0x%08x, \
                xor 0x%08x\n", \
                res.expected, \
                res.actual, \
                (res.expected ^ res.actual) \
            );
            rc = 1;
        } else if (ret == 0) { // pass
            printf("scratch: PASS\n");
        } else { // unbucketized fail
            fprintf(stderr, "ERROR: scratch failed, %s\n", strerror(errno));
            rc = 1;
        }
    } else if (strcmp(argv[arg_idx], "poll") == 0) {

    } else {
        fprintf(stderr, "Unknown argument %s\n", argv[arg_idx]);
        usage(argv[0]);
        rc = 2;
    }
    regdev_close(&regmap);
    return rc;
}
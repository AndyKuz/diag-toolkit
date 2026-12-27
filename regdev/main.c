#include "regdev.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int dump_regs(struct regdev *regmap) {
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

void usage(char *filename) {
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
        } else if (ret == 0) { // pass
            printf("scratch: PASS\n");
        } else { // unbucketized fail
            fprintf(stderr, "ERROR: scratch failed, %s\n", strerror(errno));
        }
    } else if (strcmp(argv[arg_idx], "poll") == 0) {

    } else {
        fprintf(stderr, "Unknown argument %s\n", argv[arg_idx]);
        usage(argv[0]);
        return -2;
    }
    return 0;
}
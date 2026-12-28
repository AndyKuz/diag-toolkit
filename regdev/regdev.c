#define _DEFAULT_SOURCE          /* ftruncate, clock_gettime: must be first */

#include "regdev.h"
#include "bits.h"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

int regdev_open(struct regdev *d, const char *path) {
    struct stat st;
    int    ret;

    int fd = open(path, O_RDWR | O_CREAT, 0644);
    if (fd < 0) {
        return -errno;
    }

    // we need size of fd in bytes
    ret = fstat(fd, &st);
    if (ret < 0) {
        close(fd);
        return -errno;
    }

    if (st.st_size == 0) { // file was just created, or we can assume so...
        ret = ftruncate(fd, REGDEV_SIZE);
        if (ret < 0) {
            close(fd);
            return -errno;
        }
    }

    size_t    len     = (size_t) REGDEV_SIZE;
    uint32_t *fd_addr = mmap(NULL, len, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (fd_addr == MAP_FAILED) {
        close(fd);
        return -errno;
    }

    if (st.st_size == 0) {
        // since file is new we will write VERSION_RESET_VAL
        fprintf(stderr, "size is 0 will update version register\n");
        uint32_t *version_addr = fd_addr + (REG_VERSION / 4);
        *version_addr = VERSION_RESET_VAL;
    }

    d->fd   = fd;
    d->size = len;
    d->base = fd_addr;
    return 0;
}

void regdev_close(struct regdev *d) {
    munmap(NULL, d->size);
    close(d->fd);
    d->fd   = -1;
    d->base = NULL;
}

/* Raw access by byte offset. Knows nothing about names or read-only registers. */
int reg_read32(struct regdev *d, uint32_t off, uint32_t *out)  {
    // ensure off is a viable value
    if ((off % 4) != 0) {   // must be a multiple of 4
        return -EINVAL;
    } else if (off > d->size) { // out of bounds
        return -EINVAL;
    }

    
    // off is in units of bytes; d->base is in units of 4 bytes
    volatile uint32_t *reg = d->base + (off / 4);
    *out = *reg;
    return 0;
}

int reg_write32(struct regdev *d, uint32_t off, uint32_t val) {
    // ensure off is a viable value
    if ((off % 4) != 0) {   // must be a multiple of 4
        return -EINVAL;
    } else if (off > d->size) { // out of bounds
        return -EINVAL;
    }

    // off is in units of bytes; d->base is in units of 4 bytes
    volatile uint32_t *reg = d->base + (off / 4);
    *reg = val;
    return 0;
}

/* Access by descriptor. Enforces read-only and value-fits-field. */
int field_read(struct regdev *d, const struct reg_desc *r, const struct field_desc *f, uint32_t *out) {
    int       ret;
    uint32_t  reg_val;

    ret = reg_read32(d, r->off, &reg_val);
    if (ret < 0) {
        return ret;
    }

    *out = get_field(reg_val, f->hi, f->lo);
    return 0;
}

int field_write(struct regdev *d, const struct reg_desc *r, const struct field_desc *f, uint32_t val) {
    int       ret;
    uint32_t  reg_val;
    uint32_t  mask;
    
    if (r->ro) { // read only!
        return -EACCES;
    }

    // check if val fits in the allocated space
    mask = make_mask((f->hi - f->lo), 0);
    fprintf(stderr, "mask = 0x%08x and val = 0x%08x\n", mask, val);
    if (val > mask) {
        return -ERANGE;
    } 

    // will use mask to clear the field first
    mask = make_mask(f->hi, f->lo);
    ret = reg_read32(d, r->off, &reg_val);
    if (ret < 0) {
        return ret;
    }

    uint32_t shifted_val = val << f->lo;
    uint32_t written_reg = (~mask & reg_val) | shifted_val;

    fprintf(stderr, "shifted val = 0x%08x\n", shifted_val);
    fprintf(stderr, "written_reg = 0x%08x\n", written_reg);

    ret = reg_write32(d, r->off, written_reg);
    if (ret < 0) {
        return ret;
    }
    return 0;
}

/* basic sleep function */
int sleep_ns(long ns) {
    struct timespec sleeper;
    sleeper.tv_nsec = ns;

    int ret = nanosleep(&sleeper, NULL);
    if (ret < 0) {
        return -errno;
    }
    return 0;
}

/* Wait until (reg & mask) is nonzero (want_set) or zero (!want_set). */
int poll_bit(struct regdev *d, uint32_t off, uint32_t mask, bool want_set, unsigned timeout_ms) {
    int       ret;
    uint32_t  reg_val;
    uint32_t  elapsed;
    struct    timespec start_time, curr_time;
    
    ret = clock_gettime(CLOCK_MONOTONIC, &start_time);
    if (ret < 0) {
        return -errno;
    }

    do {
        ret = reg_read32(d, off, &reg_val);
        if (ret < 0) {
            return ret;
        }

        fprintf(stderr, "regval = 0x%08x and mask = 0x%08x\n", reg_val, mask);
        uint32_t masked_reg_val = reg_val & mask;
        fprintf(stderr, "masked regval = 0x%08x\n", masked_reg_val);
        fprintf(stderr, "want set is %b\n", want_set);
        bool     is_set         =  (want_set & (masked_reg_val > 0));
        bool     is_cleared     =  (!want_set & (masked_reg_val == 0)); 
        if (is_set | is_cleared) {
            return 0;
        }

        // sleep 1ms to prevent spamming reads
        ret = sleep_ns(1000000);
        if (ret < 0) {
            return -errno;
        }

        // capture how much time has passed
        ret = clock_gettime(CLOCK_MONOTONIC, &curr_time);
        if (ret < 0) {
            return -errno;
        }
        
        elapsed = (curr_time.tv_sec - start_time.tv_sec) * 1000 + 
                    (curr_time.tv_nsec - start_time.tv_nsec) / 0.000001;
    } while(elapsed < timeout_ms); 
    
    fprintf(stderr, "TIMEOUT on reading, last value seen: {%d}\n", reg_val);
    return -ETIMEDOUT;
}

int write_n_verify_scratch(struct regdev *d, struct scratch_result *res, uint32_t value, uint32_t initial_scratch) {
    int      ret;
    int      final_rc;
    uint32_t readback_val;

    // write to scratch
    ret = reg_write32(d, REG_SCRATCH, value);
    if (ret < 0) {
        return -ret;
    }

    // readback write to confirm
    ret = reg_read32(d, REG_SCRATCH, &readback_val);
    if (ret < 0) {
        return -ret;
    }

    if (readback_val != value) { // write did not succeed
        res->expected = value;
        res->actual   = readback_val;
        final_rc = -EIO;
    } else {
        final_rc = 0;
    }
    
    // return SCRATCH's original value
    ret = reg_write32(d, REG_SCRATCH, initial_scratch);
    if (ret < 0) {
        return ret;
    }
    return final_rc;
}

/* 0 = pass, -EIO = mismatch (see *res), other -errno = access failed. */
int scratch_test(struct regdev *d, struct scratch_result *res) {
    /* KUZ: will test 68 patterns:
        - 0x0000000, 0xfffffffff, 0xa5a5a5a5, 0x5a5a5a5a
        - 32 patterns with a "walking 1"
        - 32 patterns with a "walking 0"
    */
    int      ret;
    uint32_t initial_scratch;
    
    // read initial state of SCRATCH
    ret = reg_read32(d, REG_SCRATCH, &initial_scratch);
    if (ret < 0) {
        return -errno;
    }

    // first test the initial 4 values
    ret = write_n_verify_scratch(d, res, 0x00000000u, initial_scratch);
    if (ret < 0) {
        return ret;
    }
    
    ret = write_n_verify_scratch(d, res, 0xffffffffu, initial_scratch);
    if (ret < 0) {
        return ret;
    }

    ret = write_n_verify_scratch(d, res, 0xa5a5a5a5u, initial_scratch);
    if (ret < 0) {
        return ret;
    }

    ret = write_n_verify_scratch(d, res, 0x5a5a5a5au, initial_scratch);
    if (ret < 0) {
        return ret;
    }

    uint32_t testing_val;
    // 32 patterns with a "walking 1"
    testing_val = 0x00000001u;
    for(int i = 0; i < 32; i++) {
        ret = write_n_verify_scratch(d, res, testing_val, initial_scratch);
        if (ret < 0) {
            return ret;
        }

        testing_val <<= 1;
    }

    // 32 patterns with a "walking 0"
    testing_val = 0x00000001u; // we will inverse it
    for(int i = 0; i < 32; i++) { 
        ret = write_n_verify_scratch(d, res, (~testing_val), initial_scratch);
        if (ret < 0) {
            return ret;
        }

        testing_val <<= 1;
    }
    return 0;
}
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

    if (st.size == 0) { // file was just created, or we can assume so...
        ret = ftruncate(fd, st.size);
        if (ret < 0) {
            close(fd);
            return -errno;
        }
    }

    size_t   len     = (size_t) st.st_size;
    uint32_t *fd_addr = mmap(NULL, len, PROT_NONE, MAP_SHARED, fd, 0);
    if (fd_addr == MAP_FAILED) {
        close(fd);
        return -errno;
    }

    if (st.size == 0) {
        // since file is new we will write VERSION_RESET_VAL
        uint32_t *version_addr = fd_addr + REG_VERSION;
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
    uint32_t *reg = d->base + (off / 4);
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
    uint32_t *reg = d->base + (off / 4);
    *reg = val;
    return 0;
}

/* Access by descriptor. Enforces read-only and value-fits-field. */
int field_read(struct regdev *d, const struct reg_desc *r, const struct field_desc *f, uint32_t *out) {
    int       ret;
    uint32_t *reg_val;

    ret = reg_read32(d, r->off, reg_val);
    if (ret < 0) {
        return ret;
    }

    *out = get_field(*reg_val, f->hi, f->lo);
    return 0;
}

int field_write(struct regdev *d, const struct reg_desc *r, const struct field_desc *f, uint32_t val) {
    int       ret;
    uint32_t *reg_val;
    
    if (r->ro) { // read only!
        return -EACCES;
    }

    uint32_t mask = ((f->hi - f->lo), 0); // 0 idxing the mask
    if (val > mask) {
        return -ERANGE;
    } 

    ret = reg_read32(d, r->off, reg_val);
    if (ret < 0) {
        return ret;
    }

    uint32_t shifted_val = val << f->lo;
    uint32_t written_reg = reg_val | shifted_val;

    ret = reg_write32(d, r->off, written_reg);
    if (ret < 0) {
        return ret;
    }
    return 0;
}

/* Wait until (reg & mask) is nonzero (want_set) or zero (!want_set). */
int poll_bit(struct regdev *d, uint32_t off, uint32_t mask,
             bool want_set, unsigned timeout_ms);

/* 0 = pass, -EIO = mismatch (see *res), other -errno = access failed. */
int scratch_test(struct regdev *d, struct scratch_result *res);
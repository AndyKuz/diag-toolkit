#ifndef REGDEV_H
#define REGDEV_H

#include "regs.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

struct regdev {
    int                fd;
    size_t             size;     /* bytes mapped */
    volatile uint32_t *base;     /* start of the register block */
};

/* All functions returning int: 0 on success, -errno on failure. */

int  regdev_open(struct regdev *d, const char *path);
void regdev_close(struct regdev *d);

/* Raw access by byte offset. Knows nothing about names or read-only registers. */
int reg_read32(struct regdev *d, uint32_t off, uint32_t *out);
int reg_write32(struct regdev *d, uint32_t off, uint32_t val);

/* Access by descriptor. Enforces read-only and value-fits-field. */
int field_read(struct regdev *d, const struct reg_desc *r,
               const struct field_desc *f, uint32_t *out);
int field_write(struct regdev *d, const struct reg_desc *r,
                const struct field_desc *f, uint32_t val);

/* Wait until (reg & mask) is nonzero (want_set) or zero (!want_set). */
int poll_bit(struct regdev *d, uint32_t off, uint32_t mask,
             bool want_set, unsigned timeout_ms);

/* What went wrong, filled in by scratch_test on a mismatch. */
struct scratch_result { 
    uint32_t expected;
    uint32_t actual;
};

/* 0 = pass, -EIO = mismatch (see *res), other -errno = access failed. */
int scratch_test(struct regdev *d, struct scratch_result *res);

#endif /* REGDEV_H */
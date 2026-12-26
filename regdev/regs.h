#ifndef REGS_H
#define REGS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define REGDEV_SIZE 4096u

/* ---- Register offsets ---- */
#define REG_CTRL     0x00
#define REG_STATUS   0x04
#define REG_LINK_CFG 0x08
#define REG_ERR_CNT  0x0C
#define REG_SCRATCH  0x10
#define RESERVED     0x14
#define REG_VERSION  0x20

/* ---- CTRL fields ---- */
#define CTRL_ENABLE_HI 0u
#define CTRL_ENABLE_LO 0u
#define CTRL_RESET_HI  1u
#define CTRL_RESET_LO  1u
#define CTRL_START_HI  2u
#define CTRL_START_LO  2u
#define CTRL_MODE_HI   7u
#define CTRL_MODE_LO   4u

/* ---- STATUS fields ---- */
#define STATUS_READY_HI 0u
#define STATUS_READY_LO 0u
#define STATUS_DONE_HI  1u
#define STATUS_DONE_LO  1u
#define STATUS_ERR_HI   2u
#define STATUS_ERR_LO   2u

/* ---- LINK_CFG fields ---- */
#define LINK_CFG_SPEED_HI 3u
#define LINK_CFG_SPEED_LO 0u
#define LINK_CFG_WIDTH_HI 9u
#define LINK_CFG_WIDTH_LO 4u

/* ---- ERR_CNT fields ---- */
#define ERR_CNT_COUNT_HI 15u
#define ERR_CNT_COUNT_LO 0u

/* ---- SCRATCH fields ---- */
#define SCRATCH_DATA_HI 31u
#define SCRATCH_DATA_LO 0u

/* ---- VERSION fields ---- */
#define VERSION_MAJOR_HI 31u
#define VERSION_MAJOR_LO 24u
#define VERSION_MINOR_HI 23u
#define VERSION_MINOR_LO 16u

/* ---- VERSION reset value ----*/
#define VERSION_RESET_VAL 0x01020000

struct field_desc {
    const char *name;
    unsigned    hi, lo;
};

struct reg_desc {
    const char               *name;
    uint32_t                  off;
    bool                      ro;
    const struct field_desc *fields;
    size_t                    nfields;
};

extern const struct reg_desc regdev_regs[];
extern const size_t          regdev_nregs;

struct dev_regs {
    volatile uint32_t ctrl;
    volatile uint32_t status;
    volatile uint32_t link_cfg;
    volatile uint32_t err_cnt;
    volatile uint32_t scratch;
    volatile uint8_t  reserved[12];
    volatile uint32_t version;
};

_Static_assert(offsetof(struct dev_regs, ctrl)     == REG_CTRL,     "CTRL offset");
_Static_assert(offsetof(struct dev_regs, status)   == REG_STATUS,   "STATUS offset");
_Static_assert(offsetof(struct dev_regs, link_cfg) == REG_LINK_CFG, "LINK_CFG offset");
_Static_assert(offsetof(struct dev_regs, err_cnt)  == REG_ERR_CNT,  "ERR_CNT offset");
_Static_assert(offsetof(struct dev_regs, scratch)  == REG_SCRATCH,  "SCRATCH offset");
_Static_assert(offsetof(struct dev_regs, reserved) == RESERVED,     "RESVERVED offset");
_Static_assert(offsetof(struct dev_regs, version)  == REG_VERSION,  "VERSION offset");

#endif

#include "regs.h"


static const struct field_desc ctrl_fields[] = {
    { "ENABLE", CTRL_ENABLE_HI, CTRL_ENABLE_LO },
    { "RESET",  CTRL_RESET_HI,  CTRL_RESET_LO },
    { "START",  CTRL_START_HI,  CTRL_START_LO },
    { "MODE",   CTRL_MODE_HI,   CTRL_MODE_LO },
};

static const struct field_desc status_fields[] = {
    { "READY", STATUS_READY_HI, STATUS_READY_LO },
    { "DONE",  STATUS_DONE_HI,  STATUS_DONE_LO },
    { "ERR",   STATUS_ERR_HI,   STATUS_ERR_LO },
};

static const struct field_desc link_cfg_fields[] = {
    { "SPEED", LINK_CFG_SPEED_HI, LINK_CFG_SPEED_LO },
    { "WIDTH", LINK_CFG_WIDTH_HI, LINK_CFG_WIDTH_LO },
};

static const struct field_desc err_cnt_fields[] = {
    { "COUNT", ERR_CNT_COUNT_HI, ERR_CNT_COUNT_LO },
};

static const struct field_desc scratch_fields[] = {
    { "DATA", SCRATCH_DATA_HI, SCRATCH_DATA_LO },
};

static const struct field_desc version_fields[] = {
    { "MAJOR", VERSION_MAJOR_HI, VERSION_MAJOR_LO },
    { "MINOR", VERSION_MINOR_HI, VERSION_MINOR_LO },
};

#define NFIELDS(x) (sizeof(x) / sizeof(x[0]))

const struct reg_desc regdev_regs[] = {
    { "CTRL",     REG_CTRL,     false, ctrl_fields,     NFIELDS(ctrl_fields) },
    { "STATUS",   REG_STATUS,   false, status_fields,   NFIELDS(status_fields) },
    { "LINK_CFG", REG_LINK_CFG, false, link_cfg_fields, NFIELDS(link_cfg_fields) },
    { "ERR_CNT",  REG_ERR_CNT,  true,  err_cnt_fields,  NFIELDS(err_cnt_fields) },
    { "SCRATCH",  REG_SCRATCH,  false, scratch_fields,  NFIELDS(scratch_fields) },
    { "VERSION",  REG_VERSION,  true,  version_fields,  NFIELDS(version_fields) },
};

const size_t regdev_nregs = NFIELDS(regdev_regs);
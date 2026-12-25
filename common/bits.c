#include "bits.h"

#include <stdio.h>

/*
    Taken from exercise diag-toolkit/drills/d03_fields.c
*/

/* Mask with bits hi..lo set (inclusive). Must work for hi = 31. */
uint32_t make_mask(unsigned hi, unsigned lo) {
    unsigned mask_len = hi - lo + 1;

    if (mask_len == 32) {  // edge case
        return 0xffffffffu;
    }
    // constructing the mask kernighan's trick thing
    uint32_t mask = (1u << mask_len) - 1u;

    // correctly placing the mask
    for(unsigned i = 0; i < lo; i ++) {
        mask <<= 1u;
    }
    return mask;
}

/* Return the value of bits hi..lo, shifted down to bit 0. */
uint32_t get_field(uint32_t reg, unsigned hi, unsigned lo) {
    /*
        Two steps:
        1. mask [hi, 0] bits w (& 0)
        2. >> bits lo times
    */

    uint32_t mask    = make_mask(hi, 0);
    uint32_t ret_reg = reg & mask;  // remove all bits above hi
    
    for(unsigned i = 0; i < lo; i++) {  // bit shift lo down to bit 0
        ret_reg >>= 1;
    }
    return ret_reg;
}

/* Return reg with bits hi..lo replaced by val. All other bits unchanged.
   val must fit in the field: assert it. */
uint32_t set_field(uint32_t reg, unsigned hi, unsigned lo, uint32_t val) {
    // assert val isn't too large for reserved bits;
    uint32_t val_assert_mask = ~(make_mask((hi - lo), 0));
    uint32_t val_masked      = val_assert_mask & val;
    if(0 != val_masked) {
        fprintf(stderr, "ERROR: val (0b%032b) does not fit into the space [%d, %d]\n", val, hi, lo);
    }

    // shift val into correct spot
    uint32_t shifted_val = val;
    for(unsigned i = 0; i < lo; i++) {
        shifted_val <<= 1; 
    }

    // OR val into the reg
    uint32_t clear_mask = make_mask(hi, lo);
    clear_mask = ~(clear_mask);
    uint32_t ret_reg    = (reg & clear_mask) | shifted_val;
    
    return ret_reg;
}
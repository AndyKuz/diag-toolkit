#include "bits.h"

#include <assert.h>
#include <stdint.h>
#include <stdio.h>

///
// KUZ: functions moved into common/bits.c
//

// /* Mask with bits hi..lo set (inclusive). Must work for hi = 31. */
// uint32_t make_mask(unsigned hi, unsigned lo) {
//     unsigned mask_len = hi - lo + 1;

//     if (mask_len == 32) {  // edge case
//         return 0xffffffffu;
//     }
//     // constructing the mask kernighan's trick thing
//     uint32_t mask = (1u << mask_len) - 1u;

//     // correctly placing the mask
//     for(unsigned i = 0; i < lo; i ++) {
//         mask <<= 1u;
//     }
//     return mask;
// }

// /* Return the value of bits hi..lo, shifted down to bit 0. */
// uint32_t get_field(uint32_t reg, unsigned hi, unsigned lo) {
//     /*
//         Two steps:
//         1. mask [hi, 0] bits w (& 0)
//         2. >> bits lo times
//     */

//     uint32_t mask    = make_mask(hi, 0);
//     uint32_t ret_reg = reg & mask;  // remove all bits above hi
    
//     for(unsigned i = 0; i < lo; i++) {  // bit shift lo down to bit 0
//         ret_reg >>= 1;
//     }
//     return ret_reg;
// }

// /* Return reg with bits hi..lo replaced by val. All other bits unchanged.
//    val must fit in the field: assert it. */
// uint32_t set_field(uint32_t reg, unsigned hi, unsigned lo, uint32_t val) {
//     // assert val isn't too large for reserved bits;
//     uint32_t val_assert_mask = ~(make_mask((hi - lo), 0));
//     uint32_t val_masked      = val_assert_mask & val;
//     if(0 != val_masked) {
//         fprintf(stderr, "ERROR: val (0b%032b) does not fit into the space [%d, %d]\n", val, hi, lo);
//     }

//     // shift val into correct spot
//     uint32_t shifted_val = val;
//     for(unsigned i = 0; i < lo; i++) {
//         shifted_val <<= 1; 
//     }

//     // OR val into the reg
//     uint32_t clear_mask = make_mask(hi, lo);
//     clear_mask = ~(clear_mask);
//     uint32_t ret_reg    = (reg & clear_mask) | shifted_val;
    
//     return ret_reg;
// }

int main(void) {
    /*
        TEST CASES WERE AI GENERATED!
    */

    /* make_mask */
    assert(make_mask(3, 0)   == 0x0000000Fu);
    assert(make_mask(9, 4)   == 0x000003F0u);
    assert(make_mask(15, 8)  == 0x0000FF00u);
    assert(make_mask(0, 0)   == 0x00000001u);
    assert(make_mask(31, 31) == 0x80000000u);
    assert(make_mask(31, 0)  == 0xFFFFFFFFu);   /* the trap */

    /* get_field */
    assert(get_field(0xDEADBEEFu, 31, 16) == 0xDEAD);
    assert(get_field(0xDEADBEEFu, 15, 0)  == 0xBEEF);
    assert(get_field(0xDEADBEEFu, 7, 4)   == 0xE);
    assert(get_field(0xDEADBEEFu, 31, 0)  == 0xDEADBEEFu);
    assert(get_field(0x12345678u, 9, 4)   == 0x27);

    /* set_field */
    assert(set_field(0, 9, 4, 0x5)                 == 0x00000050u);
    assert(set_field(0xFFFFFFFFu, 9, 4, 0)         == 0xFFFFFC0Fu);
    assert(set_field(0x12345678u, 15, 8, 0xAB)     == 0x1234AB78u);
    assert(set_field(0, 31, 28, 0xF)               == 0xF0000000u);
    assert(set_field(0xDEADBEEFu, 31, 0, 0x1234)   == 0x00001234u);

    /* Round trip: write then read gives back the value */
    uint32_t r = set_field(0xA5A5A5A5u, 13, 6, 0x3C);
    assert(get_field(r, 13, 6) == 0x3C);
    assert((r & ~make_mask(13, 6)) == (0xA5A5A5A5u & ~make_mask(13, 6)));  /* other bits untouched */

    puts("D3 PASS");
    return 0;
}
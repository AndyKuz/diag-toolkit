#include <assert.h>
#include <stddef.h>  // offsetof(..)
#include <stdint.h>
#include <stdio.h>

// struct examples [a, b, c] given by Claude.
struct a {
    uint8_t  x;
    uint32_t y;
    uint8_t  z;
};

struct b {
    uint8_t  x;
    uint64_t y;
    uint16_t z;
};

struct c {
    uint16_t v;
    uint8_t  w;
    uint32_t x;
    uint8_t  y;
    uint64_t z;
};
// end of struct examples

/* PREDICT: sizeof = ?  offsets: x=? y=? z=? ... for [a, b, c]

    Things to note first (on a typical x86-64 or ARM64 system):
        1. each member starts at an offset that is a MULTIPLE of its own alignment
        2. total size if rounded up to a multiple of the largest member

    struct a:
        uint8_t  x (1 byte)  -> takes byte 0
        uint32_t y (4 bytes) -> padding for bytes 1-3, takes bytes 4-7
        uint8_t  z (1 byte)  -> takes byte 8
        padding              -> total size so far is 9 bytes so we take bits 9-11 with padding
        TOTAL SIZE           =  12 bytes

    struct b:
        uint8_t  x (1 byte)  -> takes byte 0
        uint64_t y (8 bytes) -> padding for bytes 1-7, takes bytes 8-15
        uint16_t z (2 bytes) -> takes bytes 16-17
        padding              -> total size so far is 18 bytes, take 18-23 with padding
        TOTAL SIZE           =  24 bytes
        
    struct c:
        uint16_t v (2 bytes) -> takes bytes 0-1 
        uint8_t  w (1 byte)  -> takes byte 2
        uint32_t x (4 bytes) -> padding for byte 3, takes bytes 4-7
        uint8_t  y (1 byte)  -> takes byte 8
        uint64_t z (8 bytes) -> padding for bytes 9-15, takes bytes 16-23
        padding              -> not needed we are at 24 elements
        TOTAL SIZE           =  24 bytes
*/

/* TODO: reorder the fields of a, b and c to minimize padding.
   Same fields, same types, different order. PREDICT the new sizes. */
struct a_packed_by_order {
    uint32_t y;
    uint8_t  x;
    uint8_t  z;
};

struct b_packed_by_order {
    uint64_t y;
    uint16_t z;
    uint8_t  x;
};

struct c_packed_by_order {
    uint64_t z;
    uint32_t x;
    uint16_t v;
    uint8_t  w;
    uint8_t  y;
};

/* PREDICT: sizeof = ?  offsets: x=? y=? z=? ... for [a_packed_by_order, b_packed_by_order, c_packed_by_order]
    a_packed_by_order:
        uint32_t y (4 bytes) -> takes bytes 0-3
        uint8_t  x (1 byte)  -> takes byte 4
        uint8_t  z (1 byte)  -> takes byte 5
        padding              -> we are at size 6, add padding to byte 6-7
        TOTAL SIZE           =  8 bytes

    b_packed_by_order:
        uint64_t y (8 bytes) -> takes bytes 0-7
        uint16_t z (2 bytes) -> takes bytes 8-9
        uint8_t  x (1 byte)  -> takes byte 10
        padding              -> we are at 11 bytes, add padding to bytes 11-15
        TOTAL SIZE           =  16 bytes

    c_packed_by_order:
        uint64_t z(8 bytes) -> takes bytes 0-7 
        uint32_t x(4 bytes) -> takes bytes 8-11
        uint16_t v(2 bytes) -> takes bytes 12-13
        uint8_t  w(1 byte)  -> takes byte 14
        uint8_t  y(1 byte)  -> takes byte 15
        padding             -> we are at 16 bytes, no padding needed
        TOTAL SIZE          =  16 bytes
*/

/* Compiler-packed: no padding at all. PREDICT: sizeof = ? */
struct __attribute__((packed)) a_forced {
    uint8_t  x;
    uint32_t y;
    uint8_t  z;
};

/* PREDICT: sizeof = ?  offsets: x=? y=? z=? ... for [a_forced]

    No padding no multiple rule..just cram into memory (aka first available byte)

    uint8_t  x (1 byte)  -> take byte 0 
    uint32_t y (4 bytes) -> take bytes 1-4
    uint8_t  z (1 byte)  -> take byte 5
    padding              -> no padding
    TOTAL SIZE           =  6 bytes
*/

/* TODO: a register map for the fake device you'll build in P1.
   CTRL 0x00, STATUS 0x04, LINK_CFG 0x08, ERR_CNT 0x0C, SCRATCH 0x10,
   then a gap, then VERSION at 0x20.
   Hint: fill the gap with a reserved array. */
struct dev_regs {
    uint32_t ctrl;         // bytes 0-3
    uint32_t status;       // bytes 4-7
    uint32_t link_cfg;     // bytes 8-11
    uint32_t err_cnt;      // bytes 12-15
    uint32_t scratch;      // bytes 16-19
    uint8_t  reserved[12]; // bytes 20-31
    uint32_t version;      // bytes 32-35
};

/*
    !!!IMPORTANT!!!
    Everything below here is AI generated, except asserts for my PREDICT comment block above
*/

#define SHOW(type, field) \
    printf("  %-10s offset %2zu  size %zu\n", #field, offsetof(type, field), sizeof(((type *)0)->field))

int main(void) {
    printf("struct a: sizeof %zu\n", sizeof(struct a));
    SHOW(struct a, x); SHOW(struct a, y); SHOW(struct a, z);

    printf("struct b: sizeof %zu\n", sizeof(struct b));
    SHOW(struct b, x); SHOW(struct b, y); SHOW(struct b, z);

    printf("struct c: sizeof %zu\n", sizeof(struct c));
    SHOW(struct c, v); SHOW(struct c, w); SHOW(struct c, x); SHOW(struct c, y); SHOW(struct c, z);

    printf("reordered: a %zu, b %zu, c %zu\n",
           sizeof(struct a_packed_by_order), sizeof(struct b_packed_by_order),
           sizeof(struct c_packed_by_order));
    printf("forced packed a: %zu\n", sizeof(struct a_forced));

    /* TODO: once your predictions are written down, turn them into asserts, e.g.
       assert(sizeof(struct a) == ?);
       assert(offsetof(struct a, y) == ?);                                      */


    // KUZ asserts
    assert(sizeof(struct a) == 12);
    assert(sizeof(struct b) == 24);
    assert(sizeof(struct c) == 24);

    assert(sizeof(struct a_packed_by_order) == 8);
    assert(sizeof(struct b_packed_by_order) == 16);
    assert(sizeof(struct c_packed_by_order) == 16);

    assert(sizeof(struct a_forced) == 6);

    /* Register map must match the datasheet offsets exactly.
       _Static_assert fails at COMPILE time, before anything runs. */
    /* TODO: uncomment once dev_regs is written */
    _Static_assert(offsetof(struct dev_regs, ctrl)    == 0x00, "CTRL");
    _Static_assert(offsetof(struct dev_regs, status)  == 0x04, "STATUS");
    _Static_assert(offsetof(struct dev_regs, scratch) == 0x10, "SCRATCH");
    _Static_assert(offsetof(struct dev_regs, version) == 0x20, "VERSION");

    

    puts("D5 PASS");
    return 0;
}
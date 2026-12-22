#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <assert.h>


/* bit 0 <-> bit 31, bit 1 <-> bit 30, ... */ 
uint32_t reverse_bits(uint32_t x) {
    int      cnt;
    int      i;
    uint32_t reversed_x;

    cnt        = 0;
    reversed_x = 0;
    while (0 != x) {  // reverse bits while 0 != x
        cnt += 1;
        reversed_x = (x & 1u) | reversed_x;

        x >>= 1u;
        if (0 == x) {
            break;
        }
        reversed_x <<= 1u;
    }

    for (i = 0; i < (32 - cnt); i++) { // x is now 0 shift reversed_x the remaining
        reversed_x <<= 1u;
    }

    return reversed_x;
}

/* 0x1234 -> 0x3412 */
uint16_t bswap16(uint16_t x) {
    /*
        given   = 0b 00010010 00110100
        swapped = 0b 00110010 00010010 
    */
    int      i;
    uint16_t given_u_byte;  // original upper byte
    uint16_t given_l_byte;  // original lower byte
    uint16_t res_swapped;

    given_u_byte = x & 0xFF00;  // clear lower byte
    given_l_byte = x & 0x00FF;  // clear upper byte
    
    for(i = 0; i < 8; i++) { // switch places
        given_u_byte >>= 1;
        given_l_byte <<= 1;
    }

    res_swapped = (given_l_byte | given_u_byte);
    return res_swapped;
}

/* 0x12345678 -> 0x78563412 */
uint32_t bswap32(uint32_t x) {
    /*
        given  = 0b 00010010 00110100 01010110 01111000
        result = 0b 01111000 01010110 00110100 00010010 
    */
    int      i;
    uint32_t res_swapped;

    res_swapped = 0;
    for(i = 0; i < 4; i++) {
        res_swapped <<= 8;
        res_swapped |= (x & 0xFF);
        x >>= 8;
    }
    return res_swapped;
}

/* T8 bytes reversed */
uint64_t bswap64(uint64_t x) {
    int      i;
    uint64_t res_swapped;

    res_swapped = 0;
    for(i = 0; i < 8; i++) {
        res_swapped <<= 8;
        res_swapped |= (x & 0xFF);
        x >>= 8;
    }
    return res_swapped;
}

/* runtime check, no macros */
bool is_little_endian(void) {
    /*
        KUZ 12-22-26: 
        Endianess is the order in which each byte is stored in memory. Take
        our uint16_t example below, if this is a Big Endian system, byte 0xF0
        would be stored in the LOWER ADDRESS, if this is a Little Endian system
        byte 0xF0 would be stored in the HIGHER ADDRESS.
    */
    uint8_t  upper_byte;
    uint16_t checked_val;

    checked_val = 0xF033u; 

    upper_byte  = *((uint8_t *) &checked_val + 1u); 

    if(upper_byte == 0xF0) {
        return true;
    }
    return false;
}

int main(void) {
    /*
        TEST CASES WERE AI GENERATED!
    */

    /* reverse_bits */
    assert(reverse_bits(0x00000001u) == 0x80000000u);
    assert(reverse_bits(0x80000000u) == 0x00000001u);
    assert(reverse_bits(0x0000000Fu) == 0xF0000000u);
    assert(reverse_bits(0x00000000u) == 0x00000000u);
    assert(reverse_bits(0xFFFFFFFFu) == 0xFFFFFFFFu);
    assert(reverse_bits(0x12345678u) == 0x1E6A2C48u);
    assert(reverse_bits(reverse_bits(0xDEADBEEFu)) == 0xDEADBEEFu);

    /* byte swaps */
    assert(bswap16(0x1234) == 0x3412);
    assert(bswap32(0x12345678u) == 0x78563412u);
    assert(bswap64(0x1122334455667788ULL) == 0x8877665544332211ULL);
    assert(bswap32(bswap32(0xDEADBEEFu)) == 0xDEADBEEFu);

    /* cross-check against the compiler's built-ins (allowed in tests only) */
    assert(bswap32(0xCAFEF00Du) == __builtin_bswap32(0xCAFEF00Du));
    assert(bswap64(0x0123456789ABCDEFULL) == __builtin_bswap64(0x0123456789ABCDEFULL));

    /* endianness: compare your runtime check with gcc's compile-time answer */
    assert(is_little_endian() == (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__));
    printf("This machine is %s-endian\n", is_little_endian() ? "little" : "big");

    /* see the bytes in memory, lowest address first */
    uint32_t v = 0x12345678u;
    uint8_t *p = (uint8_t *)&v;
    for (int i = 0; i < 4; i++)
        printf("%p: %02x\n", (void *)(p + i), p[i]);

    puts("D4 PASS");
    return 0;
}
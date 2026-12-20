#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

// ah bitwise ops
// need to remember which systems are big and little endian and how to tell
//      "Endianness is the order a multi-byte value's bytes are stored in 
//      "memory: little-endian puts the least significant byte at the lowest
//      "address, and big-endian puts the most significant byte first." -Claude
//

/* cheat sheet!
    &   AND 1 when both bits are 1
    |   OR when at least one bit is 1
    ^   XOR 1 when they differ
    ~   NOT flip every bit
    <<  left shift  (endianess matters)
    >>  right shift (endianess matters)
*/

uint32_t set_bit(uint32_t x, unsigned n) {
    // assuming n is 0 idx'd
    if (n > 31) {
        fprintf(stderr, "ERROR: n must between [0, 31]\n");
        return x;
    }

    uint32_t mask = 1u << n;
    uint32_t res  = mask | x;
    return res;
} // set_bit(uint32_t x, unsigned n);

uint32_t clear_bit(uint32_t x, unsigned n) {
    // assuming n is 0 idx'd
    if (n > 31) {
        fprintf(stderr, "ERROR: n must between [0, 31]\n");
        return x;
    }

    /*
      0 & 1 -> 0
      0 & 0 -> 0
    */
    uint32_t mask = ~(1u << n); // ex. 0b11110111
    uint32_t res  = x & mask;
    return res;
} // clear_bit(uint32_t x, unsigned n);

uint32_t toggle_bit(uint32_t x, unsigned n) {
    // assuming n is 0 idx'd
    if (n > 31) {
        fprintf(stderr, "ERROR: n must between [0, 31]\n");
        return x;
    }

    /*
      1 ^ 0 -> 1
      1 ^ 1 -> 1
    */

    uint32_t mask = 1u << n;
    uint32_t res  = x ^ mask;
    return res;
} // toggle_bit(uint32_t x, unsigned n);

bool test_bit(uint32_t x, unsigned n) {
    // assuming n is 0 idx'd
    if (n > 31) {
        fprintf(stderr, "ERROR: n must between [0, 31]\n");
        return x;
    }

    uint32_t bit_val  = (x >> n) & 1u;

    return (bit_val == 1);
} // test_bit(uint32_t x, unsigned n);

unsigned popcount_loop(uint32_t x) {
    int cnt = 0;
    while(x != 0) {
        cnt += (x & 1u); // add LSB
        x >>= 1;         // shift number
    }
    return cnt;
} // popcount_loop(uint32_t x);

unsigned popcount_kernighan(uint32_t x) {
    // x     = 1010 1000
    // x - 1 = 1010 0111
    // "removes" the lowest set 1
    
    int cnt = 0; 
    while (x != 0) {
        cnt += 1;
        x &= (x - 1);
    }
    return cnt;
}

bool is_power_of_2(uint32_t x) {
    // if something is a power of 2, it has exactly one bit set
    if (popcount_kernighan(x) == 1) {
        return true;
    }
    return false;
}

int main(void) {
    uint32_t x;
    
    // testing set_bit(uint32_t x, unsigned n);
    printf("===== unit tests set_bit(..) =====\n");
    x = 0x00000000; 
    assert(set_bit(x, 0) == 0x00000001);
    assert(set_bit(x, 31) == 0x80000000);
    printf("all 0s      : x = 0b%032b\n", x);
    printf("set MSB to 1: x = 0b%032b\n", set_bit(x, 31));
    printf("set LSB to 1: x = 0b%032b\n", set_bit(x, 0));

    // testing set_bit(uint32_t x, unsigned n);
    printf("===== unit tests clear_bit(..) =====\n");
    x = 0xffffffff;
    assert(clear_bit(x, 0) == 0xfffffffe);
    assert(clear_bit(x, 31) == 0x7fffffff);
    printf("all 1s   : x = 0b%032b\n", x);
    printf("clear LSB: x = 0b%032b\n", clear_bit(x, 0));
    printf("clear MSB: x = 0b%032b\n", clear_bit(x, 31));

    // testing toggle_bit(uint32_t x, unsigned n);
    printf("===== unit tests toggle_bit(..) =====\n");
    x = 0x00000000;
    assert(toggle_bit(x, 0) == 0x00000001);
    assert(toggle_bit(x, 31) == 0x80000000);
    printf("all 0s    : x = 0b%032b\n", x);
    printf("toggle LSB: x = 0b%032b\n", toggle_bit(x, 0));
    printf("toggle MSB: x = 0b%032b\n", toggle_bit(x, 31));

    x = 0xffffffff;
    assert(toggle_bit(x, 0) == 0xfffffffe);
    assert(toggle_bit(x, 31) == 0x7fffffff);
    printf("all 1s    : x = 0b%032b\n", x);
    printf("toggle LSB: x = 0b%032b\n", toggle_bit(x, 0));
    printf("toggle MSB: x = 0b%032b\n", toggle_bit(x, 31));

    // testing test_bit(uint32_t x, unsigned n);
    printf("===== unit tests test_bit(..) =====\n");
    x = 0x55555555;
    assert(test_bit(x, 0) == 1);
    assert(test_bit(x, 31) == 0);
    printf("alternating pattern: 0b%032b\n", x);
    printf("LSB is 1 = %s\n", test_bit(x, 0) ? "true": "false");
    printf("MSB is 0 = %s\n", test_bit(x, 31) ? "true": "false");

    // testing popcount_loop(uint32_t x);
    printf("===== unit tests popcount_loop(..) =====\n");
    x = 8;
    assert(popcount_loop(x) == 1);
    printf("Number 8: 0b%032b\n", x);
    printf("Number of 1s found: %d\n", popcount_loop(x));
    x = 1234;
    assert(popcount_loop(x) == 5);
    printf("Number 1234: 0b%032b\n", x);
    printf("Number of 1s found: %d\n", popcount_loop(x));
    x = 15;
    assert(popcount_loop(x) == 4);
    printf("Number 15: 0b%032b\n", x);
    printf("Number of 1s found: %d\n", popcount_loop(x));

    // testing popcount_kernighan(uint32_t x);
    printf("===== unit tests popcount_kernighan(..) =====\n");
    x = 8;
    assert(popcount_kernighan(x) == 1);
    printf("Number 8: 0b%032b\n", x);
    printf("Number of 1s found: %d\n", popcount_kernighan(x));
    x = 1234;
    assert(popcount_kernighan(x) == 5);
    printf("Number 1234: 0b%032b\n", x);
    printf("Number of 1s found: %d\n", popcount_kernighan(x));
    x = 15;
    assert(popcount_kernighan(x) == 4);
    printf("Number 15: 0b%032b\n", x);
    printf("Number of 1s found: %d\n", popcount_kernighan(x));

    // testing is_power_of_2(uint32_t x);
    printf("===== unit tests is_power_of_2(..) =====\n");
    x = 2;
    assert(is_power_of_2(x) == true);
    printf("Is %d a power of 2? %s\n", x, is_power_of_2(x) ? "true": "false");
    x = 2222;
    assert(is_power_of_2(x) == false);
    printf("Is %d a power of 2? %s\n", x, is_power_of_2(x) ? "true": "false");
    x = 8;
    assert(is_power_of_2(x) == true);
    printf("Is %d a power of 2? %s\n", x, is_power_of_2(x) ? "true": "false");
}

#include <stdint.h>

/* hi & lo = [0, 31]*/
uint32_t make_mask(unsigned hi, unsigned lo);
uint32_t get_field(uint32_t reg, unsigned hi, unsigned lo); 
uint32_t set_field(uint32_t reg, unsigned hi, unsigned lo, uint32_t val);
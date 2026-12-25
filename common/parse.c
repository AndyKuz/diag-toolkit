#include "parse.h"

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Utilize strtoul but improve upon it */
int parse_u32(const char *s, uint32_t *out) {
    int   base = 0; // let strtoul decide
    char* end;

    if (*s == '\0') {
        return -EINVAL;
    }
    
    if (strchr(s, '-') != NULL) { // strtoul can't handle negative
        return -EINVAL;
    } else {
        errno = 0;
        unsigned long value = strtoul(s, &end, base);
        if (errno != 0) {
            return -errno;
        } else if (value > UINT32_MAX) {
            return -ERANGE;
        }

        if (*end == '\0') { // string was valid
            *out = value; 
            return 0;
        } else {
            return -EINVAL;
        }
    }
}
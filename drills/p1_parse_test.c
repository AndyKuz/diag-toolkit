#include "parse.h"
#include <assert.h>
#include <errno.h>
#include <stdio.h>

/*
    AI GENERATED TESTS!
*/

static void good(const char *s, uint32_t want) {
    uint32_t v = 0xAAAAAAAAu;
    int rc = parse_u32(s, &v);
    if (rc != 0 || v != want) printf("FAILED on \"%s\": rc=%d v=0x%x\n", s, rc, v);
    assert(rc == 0 && v == want);
}

static void bad(const char *s, int want_rc) {
    uint32_t v = 0xAAAAAAAAu;
    int rc = parse_u32(s, &v);
    if (rc != want_rc || v != 0xAAAAAAAAu) printf("FAILED on \"%s\": rc=%d v=0x%x\n", s, rc, v);
    assert(rc == want_rc);
    assert(v == 0xAAAAAAAAu);                    /* untouched on failure */
}

int main(void) {
    good("0", 0);
    good("31", 31);
    good("0x1F", 31);
    good("0X1f", 31);
    good("010", 8);                              /* octal */
    good("4294967295", 0xFFFFFFFFu);
    good("0xFFFFFFFF", 0xFFFFFFFFu);

    bad("", -EINVAL);
    bad("   ", -EINVAL);
    bad("abc", -EINVAL);
    bad("12abc", -EINVAL);
    bad("0x", -EINVAL);
    bad("08", -EINVAL);
    bad("5 ", -EINVAL);
    bad("-1", -EINVAL);
    bad("-18446744073709551615", -EINVAL);
    bad("4294967296", -ERANGE);
    bad("0x100000000", -ERANGE);
    bad("99999999999999999999", -ERANGE);

    errno = ERANGE;                              /* stale error must not matter */
    good("7", 7);

    puts("PARSE PASS");
    return 0;
}

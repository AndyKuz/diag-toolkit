#include "regdev.h"

int main(void) {
    struct regdev test;
    const char *path = "/home/kuz/GIT/diag-toolkit/regs.bin";
    regdev_open(&test, path);
    regdev_close(&test);
    return 0;
}
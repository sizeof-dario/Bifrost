#include <stdbool.h>
#include <stdint.h>
#include "boot.h"

/*
    Test if the A20 line is enabled.
    Return true if it is, false otherwise.
*/
static bool a20_test(void)
{
    /*
        Use the master boot sector magic number for the test.
        0x0000:0x7DFE and 0xFFFF:0x7E0E correspond to the same address when A20
        line is disabled. Keep in mind Intel CPUs are little-endian.
    */

    uint16_t fs_old = get_fs();
    set_fs(0xFFFF);
    uint16_t value_old = readw_fs(0x7E0E);
    writew_fs(0x0000, 0x7E0E);

    if (*(uint16_t *)0x7DFE == 0xAA55) {
        writew_fs(value_old, 0x7E0E);
        set_fs(fs_old);
        return true;
    } else {
        *(uint16_t *)0x7DFE = 0xAA55;
        set_fs(fs_old);
        return false;
    }
}

bool a20_enable()
{
    if (a20_test()) {
        return true;
    }
    return false;
}
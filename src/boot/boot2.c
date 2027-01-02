#include "boot.h"
#include <stdint.h>

void boot2main(uint8_t drive)
{
    if(!a20_enable()) {
        // a20 is not enabled
    }

    while(1) {
        asm volatile("hlt");
    }
}

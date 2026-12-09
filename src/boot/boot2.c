#include "boot.h"

void boot2main(uint8_t drive)
{
    if (!a20_enable()) {
        // Say something
    }

    while(1) {
        asm volatile("hlt");
    }
}

#ifndef BOOT_BIOSCALL_H
#define BOOT_BIOSCALL_H 1

#include <stdint.h>

#include "registers.h"

void bioscall(uint8_t intv, struct registers* regs);

static void test()
{
    
}

#endif // BOOT_BIOSCALL_H

#ifndef BOOT_REGISTERS_H
#define BOOT_REGISTERS_H 1

#include <stdint.h>

#define REG_32(reg)             \
union {                         \
    struct {                    \
        uint8_t reg##l;         \
        uint8_t reg##h;         \
    } __attribute__((packed));  \
    uint16_t reg##x;            \
    uint32_t e##reg##x;         \
}

#define BIT(bit) uint8_t bit : 1
#define BITS(bits, n) uint8_t bits : n
#define BIT_RESERVED uint8_t : 1

union reg_eflags {
    struct {
        BIT(CF);
        BIT_RESERVED;
        BIT(PF);
        BIT_RESERVED;
        BIT(AF);
        BIT_RESERVED;
        BIT(ZF);
        BIT(SF);
        BIT(TF); // Setting its value does nothing
        BIT(IF); // Setting its value does nothing
        BIT(DF);
        BIT(OF);
        BITS(IOPL, 2);
        BIT(NT);
        BIT_RESERVED;
        BIT(RF);
        BIT(VM);
        BIT(AC);
        BIT(VIF);
        BIT(VIP);
        BIT(ID);
    };
    uint32_t value;
} __attribute__((packed));

struct registers {
    union reg_eflags eflags;
    //               ^^^^^^ push with pushfd
    uint16_t   gs;
    uint16_t   fs;
    uint16_t   es;
    uint16_t   ds;
    //         ^^ push manually
    uint32_t      edi;
    uint32_t      esi;
    uint32_t      ebp;
    uint32_t      esp; // Setting its value does nothing
    REG_32(b); // ebx
    REG_32(d); // edx
    REG_32(c); // ecx
    REG_32(a); // eax
    //            ^^^ push with pushad
} __attribute__((packed));

#undef BIT_RESERVED
#undef BITS
#undef BIT
#undef REG_32

#endif // BOOT_REGISTERS_H

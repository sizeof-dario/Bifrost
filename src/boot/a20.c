#include <stdint.h>

#include "bioscall.h"
#include "boot.h"
#include "registers.h"

#define OFFSET_0x0000   0x7DFE
#define OFFSET_0xFFFF   0x7E0E
#define TEST_WORD       0xCAFE
#define MAGIC           0xAA55 // 0x55 0xAA in memory. Intel is little-endian

/*
    Check whether A20 line is enabled, possibly with a timeout.

    Can dirty memory at address 0x107DFE!
*/
static uint16_t a20_test(uint16_t times)
{
    // We use the MBR magic number for the test. When A20 is disabled,
    // 0x0000:0x7DFE and 0xFFFF:0x7E0E resolve to the same address.

    uint16_t fs_old = get_fs();
    set_fs(0xFFFF);
    uint16_t a20_state = 0;

    if (!times) times = 1;
    while (--times) {
        writew_fs(TEST_WORD, OFFSET_0xFFFF);
        io_delay(); // Wait a bit and serialize

        if (*((uint16_t *)OFFSET_0x0000) == TEST_WORD) {
            // A20 is disabled
            *((uint16_t *)OFFSET_0x0000) = MAGIC;
        } else {
            // A20 is enabled
            a20_state = 1;
            break;
        }
    }

    set_fs(fs_old);
    return a20_state;
}

/*
    Attempt to enable the A20 line using the BIOS (INT=0x15/AX=0x2401)
*/
static void a20_bios(void)
{
    struct registers regs = { 0 };
    regs.ax = 0x2401;
    bioscall(0x15, &regs);
}

#define PORT_KBC_DATA       0x60
#define PORT_KBC_COMMAND    0x64

/*
    Wait for command port to be ready for write operation.

    Return number of left available attempts to signal possible timeout failure.
*/
static uint16_t a20_wait_status_can_write(void)
{
    uint8_t value;

    uint16_t times = UINT16_MAX;
    
    while (--times) {
        io_delay();
        value = inb(PORT_KBC_COMMAND);
        if (!(value & 0b00000010)) break;
    }

    return times;
}

/*
    Wait for status port to be ready for read operation.

    Return number of left available attempts to signal possible timeout failure.
*/
static uint16_t a20_wait_status_can_read(void)
{
    uint8_t value;

    uint16_t times = UINT16_MAX;
    while (--times) {
        io_delay();
        value = inb(PORT_KBC_COMMAND);
        if (value & 0b00000001) break;
    }

    return times;
}

#define COMMAND_DISABLE_KB 0xAD

/*
    This is part of the comment for the old asm routine equivalent:
    # This routine currently does NOT:
    # - Check if the controller is present;
    # - Empty the data buffer in advance;   
    # - Handle permanently disabled keyboard.
*/
static void a20_kbd(void)
{
    uint8_t value;

    // Disable interrupts
    uint32_t eflags;
    asm volatile(
        "pushfl     \n\t"
        "popl   %0  \n\t"
        "cli" : "=r" (eflags) : : "memory");

    // Disable keyboard
    if (!a20_wait_status_can_write()) goto ret;
    outb(PORT_KBC_COMMAND, 0xAD);

    // Read controller output port
    if (!a20_wait_status_can_write()) goto ret_kb;
    outb(PORT_KBC_COMMAND, 0xD0);
    if (!a20_wait_status_can_read()) goto ret_kb;
    value = inb(PORT_KBC_DATA);

    // Set A20 line bit
    value |= 0b00000010;

    // Update the output port
    if (!a20_wait_status_can_write()) goto ret_kb;
    outb(PORT_KBC_COMMAND, 0xD1);
    if (!a20_wait_status_can_write()) goto ret_kb;
    outb(PORT_KBC_DATA, value);

    // Re-enable keyboard
ret_kb:
    if (!a20_wait_status_can_write()) goto ret;
    outb(PORT_KBC_COMMAND, 0xAE);
    a20_wait_status_can_write();

ret:
    // Restore flags 
    asm volatile(
        "pushl  %0  \n\t"
        "popfl" : : "r" (eflags) : "memory");
}

static void a20_fast(void)
{
    struct registers regs = { 0 };
    regs.ax = 0x2403;
    bioscall(0x15, &regs);
    if (regs.eflags.CF || regs.ah || !(regs.bx & 0x0002)) return;
    uint8_t value = inb(0x92);
    value |= 0x02;
    value &= 0xFE;
    outb(0x92, value);
}

uint16_t a20_enable(void)
{
    // Check if A20 line is already enabled
    if (a20_test(32)) {
        return 1;
    }

    // Attempt to enable A20 line with BIOS function
    a20_bios();
    if (a20_test(32)) {
        return 1;
    }

    // Attempt to enable A20 line with keyboard controller
    a20_kbd();
    if (a20_test(UINT16_MAX)) {
        return 1;
    }

    // Attempt to enable A20 line with fast A20 method
    a20_fast();
    if (a20_test(UINT16_MAX)) {
        return 1;
    }

    return 0;
}
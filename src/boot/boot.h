#ifndef BOOT_BOOT_H
#define BOOT_BOOT_H 1

#include <stdint.h>

#include "bioscall.h"

/*
    Read current byte from a port
*/
static inline __attribute__((always_inline))
uint8_t inb(uint16_t port)
{
    uint8_t value;
    asm volatile("inb %w1, %b0" : "=a" (value) : "Nd" (port));
    return value;
}

/*
    Write a byte to a port
*/
static inline __attribute__((always_inline))
void outb(uint16_t port, uint8_t value)
{
    asm volatile("outb %b0, %w1" : : "a" (value), "Nd" (port));
}

/*
    Delay op
*/
static inline __attribute__((always_inline))
void io_delay(void)
{
    outb(0x80, 0);
}

/*
    Get %fs register value
*/
static inline __attribute__((always_inline))
uint16_t get_fs(void)
{
    uint16_t value;
    asm volatile("movw %%fs, %0" : "=rm" (value));
    return value;
}

/*
    Set %fs register value
*/
static inline __attribute__((always_inline))
void set_fs(uint16_t value)
{
    asm volatile("movw %0, %%fs" : : "rm" (value));
}

/*
    Write a word in memory address %fs:offset
*/
static inline __attribute__((always_inline))
void writew_fs(uint16_t value, uint16_t offset)
{
    asm volatile("movw %0, %%fs:(%1)"
                 : : "ri" (value), "bSD" (offset) : "memory");
}

/*
    Read a word from memory address %fs:offset
*/
static inline __attribute__((always_inline))
uint16_t readw_fs(uint16_t offset)
{
    uint16_t value;
    asm volatile("movw %%fs:(%1), %0"
                 : "=r" (value) : "bSD" (offset) : "memory");
    return value;
}



/* a20.c */
uint16_t a20_enable(void);

#endif // BOOT_BOOT_H

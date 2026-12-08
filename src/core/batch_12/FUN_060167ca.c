/* ROM 0x060167CA */
// @func 0x060167CA DECOMPILED
#include "sh2.h"

extern void FUN_0600b006(u32 p, u32 arg);

/* Initialises one object of the 0x40-byte family:
 *   +0x3C = 0xFFFFCCCD  (mov.w 0x06016872 -> 0xCCCD, sign-extended)
 *   +0x30 = 0x0001C000
 *   FUN_0600b006(obj + 0x14, 0x0605A4A4)
 *   +0x0C = 0x10, +0x0E = 0
 * The remaining fields are either set by the callee or left untouched. */
void FUN_060167ca(u8 *obj)
{
    *(volatile u32 *)(obj + 0x3c) = 0xFFFFCCCD;
    *(volatile u32 *)(obj + 0x30) = 0x0001C000;

    FUN_0600b006((u32)(obj + 0x14), 0x0605A4A4);

    *(volatile u8 *)(obj + 0x0c) = 0x10;
    *(volatile u8 *)(obj + 0x0e) = 0;
}

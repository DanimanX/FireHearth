/* ROM 0x060B7C28 */
// @func 0x060B7C28 DECOMPILED
#include "sh2.h"

/* Clears `len` bytes starting at the 16-byte-aligned address from the masked
 * base: bits 0..3 are dropped by the 0x1FFFFFF0 mask, bit 30 is forced on by
 * the 0x40000000 or, and zero words are written 16 bytes at a time.  The
 * region is not a documented Saturn window, so its purpose is unknown.  The
 * bound is an unsigned address compare, so a length that is not a multiple of
 * 16 overshoots by up to 12 bytes, as in the original. */
void FUN_060b7c28(u32 addr, u32 len)
{
    u32 mask = 0x1FFFFFF0u;
    u32 base = 0x40000000u;
    u32 end;

    addr = (addr & mask) | base;
    end = addr + len;

    while (addr < end) {
        *(volatile u32 *)addr = 0;
        addr += 16;
    }
}

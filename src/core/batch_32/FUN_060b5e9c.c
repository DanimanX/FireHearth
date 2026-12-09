/* ROM 0x060B5E9C */
// @func 0x060B5E9C DECOMPILED
#include "sh2.h"

#define G_060B5F18 (*(u16 *)0x060B5F18)
#define G_060B5F1A (*(u16 *)0x060B5F1A)
#define G_060B5F1C (*(u32 *)0x060B5F1C)
#define G_060B5F20 (*(u32 *)0x060B5F20)
#define G_060B5F52 (*(u16 *)0x060B5F52)
#define G_060B5F54 (*(u16 *)0x060B5F54)

/* Extracts a bitfield from a hardware register word at a given selector index.
   selector 1: word at offset 6, mask 0x70, shift right 4
   selector 2: word at offset 4, mask 0x07
   selector 4: word at offset 4, mask 0x70, shift right 3
   selector 8: word at offset 4, mask G_060B5F18, shift right 7
   selector 16: word at offset 4, mask G_060B5F1A, shift right 10
   selector 32: word at offset 6, mask 0x07
   selector G_060B5F52: word at offset 4, mask 0x07, shift right 3
   selector G_060B5F54: (truncated) */
u32 FUN_060b5e9c(u32 selector)
{
    u32 base_addr;
    u32 mask;
    u32 result;

    base_addr = G_060B5F1C;

    if (selector == 1) {
        result = ((u16)(*(u16 *)((u8 *)base_addr + 6))) & 0x70;
        result >>= 4;
        return result;
    }
    if (selector == 2) {
        result = ((u16)(*(u16 *)((u8 *)base_addr + 4))) & 0x07;
        return result;
    }
    if (selector == 4) {
        result = ((u16)(*(u16 *)((u8 *)base_addr + 4))) & 0x70;
        result >>= 3;
        return result;
    }
    if (selector == 8) {
        mask = G_060B5F18;
        result = ((u16)(*(u16 *)((u8 *)base_addr + 4))) & mask;
        result >>= 7;
        return result;
    }
    if (selector == 16) {
        mask = G_060B5F1A;
        result = ((u16)(*(u16 *)((u8 *)base_addr + 4))) & mask;
        result >>= 10;
        return result;
    }
    if (selector == 32) {
        result = ((u16)(*(u16 *)((u8 *)base_addr + 6))) & 0x07;
        return result;
    }
    if (selector == G_060B5F52) {
        result = ((u16)(*(u16 *)((u8 *)base_addr + 4))) & 0x70;
        result >>= 3;
        return result;
    }
    if (selector == G_060B5F54) {
        /* listing truncated */
        return 0;
    }

    /* default: load pointer from G_060B5F20 and dereference */
    {
        u32 *ptr;
        ptr = (u32 *)G_060B5F20;
        return *ptr;
    }
}

/* ROM 0x060AC10C */
// @func 0x060AC10C DECOMPILED
#include "sh2.h"

extern void FUN_060aeb68(void);
extern void FUN_060ad124(u32 val);

#define HIGH_WORK_RAM ((u32)0x060C3504)
#define G_060C350C    ((u32 *)0x060C350C)
#define G_060C351C    ((u32 *)0x060C351C)
#define G_060C34E4    ((u16 *)0x060C34E4)
#define G_060C34F8    ((u16 *)0x060C34F8)
#define G_060C34E8    ((u32 *)0x060C34E8)
#define G_060C34F0    ((u32 *)0x060C34F0)
#define G_060C262C    ((u16 *)0x060C262C)
#define G_060C2654    ((u16 *)0x060C2654)
#define G_060C2628    ((u32 *)0x060C2628)
#define G_060C269C    ((u32 *)0x060C269C)
#define G_060C26DC    ((u16 *)0x060C26DC)
#define G_060C26EC    ((u16 *)0x060C26EC)

void FUN_060ac10c(void)
{
    u32 zero;
    u32 mask;
    u32 loop_count;
    u32 loop_limit;
    u32 base_addr;
    u32 offset;
    u32 shifted;
    u32 temp;
    u32 struct_ptr;
    u32 struct2_ptr;
    u32 struct3_ptr;

    FUN_060aeb68();

    zero = 0;

    *(u32 *)HIGH_WORK_RAM = zero;
    *(u32 *)(HIGH_WORK_RAM + 4) = zero;

    G_060C350C[0] = zero;
    G_060C350C[1] = zero;

    G_060C351C[0] = zero;
    G_060C351C[1] = zero;

    G_060C34E4[0] = (u16)zero;
    G_060C34E4[1] = (u16)zero;

    G_060C34F8[0] = (u16)zero;
    G_060C34F8[1] = (u16)zero;

    G_060C34E8[0] = zero;
    G_060C34E8[1] = zero;

    G_060C34F0[0] = zero;
    G_060C34F0[1] = zero;

    FUN_060ad124(zero);

    return;

    /* Second function at 0x060AC178 */

    mask = 0x0000FFFF;
    loop_count = 16;
    loop_limit = 8;

    base_addr = 0x060C262C;
    struct2_ptr = 0x060C2654;

    zero = 0;

    *(u32 *)0x060C2628 = 0x25F80000;

    G_060C262C[0] = (u16)0x00008000;
    G_060C262C[1] = (u16)zero;
    G_060C262C[3] = (u16)zero;
    G_060C262C[6] = (u16)zero;
    G_060C262C[7] = (u16)(0x00008000 >> 2);

    /* Loop 1: fill 8 entries at base_addr + 16 + i*2 */
    offset = 0;
    do {
        shifted = offset << 1;
        offset = offset + 1;
        temp = shifted + 16;
        G_060C262C[temp >> 1] = (u16)zero;
    } while (offset < loop_limit);

    /* Zero out specific word offsets in base_addr */
    *(u16 *)(base_addr + 32) = (u16)zero;
    *(u16 *)(base_addr + 34) = (u16)zero;
    *(u16 *)(base_addr + 36) = (u16)zero;
    *(u16 *)(base_addr + 38) = (u16)zero;

    /* Zero out struct2_ptr (0x060C2654) - 12 words */
    G_060C2654[0] = (u16)zero;
    G_060C2654[1] = (u16)zero;
    G_060C2654[2] = (u16)zero;
    G_060C2654[3] = (u16)zero;
    G_060C2654[4] = (u16)zero;
    G_060C2654[5] = (u16)zero;
    G_060C2654[6] = (u16)zero;
    G_060C2654[7] = (u16)zero;
    G_060C2654[8] = (u16)zero;
    G_060C2654[9] = (u16)zero;
    G_060C2654[10] = (u16)zero;
    G_060C2654[11] = (u16)zero;

    /* Loop 2: fill 8 entries at struct2_ptr + 24 + i*2 */
    offset = 0;
    do {
        shifted = offset << 1;
        offset = offset + 1;
        temp = shifted + 24;
        G_060C2654[temp >> 1] = (u16)zero;
    } while (offset < loop_limit);

    /* Loop 3: fill 16 entries at struct2_ptr + 40 + i*2 */
    offset = 0;
    do {
        shifted = offset << 1;
        offset = offset + 1;
        temp = shifted + 40;
        G_060C2654[temp >> 1] = (u16)zero;
    } while (offset < loop_count);

    /* Zero out struct3_ptr (0x060C269C) */
    struct_ptr = 0x060C269C;
    *(u32 *)(struct_ptr + 0) = zero;
    *(u32 *)(struct_ptr + 4) = zero;
    *(u32 *)(struct_ptr + 8) = 0x00010000;
    *(u32 *)(struct_ptr + 12) = 0x00010000;
    *(u32 *)(struct_ptr + 16) = zero;
    *(u32 *)(struct_ptr + 20) = zero;
    *(u32 *)(struct_ptr + 24) = 0x00010000;
    *(u32 *)(struct_ptr + 28) = 0x00010000;
    *(u16 *)(struct_ptr + 32) = (u16)zero;
    *(u16 *)(struct_ptr + 34) = (u16)zero;
    *(u16 *)(struct_ptr + 36) = (u16)zero;
    *(u16 *)(struct_ptr + 38) = (u16)zero;
    *(u16 *)(struct_ptr + 40) = (u16)zero;
    *(u16 *)(struct_ptr + 42) = (u16)zero;
    *(u32 *)(struct_ptr + 44) = zero;
    *(u32 *)(struct_ptr + 48) = zero;
    *(u32 *)(struct_ptr + 52) = zero;
    *(u32 *)(struct_ptr + 56) = zero;
    *(u32 *)(struct_ptr + 60) = zero;

    /* Zero out struct4_ptr (0x060C26DC) */
    struct3_ptr = 0x060C26DC;
    G_060C26DC[0] = (u16)zero;
    G_060C26DC[1] = (u16)zero;
    G_060C26DC[2] = (u16)zero;
    G_060C26DC[3] = (u16)zero;
    *(u16 *)(struct3_ptr + 8) = (u16)zero;
    G_060C26DC[5] = (u16)zero;
    *(u32 *)(struct3_ptr + 12) = zero;

    /* Zero out struct5_ptr (0x060C26EC) */
    *(u16 *)(0x060C26EC) = (u16)zero;
    *(u16 *)(0x060C26EC + 2) = (u16)zero;
    *(u16 *)(0x060C26EC + 4) = (u16)zero;
    *(u16 *)(0x060C26EC + 6) = (u16)zero;
}

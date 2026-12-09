/* ROM 0x060BD840 */
// @func 0x060BD840 DECOMPILED
#include "sh2.h"

#define G_060BD8D6 (*(u16 *)0x060BD8D6)
#define G_060BD8D8 (*(u16 *)0x060BD8D8)
#define G_060BD8DC (*(u32 *)0x060BD8DC)

void FUN_060bd840(void)
{
    u32 *work_base;
    u32 loop_count;
    u32 index;
    s8 sign_extended;
    u32 offset_a;
    u32 offset_b;

    loop_count = 23;
    work_base = (u32 *)G_060BD8DC;
    index = 0;

    do {
        sign_extended = (s8)(s8)(u8)index;
        *((u8 *)work_base + index) = (u8)index;
        *((u8 *)((u32)work_base + 24 + index)) = (u8)sign_extended;
        index++;
    } while (index < loop_count);

    work_base = (u32 *)G_060BD8DC;
    work_base[12] = 0;
    work_base[13] = (u32)-1;
    work_base[14] = (u32)-1;
    work_base[15] = 0;
    work_base[19] = 0;
    work_base[20] = 0;
    work_base[21] = 0;
    work_base[22] = 0;

    work_base = (u32 *)G_060BD8DC;
    offset_a = (u32)G_060BD8D6;
    work_base[offset_a / 4] = 0;
    offset_a += 8;
    work_base[offset_a / 4] = 0;
    offset_a += 28;
    work_base[offset_a / 4] = 0;
    offset_a += 16;
    work_base[offset_a / 4] = 0;
    offset_a += 16;
    work_base[offset_a / 4] = 0;
    offset_a += 24;
    work_base = (u32 *)G_060BD8DC;
    offset_b = (u32)G_060BD8D8;
    work_base[offset_b / 4] = 0;
    offset_b += 4;
    work_base[offset_b / 4] = 0;
}

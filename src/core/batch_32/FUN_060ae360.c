/* ROM 0x060AE360 */
// @func 0x060AE360 DECOMPILED
#include "sh2.h"

#define G_060AE426 (*(u16 *)0x060AE426)
#define G_060AE428 (*(u32 *)0x060AE428)
#define G_060AE42C (*(u32 *)0x060AE42C)
#define G_060AE430 (*(u32 *)0x060AE430)
#define G_060AE434 (*(u32 *)0x060AE434)
#define G_060AE438 (*(u32 *)0x060AE438)

extern void FUN_060563cc(u32 channel, u32 mode, u32 data_ptr);

void FUN_060ae360(void)
{
    u32 channel = 1;
    u32 high_mask = G_060AE428;
    u32 *work_base = (u32 *)G_060AE42C;
    u16 *work_words = (u16 *)G_060AE430;
    u16 mode = G_060AE426;
    u32 low_mask = G_060AE438;
    u32 val;

    FUN_060563cc(channel, mode, (u32)work_base);
    val = work_words[0] & high_mask;
    work_words[0] = (u16)val;

    FUN_060563cc(channel, mode, (u32)work_base);
    val = work_words[0] & low_mask;
    work_words[0] = (u16)val;

    FUN_060563cc(channel, mode, (u32)work_base);
    val = work_words[1] & high_mask;
    work_words[1] = (u16)val;

    FUN_060563cc(channel, mode, (u32)work_base);
    val = work_words[1] & low_mask;
    work_words[1] = (u16)val;

    FUN_060563cc(channel, mode, (u32)work_base);
    val = work_words[2] & high_mask;
    work_words[2] = (u16)val;

    FUN_060563cc(channel, mode, (u32)work_base);
    val = work_words[2] & low_mask;
    work_words[2] = (u16)val;

    FUN_060563cc(channel, mode, (u32)work_base);
    val = work_words[3] & high_mask;
    work_words[3] = (u16)val;

    FUN_060563cc(channel, mode, (u32)work_base);
    val = work_words[3] & low_mask;
    work_words[3] = (u16)val;
}

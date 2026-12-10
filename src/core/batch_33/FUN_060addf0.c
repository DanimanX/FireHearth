/* ROM 0x060ADDF0 */
// @func 0x060ADDF0 DECOMPILED
#include "sh2.h"

#define G_060ADF22 (*(u16 *)0x060ADF22)
#define G_060ADF24 (*(u16 *)0x060ADF24)
#define G_060ADF28 (*(u32 *)0x060ADF28)
#define G_060ADF2C (*(u32 *)0x060ADF2C)
#define G_060ADF30 (*(u32 *)0x060ADF30)
#define G_060ADF34 (*(u16 *)0x060ADF34)
#define G_060ADF38 (*(u16 *)0x060ADF38)
#define G_060ADF3C (*(u16 *)0x060ADF3C)
#define G_060ADF40 (*(u16 *)0x060ADF40)
#define G_060ADF44 (*(u16 *)0x060ADF44)
#define G_060ADF48 (*(u16 *)0x060ADF48)
#define G_060AE0C8 (*(u16 *)0x060AE0C8)
#define G_060AE0CC (*(u32 *)0x060AE0CC)
#define G_060AE0D0 (*(u16 *)0x060AE0D0)
#define G_060AE0D4 (*(u16 *)0x060AE0D4)
#define G_060AE0D8 (*(u16 *)0x060AE0D8)
#define G_060AE0DC (*(u16 *)0x060AE0DC)
#define G_060AE0E0 (*(u16 *)0x060AE0E0)
#define G_060AE0E4 (*(u16 *)0x060AE0E4)
#define G_060AE0E8 (*(u16 *)0x060AE0E8)
#define G_060AE0EC (*(u16 *)0x060AE0EC)
#define G_060AE0F0 (*(u16 *)0x060AE0F0)
#define G_060AE256 (*(u16 *)0x060AE256)
#define G_060AE258 (*(u32 *)0x060AE258)
#define G_060AE25C (*(u16 *)0x060AE25C)
#define G_060AE260 (*(u16 *)0x060AE260)
#define G_060AE264 (*(u16 *)0x060AE264)
#define G_060AE268 (*(u16 *)0x060AE268)
#define G_060AE26C (*(u16 *)0x060AE26C)
#define G_060AE270 (*(u16 *)0x060AE270)
#define G_060AE274 (*(u16 *)0x060AE274)
#define G_060AE278 (*(u16 *)0x060AE278)
#define G_060AE350 (*(u16 *)0x060AE350)
#define G_060AE354 (*(u32 *)0x060AE354)
#define G_060AE358 (*(u16 *)0x060AE358)

extern void FUN_060563cc(u32 arg0, u32 arg1, u32 arg2);

void FUN_060addf0(void)
{
    u32 one = 1;
    u16 mask_ff;
    u32 reg_base;
    u32 reg_ptr;
    u32 set_fn;
    u16 val;
    u16 mask;
    u16 mask_fff0;
    u16 mask_ff0f;
    u16 mask_ffef;
    u16 mask_fffe;
    u16 mask_fffd;
    u16 mask_fffb;
    u16 extra;

    mask_ff = G_060ADF22;
    reg_base = G_060ADF28;
    reg_ptr = G_060ADF2C;
    set_fn = G_060ADF30;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)reg_ptr;
    mask = G_060ADF24;
    val = (val & 0xFFFF) & mask_ff;
    val = val | mask;
    *(u16 *)reg_ptr = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    mask = G_060ADF34;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    mask = G_060ADF38;
    val = *(u16 *)reg_ptr;
    val = (val & 0xFFFF) & mask;
    val = val | 32;
    *(u16 *)reg_ptr = val;

    FUN_060563cc(reg_base, one, one);

    mask_ffef = G_060ADF3C;
    val = *(u16 *)reg_ptr;
    val = (val & 0xFFFF) & mask_ffef;
    *(u16 *)reg_ptr = val;

    FUN_060563cc(reg_base, one, one);

    mask_fff0 = G_060ADF40;
    val = *(u16 *)reg_ptr;
    val = (val & 0xFFFF) & mask_fff0;
    val = val | 7;
    *(u16 *)reg_ptr = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 4);
    val = (val & 0xFFFF) & mask_fff0;
    *(u16 *)(reg_ptr + 4) = val;

    FUN_060563cc(reg_base, one, one);

    mask_ff0f = G_060ADF44;
    val = *(u16 *)(reg_ptr + 4);
    val = (val & 0xFFFF) & mask_ff0f;
    *(u16 *)(reg_ptr + 4) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 4);
    mask = G_060ADF48;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 4) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 4);
    val = (val & 0xFFFF) & mask_ff;
    *(u16 *)(reg_ptr + 4) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 6);
    val = (val & 0xFFFF) & mask_fff0;
    *(u16 *)(reg_ptr + 6) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 6);
    val = (val & 0xFFFF) & mask_ff0f;
    *(u16 *)(reg_ptr + 6) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 4);
    val = (val & 0xFFFF) & mask_fff0;
    *(u16 *)(reg_ptr + 4) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 4);
    val = (val & 0xFFFF) & mask_ff0f;
    *(u16 *)(reg_ptr + 4) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 4);
    val = (val & 0xFFFF) & mask_ff0f;
    *(u16 *)(reg_ptr + 4) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 4);
    mask = G_060AE0D0;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 4) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 4);
    val = (val & 0xFFFF) & mask_ff;
    *(u16 *)(reg_ptr + 4) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 6);
    val = (val & 0xFFFF) & mask_fff0;
    *(u16 *)(reg_ptr + 6) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 6);
    val = (val & 0xFFFF) & mask_ff0f;
    *(u16 *)(reg_ptr + 6) = val;

    FUN_060563cc(reg_base, one, one);

    mask_fffe = G_060AE0D4;
    val = *(u16 *)(reg_ptr + 8);
    val = (val & 0xFFFF) & mask_fffe;
    *(u16 *)(reg_ptr + 8) = val;

    FUN_060563cc(reg_base, one, one);

    mask_fffd = G_060AE0D8;
    val = *(u16 *)(reg_ptr + 8);
    val = (val & 0xFFFF) & mask_fffd;
    *(u16 *)(reg_ptr + 8) = val;

    FUN_060563cc(reg_base, one, one);

    mask_fffb = G_060AE0DC;
    val = *(u16 *)(reg_ptr + 8);
    val = (val & 0xFFFF) & mask_fffb;
    *(u16 *)(reg_ptr + 8) = val;

    FUN_060563cc(reg_base, one, one);

    extra = mask_fff0 + 7;
    val = *(u16 *)(reg_ptr + 8);
    val = (val & 0xFFFF) & extra;
    *(u16 *)(reg_ptr + 8) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 8);
    val = (val & 0xFFFF) & mask_ffef;
    *(u16 *)(reg_ptr + 8) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 8);
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 8) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 10);
    mask = G_060AE0E0;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 10) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 10);
    mask = G_060AE0E4;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 10) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 10);
    mask = G_060AE0E8;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 10) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 10);
    mask = G_060AE0EC;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 10) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 10);
    mask = G_060AE0F0;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 10) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    mask = G_060AE0C8;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    mask = G_060AE25C;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    mask = G_060AE260;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    mask = G_060AE264;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    mask = G_060AE268;
    extra = G_060AE256;
    val = (val & 0xFFFF) & mask;
    val = val | extra;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    mask = G_060AE26C;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    val = (val & 0xFFFF) & mask_ffef;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    val = (val & 0xFFFF) & mask_fff0;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    val = (val & 0xFFFF) & mask_fffb;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    val = (val & 0xFFFF) & mask_ff0f;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    val = (val & 0xFFFF) & mask_ff;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 14);
    mask = G_060AE270;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 14) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 14);
    mask = G_060AE274;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 14) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 14);
    mask = G_060AE278;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 14) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 14);
    mask = G_060AE350;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 14) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 14);
    mask = G_060AE358;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 14) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 2);
    val = (val & 0xFFFF) & mask_ff;
    *(u16 *)(reg_ptr + 2) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 2);
    val = (val & 0xFFFF) & mask_ff0f;
    *(u16 *)(reg_ptr + 2) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 2);
}

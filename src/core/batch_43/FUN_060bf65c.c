/* ROM 0x060BF65C */
// @func 0x060BF65C DECOMPILED
#include "sh2.h"

extern u32 get_sr(void);
extern void set_sr(u32 sr);
extern void FUN_060bf390(s32 count);
extern void FUN_060bf4ac(void *dst, const void *src, s32 len);
extern void FUN_060bf410(u32 ch);

void FUN_060bf65c(u8 **handle_ptr)
{
    u8 *work;
    u8 *info;
    u8 *sub;
    u32 imask;
    volatile u8 *cmd;
    u32 freq;
    s8 oct;
    u32 base_freq;
    u32 fns;
    u32 flags;
    u8 buf[12];

    work = *handle_ptr;
    info = *(u8 **)(work + 0x0140);
    sub = work + 52;

    if (*(s32 *)(sub + 108) == 0) {
        return;
    }

    imask = (get_sr() >> 4) & 0x0FU;
    set_sr((get_sr() & 0xFFFFFF0FU) | 0x000000F0U);

    cmd = (volatile u8 *)(0x25A00000U + *(volatile u32 *)0x25A00404U + (*(u32 *)(work + 24) << 4));
    while (*cmd != 0) {
        set_sr(((imask & 0x0FU) << 4) | (get_sr() & 0xFFFFFF0FU));
        FUN_060bf390(100);
        set_sr((get_sr() & 0xFFFFFF0FU) | 0x000000F0U);
    }

    freq = *(u32 *)(sub + 124);
    oct = *(s8 *)(0x060C557CU + (44100U / (freq + 1U)));
    base_freq = (u32)((s32)44100 >> oct);
    fns = ((freq - base_freq) << 10) / base_freq;

    flags = (*(u8 *)(info + 37) == 1) ? 0U : 0x80U;
    flags |= (*(u8 *)(info + 38) == 16) ? 0U : 0x10U;
    flags |= (*(u32 *)(work + 28) & 7U);
    buf[2] = (u8)flags;

    buf[3] = (u8)(((*(u32 *)(work + 44) & 7U) << 5) | (*(u32 *)(work + 40) & 31U));
    *(u16 *)(buf + 4) = (u16)(*(u32 *)(work + 32) >> 4);
    *(u16 *)(buf + 6) = (u16)(*(u32 *)(work + 36));
    *(u16 *)(buf + 8) = (u16)((((u32)(-(s32)oct) & 0x0FU) << 11) | (fns & 0x03FFU));
    buf[10] = 0;
    buf[11] = 0;

    FUN_060bf4ac((void *)cmd, buf, 12);
    *cmd = 0x85;
    FUN_060bf410(*(u32 *)(work + 28));

    set_sr(((imask & 0x0FU) << 4) | (get_sr() & 0xFFFFFF0FU));
}

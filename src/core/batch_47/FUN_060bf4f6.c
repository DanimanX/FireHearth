/* ROM 0x060BF4F6 */
// @func 0x060BF4F6 DECOMPILED
#include "sh2.h"

extern u32 sh2_get_sr(void);
extern void sh2_set_sr(u32 sr);
extern void FUN_060bf390(s32 delay);
extern void FUN_060bf4ac(void *dst, const void *src, s32 len);

/* Updates PCM playback parameters (level, pan, pitch) via SCSP command 0x8A. */
void FUN_060bf4f6(u8 **handle, s32 level, s32 pan)
{
    u8 *ctx;
    u8 *sub;
    u32 saved_imask;
    u32 cmd_addr;
    u32 freq;
    s8 oct;
    s32 base_freq;
    u32 fns;
    u8 buf[8];

    ctx = *handle;
    sub = ctx + 52;
    if (*(volatile u32 *)(sub + 108) == 0u) {
        return;
    }

    saved_imask = (sh2_get_sr() >> 4) & 15u;
    sh2_set_sr((sh2_get_sr() & 0xFFFFFF0Fu) | 0xF0u);

    cmd_addr = (*(volatile u32 *)(ctx + 24) << 4)
             + *(volatile u32 *)0x25A00404u
             + 0x25A00000u;

    while (*(volatile u8 *)cmd_addr != 0u) {
        sh2_set_sr((sh2_get_sr() & 0xFFFFFF0Fu) | ((saved_imask & 15u) << 4));
        FUN_060bf390(100);
        sh2_set_sr((sh2_get_sr() & 0xFFFFFF0Fu) | 0xF0u);
    }

    freq = *(volatile u32 *)(sub + 124);
    oct = *(const s8 *)(0x060C557Cu + (44100u / (freq + 1u)));
    base_freq = (s32)44100 >> oct;
    fns = ((freq - (u32)base_freq) << 10) / (u32)base_freq;

    buf[2] = (u8)(*(volatile u32 *)(ctx + 28) & 7u);
    if (level == -1) {
        buf[3] = (u8)(((*(volatile u32 *)(ctx + 44) & 7u) << 5)
                    | (*(volatile u32 *)(ctx + 40) & 31u));
    } else {
        buf[3] = (u8)((((u32)level & 7u) << 5) | ((u32)pan & 31u));
    }

    *(u16 *)(buf + 4) = (u16)((((u32)(-oct) & 15u) << 11) | (fns & 0x03FFu));
    buf[6] = 0u;
    buf[7] = 0u;

    FUN_060bf4ac((void *)cmd_addr, buf, 8);
    *(volatile u8 *)cmd_addr = 0x8Au;

    sh2_set_sr((sh2_get_sr() & 0xFFFFFF0Fu) | ((saved_imask & 15u) << 4));
}

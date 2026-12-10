/* ROM 0x060330DC */
// @func 0x060330DC DECOMPILED
#include "sh2.h"

#define G_06074430 (*(volatile u16 *)0x06074430u)
#define G_0607AF8C (*(volatile u8  *)0x0607AF8Cu)
#define G_060A6CE8 ((volatile u32 *)0x060A6CE8u)

extern s32 FUN_06006810(void *filename, void *dst);
extern void FUN_06042e00(const char *fmt, ...);
extern void FUN_06042e04(void);
extern void FUN_060af756(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, void *a5);
extern void FUN_06007ac8(s32 a0, s32 a1, void *a2);

static void log_trace(u32 code)
{
    u8 idx;

    idx = G_0607AF8C;
    G_0607AF8C = (u8)(idx + 1u);
    G_060A6CE8[idx] = code;
}

/* Loads a Low-RAM asset file selected by mode and uploads its graphics/palette data. */
void FUN_060330dc(s32 mode)
{
    void (*sys_chgscuim)(s32 and_mask, s32 or_mask);
    volatile u8 *buf;
    u16 pal_cnt;
    s16 w;
    s16 h;

    buf = (volatile u8 *)0x00290000u;

    G_06074430 = 0x03AEu;
    log_trace(0x000203AEu);
    G_06074430 = 0x03AFu;
    log_trace(0x000203AFu);
    G_06074430 = 0x03B0u;
    log_trace(0x000203B0u);
    G_06074430 = 0x03B1u;
    log_trace(0x000203B1u);
    log_trace(0x000203B2u);

    sys_chgscuim = (void (*)(s32, s32))(*(volatile u32 *)0x06000344u);
    sys_chgscuim(-1, 0x0103);

    switch (mode) {
    case 0:
        if (FUN_06006810((void *)0x060A8B54u, (void *)buf) < 1) {
            FUN_06042e00((const char *)0x060A8B64u);
            FUN_06042e04();
        }
        break;
    case 1:
        if (FUN_06006810((void *)0x060A8B7Cu, (void *)buf) < 1) {
            FUN_06042e00((const char *)0x060A8B64u);
            FUN_06042e04();
        }
        break;
    case 2:
        if (FUN_06006810((void *)0x060A8B8Cu, (void *)buf) < 1) {
            FUN_06042e00((const char *)0x060A8B64u);
            FUN_06042e04();
        }
        break;
    default:
        break;
    }

    sys_chgscuim = (void (*)(s32, s32))(*(volatile u32 *)0x06000344u);
    sys_chgscuim(-260, 0);

    pal_cnt = *(volatile u16 *)(buf + 2);
    w = *(volatile s16 *)(buf + 4);
    h = *(volatile s16 *)(buf + 6);
    FUN_060af756(0, 32, 0x5000, w, h, (void *)(buf + 16 + (u32)pal_cnt * 2u));
    FUN_06007ac8(0, 256, (void *)(buf + 16));

    G_06074430 = 0x03DBu;
    log_trace(0x000203DBu);
    G_06074430 = 0x03DCu;
    log_trace(0x000203DCu);
    G_06074430 = 0x03DDu;
    log_trace(0x000203DDu);
    G_06074430 = 0x03DEu;
    log_trace(0x000203DEu);
}

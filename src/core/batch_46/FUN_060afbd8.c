/* ROM 0x060AFBD8 */
// @func 0x060AFBD8 DECOMPILED
#include "sh2.h"

extern void FUN_06042e00(void *a, void *b, void *c);
extern void FUN_06042e04(void);
extern void FUN_060afd64(void);
extern void FUN_06055f78(void *dst, const void *src, s32 len);

#define G_060C3BC4 (*(volatile s32 *)0x060C3BC4)
#define G_060C3BC8 (*(volatile s32 *)0x060C3BC8)
#define G_060C3BD6 (*(volatile u16 *)0x060C3BD6)
#define G_060C3BDA (*(volatile u16 *)0x060C3BDA)
#define G_060C3BEC (*(volatile s32 *)0x060C3BEC)
#define G_060C3C08 (*(volatile u32 *)0x060C3C08)
#define G_060C3C0C (*(volatile u16 *)0x060C3C0C)
#define G_060C3C18 (*(volatile u32 *)0x060C3C18)
#define G_060C3C1C (*(volatile u16 *)0x060C3C1C)
#define G_060C3C5C (*(volatile u16 *)0x060C3C5C)
#define G_060C3C5E (*(volatile u16 *)0x060C3C5E)

void FUN_060afbd8(void)
{
    s16 verts[8];
    u8 *cmd;
    s32 idx;

    if (G_060C3BEC >= (s32)(u32)G_060C3C1C) {
        FUN_06042e00((void *)0x060C58B4, (void *)0x060C580C, (void *)0x060C581C);
        FUN_06042e04();
    }

    FUN_060afd64();

    cmd = (u8 *)(G_060C3C08 + ((u32)G_060C3BEC << 5));
    *(volatile u16 *)cmd = 0x8000;
    *(volatile u16 *)G_060C3C18 = 0x5000;

    if (G_060C3C5E == 0xFFFF) {
        G_060C3BEC = 0;

        verts[0] = 0;
        verts[1] = 0;
        verts[2] = (s16)(G_060C3BC4 + 0xFFFF);
        verts[3] = 0;
        verts[4] = (s16)(G_060C3BC4 + 0xFFFF);
        verts[5] = (s16)(G_060C3BC8 + 0xFFFF);
        verts[6] = 0;
        verts[7] = (s16)(G_060C3BC8 + 0xFFFF);

        idx = G_060C3BEC;
        G_060C3BEC = idx + 1;
        cmd = (u8 *)(G_060C3C08 + ((u32)idx << 5));
        *(volatile u16 *)(cmd + 0) = 10;
        *(volatile u16 *)(cmd + 12) = 0;
        *(volatile u16 *)(cmd + 14) = 0;

        idx = G_060C3BEC;
        G_060C3BEC = idx + 1;
        cmd = (u8 *)(G_060C3C08 + ((u32)idx << 5));
        *(volatile u16 *)(cmd + 0) = 4;
        *(volatile u16 *)(cmd + 4) = 0x00E8;
        *(volatile u16 *)(cmd + 6) = G_060C3C5C;
        FUN_06055f78(cmd + 12, verts, 16);
        *(volatile u16 *)(cmd + 28) = 0;

        idx = G_060C3BEC;
        G_060C3BEC = idx + 1;
        cmd = (u8 *)(G_060C3C08 + ((u32)idx << 5));
        *(volatile u16 *)(cmd + 0) = 10;
        *(volatile u16 *)(cmd + 12) = G_060C3BD6;
        *(volatile u16 *)(cmd + 14) = G_060C3BDA;

        cmd = (u8 *)(G_060C3C08 + ((u32)G_060C3BEC << 5));
        *(volatile u16 *)(cmd + 0) = 0x5000;
        *(volatile u16 *)(cmd + 2) = (u16)(G_060C3C0C + 16);

        *(volatile u16 *)(G_060C3C18 + 2) = G_060C3C0C;
    } else {
        *(volatile u16 *)(G_060C3C18 + 2) = (u16)(G_060C3C0C + 16);
    }
}

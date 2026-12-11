/* ROM 0x060AFBD8 */
// @func 0x060AFBD8 DECOMPILED
#include "sh2.h"

extern void FUN_06042e00(void *a, void *b, void *c);
extern void FUN_06042e04(void);
extern void FUN_060afd64(void);
extern void FUN_06055f78(void *dst, const void *src, s32 len);

typedef struct {
    u16 w[16];
} Cmd32_060afbd8;

#define G_060C3BC4 (*(volatile s32 *)0x060C3BC4)
#define G_060C3BC8 (*(volatile s32 *)0x060C3BC8)
#define G_060C3BD6 (*(volatile u16 *)0x060C3BD6)
#define G_060C3BDA (*(volatile u16 *)0x060C3BDA)
#define G_060C3BEC (*(volatile s32 *)0x060C3BEC)
#define G_060C3C08 (*(volatile Cmd32_060afbd8 * volatile *)0x060C3C08)
#define G_060C3C0C (*(volatile u16 *)0x060C3C0C)
#define G_060C3C18 (*(volatile u16 * volatile *)0x060C3C18)
#define G_060C3C1C (*(volatile u16 *)0x060C3C1C)
#define G_060C3C5C (*(volatile u16 *)0x060C3C5C)
#define G_060C3C5E (*(volatile u16 *)0x060C3C5E)

void FUN_060afbd8(void)
{
    s16 verts[8];
    volatile Cmd32_060afbd8 *cmd;
    s16 *vp;

    if (G_060C3BEC >= (s32)(u32)G_060C3C1C) {
        FUN_06042e00((void *)0x060C58B4, (void *)0x060C580C, (void *)0x060C581C);
        FUN_06042e04();
    }

    FUN_060afd64();

    G_060C3C08[G_060C3BEC].w[0] = 0x8000;
    G_060C3C18[0] = 0x5000;

    if (G_060C3C5E == 0xFFFF) {
        G_060C3BEC = 0;

        vp = verts;
        *vp++ = 0;
        *vp++ = 0;
        *vp++ = (s16)(G_060C3BC4 - 1);
        *vp++ = 0;
        *vp++ = (s16)(G_060C3BC4 - 1);
        *vp++ = (s16)(G_060C3BC8 - 1);
        *vp++ = 0;
        *vp++ = (s16)(G_060C3BC8 - 1);

        cmd = &G_060C3C08[G_060C3BEC++];
        cmd->w[0] = 10;
        cmd->w[6] = 0;
        cmd->w[7] = 0;

        cmd = &G_060C3C08[G_060C3BEC++];
        cmd->w[0] = 4;
        cmd->w[2] = 0x00E8;
        cmd->w[3] = G_060C3C5C;
        FUN_06055f78((void *)&cmd->w[6], verts, 16);
        cmd->w[14] = 0;

        cmd = &G_060C3C08[G_060C3BEC++];
        cmd->w[0] = 10;
        cmd->w[6] = G_060C3BD6;
        cmd->w[7] = G_060C3BDA;

        cmd = &G_060C3C08[G_060C3BEC];
        cmd->w[0] = 0x5000;
        cmd->w[1] = (u16)(G_060C3C0C + 16);

        G_060C3C18[1] = G_060C3C0C;
    } else {
        G_060C3C18[1] = (u16)(G_060C3C0C + 16);
    }
}

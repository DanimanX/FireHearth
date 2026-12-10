/* ROM 0x060AF4A4 */
// @func 0x060AF4A4 DECOMPILED
#include "sh2.h"

extern void FUN_060af224(u32 out_vram);
extern void FUN_06042e00(u32 a0, u32 a1, u32 a2);
extern void FUN_06042e04(void);
extern void FUN_060af984(void);
extern void FUN_06055fbc(u32 dst, s32 val, u32 len);
extern void FUN_060af68a(u32 arg0);

/* Initializes VDP1 sprite command and lookup table layout in VRAM from the
 * configuration struct at cfg, validating against the 0x4000-entry limit. */
void FUN_060af4a4(u32 cfg)
{
    u32 base;
    u32 p4;
    u32 p5;
    u32 aligned;
    u16 cmd_cnt;
    u16 used;
    u32 vram;
    u32 vram0;
    u32 cnt;

    *(u32 *)0x060C3BE4 = (u32)*(u16 *)(cfg + 6);
    *(u32 *)0x060C3BE0 = *(u32 *)(cfg + 12);

    aligned = ((u32)*(u16 *)(cfg + 2) + 3) & 0x0000FFFC;
    FUN_060af224(0x060C3C10);

    base = 0x060C3C1C;
    cmd_cnt = (u16)(*(u16 *)(cfg + 0) + 4);
    *(u16 *)(base + 0) = cmd_cnt;
    *(u16 *)(base + 2) = cmd_cnt;
    *(u16 *)(base + 4) = (u16)aligned;
    *(u16 *)(base + 6) = (u16)((u16)aligned >> 2);
    *(u16 *)(base + 8) = *(u16 *)(cfg + 4);
    *(u16 *)(base + 10) = *(u16 *)(cfg + 4);

    used = (u16)(((*(u16 *)(base + 6) + *(u16 *)(base + 2)) << 1) + *(u16 *)(base + 10) + 1);
    if ((s32)(u32)used > 16384) {
        FUN_06042e00(0x060C58B4, 0x060C5704, 0x060C5710);
        FUN_06042e04();
    }
    *(u16 *)(base + 24) = (u16)(16384 - used);

    p4 = 0x060C3C38;
    p5 = p4 + 16;
    vram = *(u32 *)0x060C3C10 + 32;
    *(u32 *)(p4 + 0) = vram;
    *(u32 *)(p4 + 8) = vram + ((u32)*(u16 *)(base + 2) << 5);
    *(u32 *)(p5 + 0) = *(u32 *)(p4 + 8) + ((u32)*(u16 *)(base + 6) << 5);
    *(u32 *)(p5 + 8) = *(u32 *)(p5 + 0) + ((u32)*(u16 *)(base + 2) << 5);
    *(u32 *)(base + 12) = *(u32 *)(p5 + 8) + ((u32)*(u16 *)(base + 6) << 5);
    *(u32 *)(base + 20) = *(u32 *)(base + 12) + ((u32)*(u16 *)(base + 10) << 5);

    *(u16 *)(p4 + 4) = 4;
    *(u16 *)(p4 + 12) = (u16)(*(u16 *)(p4 + 4) + (u16)(*(u16 *)(base + 2) * 4));
    *(u16 *)(p5 + 4) = (u16)(*(u16 *)(p4 + 12) + (u16)(*(u16 *)(base + 6) * 4));
    *(u16 *)(p5 + 12) = (u16)(*(u16 *)(p5 + 4) + (u16)(*(u16 *)(base + 2) * 4));
    *(u16 *)(base + 16) = (u16)(*(u16 *)(p5 + 12) + (u16)(*(u16 *)(base + 6) * 4));

    FUN_060af984();

    vram0 = *(u32 *)0x060C3C10;
    *(u32 *)0x060C3C18 = vram0;
    *(u16 *)vram0 = 0x8000;
    *(u32 *)0x060C3BFC = *(u32 *)(cfg + 16);
    *(u32 *)0x060C3C00 = *(u32 *)(cfg + 20);
    cnt = (u32)*(u16 *)(cfg + 8);
    *(u32 *)0x060C3BE8 = cnt;
    *(u32 *)0x060C3BF4 = 0;

    FUN_06055fbc(*(u32 *)0x060C3C00, 255, cnt << 2);

    *(u32 *)0x060C3C14 = 0;
    *(u32 *)0x060C3BEC = 4;
    FUN_060af68a(0x00008000);

    *(u32 *)0x060C3BD8 = 0;
    *(u32 *)0x060C3BD4 = 0;
}

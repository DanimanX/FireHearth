/* ROM 0x06026614 */
// @func 0x06026614 DECOMPILED
#include "sh2.h"

extern void FUN_06056334(u8 *, u8 *);
extern s32 FUN_060067f0(u32, u32);

/* Builds a two-character name from 0x060A7D24/0x060A7D25 and appends it to
 * the record selected by the 16-bit index at 0x060BFBCC (stride 52, base
 * 0x06068B0C -- the `muls.w` product is truncated with `exts.w`), then to the
 * fixed string at 0x060A7D28, and finally opens that path with a read length
 * of 0x25E00000 (`mov.l` pool word at 0x0602667C). The handle is kept in
 * 0x060A47A4. The 16-byte buffer only has its first two bytes initialised;
 * FUN_06056334 appends at the first NUL. */
void FUN_06026614(void)
{
    u8 buf[16];
    s16 idx;
    u32 off;

    buf[0] = *(volatile u8 *)0x060A7D24;
    buf[1] = *(volatile u8 *)0x060A7D25;

    idx = *(volatile u16 *)0x060BFBCC;
    off = (u32)(u32)(s32)(s16)(52 * idx);

    FUN_06056334(buf, (u8 *)(0x06068B0C + off));
    FUN_06056334(buf, (u8 *)0x060A7D28);
    *(vu32 *)0x060A47A4 = (u32)FUN_060067f0((u32)buf, 0x25E00000);
}

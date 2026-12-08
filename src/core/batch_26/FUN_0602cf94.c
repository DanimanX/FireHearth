/* ROM 0x0602CF94 */
// @func 0x0602CF94 DECOMPILED
#include "sh2.h"

/* Shutdown sequence:
 *
 *   0x0602CF9E  r2 = *(u32 *)0x06000344; jsr @r2 with r4 = -1, r5 = 64
 *               (the RAM vector used by FUN_0600ae10 as well; see
 *               src/core/batch_13/FUN_0600ae10.c)
 *   0x0602CFAC  *(u8 *)*(u32 *)0x0606B974 = 1
 *   0x0602CFB4  *(u8 *)*(u32 *)0x0606B978 = 3
 *   0x0602CFB8  for (i = 0; i < 100; i++)
 *                   if ((u8)FUN_060b3450(6) == 0) break;
 *               (`mov #6,r4` is in the `jsr` delay slot; the result is
 *               zero-extended by `extu.b` and the loop exits when it is 0)
 *   0x0602CFCA  if (*(u32 *)0x060A4920 != 0) {
 *                   FUN_060b4954(*(u32 *)0x060A4920);   -- NULL-safe release,
 *                                                          r4 is the pointer
 *                   *(u32 *)0x060A4920 = 0;
 *               } */
extern u8 FUN_060b3450(u32 cmd);
extern void FUN_060b4954(u32 p);

#define G_06000344 (*(volatile u32 *)0x06000344)
#define G_0606B974 (*(volatile u32 *)0x0606B974)
#define G_0606B978 (*(volatile u32 *)0x0606B978)
#define G_060A4920 (*(volatile u32 *)0x060A4920)

void FUN_0602cf94(void)
{
    s32 i;
    u32 h;

    ((void (*)(s32, s32))G_06000344)(-1, 64);
    *(volatile u8 *)G_0606B974 = 1;
    *(volatile u8 *)G_0606B978 = 3;
    for (i = 0; i < 100; i++)
        if (FUN_060b3450(6) == 0)
            break;
    h = G_060A4920;
    if (h != 0) {
        FUN_060b4954(h);
        G_060A4920 = 0;
    }
}

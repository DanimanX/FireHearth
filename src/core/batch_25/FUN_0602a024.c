/* ROM 0x0602A024 */
// @func 0x0602A024 DECOMPILED
#include "sh2.h"

extern void FUN_060acce8(u32 a, u32 b);

/* Voice register and per-voice byte table in High Work RAM (pool literals
 * 0x060A16E0 and 0x060A16D8), the busy word at 0x0609CCD0 and the 16-entry
 * word table at 0x0606865E. */
#define B_060A16E0 (*(u8 *)0x060A16E0)
#define W_0609CCD0 (*(u16 *)0x0609CCD0)
#define TAB_060A16D8 ((u8 *)0x060A16D8)
#define TAB_0606865E ((const u16 *)0x0606865E)

/* Bit 7 of the (sign-extended) argument stores `arg & 15` into 0x060A16E0.
 * When bit 6 is clear and 0x0609CCD0 already reads 1 the routine returns
 * without sending anything; otherwise it sends the table word for the low
 * nibble and clears the matching byte of TAB_060A16D8.  The byte argument is
 * stored at sp+0 with `mov.b` and reloaded for both the call and the store.
 * r0 keeps the last displacement (0 or 0x0C), the routine works by side
 * effect. */
void FUN_0602a024(u32 a, u32 b)
{
    s32 v = (s16)a;
    u32 n = v & 15;

    if (v & 0x0080)
        B_060A16E0 = (u8)(a & 15);
    if (!(v & 0x0040) && W_0609CCD0 == 1)
        return;
    FUN_060acce8(TAB_0606865E[n], b & 0xFF);
    TAB_060A16D8[n] = (u8)b;
}

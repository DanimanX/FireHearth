/* ROM 0x0605008A */
// @func 0x0605008A DECOMPILED
#include "sh2.h"

/* Opens a record: byte +12 = 4, then FUN_0600ce9a(record, 1) whose result is
 * truncated to a signed byte (exts.b) and stored as a halfword at +238 (the
 * offset is the PC-relative word literal at 0x0605010A, value 0x00EE).  That
 * halfword is read back, zero-extended by extu.w, and selects one of four
 * High Work RAM blocks passed to FUN_0600b006(record+20, block); values
 * outside 0..3 skip the call (`bra` straight to the clear).  The two words at
 * +40 and +44 are then cleared. */
extern s32  FUN_0600ce9a(u8 *record, u32 flag);
extern void FUN_0600b006(u8 *dst, const void *src);

void FUN_0605008a(u8 *record)
{
    u16 state;

    *(u8 *)(record + 12) = 4;
    state = (u16)(s16)(s8)FUN_0600ce9a(record, 1);
    *(volatile u16 *)(record + 238) = state;

    switch (*(const volatile u16 *)(record + 238)) {
    case 0:
        FUN_0600b006(record + 20, (const void *)0x06082468);
        break;
    case 1:
        FUN_0600b006(record + 20, (const void *)0x06082478);
        break;
    case 2:
        FUN_0600b006(record + 20, (const void *)0x06082488);
        break;
    case 3:
        FUN_0600b006(record + 20, (const void *)0x06082498);
        break;
    default:
        break;
    }

    *(u32 *)(record + 40) = 0;
    *(u32 *)(record + 44) = 0;
}

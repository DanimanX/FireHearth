/* ROM 0x06009412 */
// @func 0x06009412 DECOMPILED
#include "sh2.h"

/* FUN_06027f16 shifts the index by 52 and returns a pointer from a table; it
 * only reads r4, but the original leaves the second argument in r5. */
extern u8 *FUN_06027f16(u32 index, u32 r5);

/* Index word feeding the record table (pool literal at 0x06009434). */
#define G_060BFBCC (*(u16 *)0x060BFBCC)

/* Point-in-rectangle test over a table of 24-byte records returned by
 * FUN_06027f16().  The first record with a null first word ends the scan and
 * the routine returns -1 (r0 = -1 before the epilogue).  For a live record
 * the fields at +8/+12/+16/+20 are sign-extended with `exts.w`; the test
 * (after `add r6,r1` and `add r7,r12`) is
 *     x >= left && left + width >= x && y >= top && top + height >= y
 * where x/y are the low 16 bits of the two arguments, stored with `mov.w`
 * at sp+0/sp+4 and reloaded with `mov.w` (zero-extended).  The index is
 * sign-extended with `exts.b` before the x24 stride, so it is a signed byte.
 * Returns the index of the first hit, or -1. */
s32 FUN_06009412(u32 x, u32 y)
{
    u16 px = (u16)x;
    u16 py = (u16)y;
    u8 *base = FUN_06027f16(G_060BFBCC, y);
    s32 i;

    for (i = 0; ; i++) {
        u8 *rec = base + (s8)i * 24;
        s32 left, top, right, bottom;

        if (*(u32 *)rec == 0)
            return -1;
        left = *(s32 *)(rec + 8);
        top = *(s32 *)(rec + 12);
        right = *(s32 *)(rec + 16) + left;
        bottom = *(s32 *)(rec + 20) + top;
        if (px >= (s16)left && (s16)right >= px &&
            py >= (s16)top && (s16)bottom >= py)
            return i;
    }
}

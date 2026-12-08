/* ROM 0x0604FF30 */
// @func 0x0604FF30 DECOMPILED
#include "sh2.h"

/* `r4` is only ever *used* (stored to the frame slot, then handed to
 * FUN_0600cb32 and indexed at +0x00F0), never written before that, so it is a
 * parameter.
 *   v = FUN_0600cb32(p);            (jsr, return value in r0)
 *   if (v >= 0x4000) return 0;      (`cmp/ge r2,r0` / bt, signed)
 *   if (p[0x00F0] != 0) return 0;   (`mov.b @(r0,r1)` then `tst`)
 *   return 1;
 * The two bounds come from the in-function pool: 0x0604FFF6 = 0x4000
 * (`mov.w`) and 0x0604FFF8 = 0x00F0 (`mov.w`).
 * FUN_0600cb32 is declared returning s32 because this caller tests r0 after
 * the call (Ghidra models it as void): it forwards to FUN_0600cb56, which
 * returns the *squared* distance between the object's +0x1c/+0x20 point and a
 * global point, so 0x4000 here is a squared-radius threshold. 0x00F0 selects
 * a byte of the same object. */
extern s32 FUN_0600cb32(u8 *p);

s32 FUN_0604ff30(u8 *p)
{
    if (FUN_0600cb32(p) < 0x4000) {
        if (*(volatile u8 *)(p + 0x00f0) == 0)
            return 1;
    }
    return 0;
}

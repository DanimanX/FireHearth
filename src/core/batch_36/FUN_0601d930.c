/* ROM 0x0601D930 */
// @func 0x0601D930 DECOMPILED
#include "sh2.h"

/* Evaluates an input/interaction trigger condition for the object passed in
 * obj against the active pad mask (0x060A13D2 & 0x060BFBBC), the target
 * object at 0x060A481C, and FUN_0600d17e(target[24]). Returns -1 if obj[18]
 * is -1, 0 if conditions are not met, or 1 (or 2 if mask became 0). */
extern u16 FUN_0600d17e(s32 arg);

#define G_060BFBBC (*(volatile u16 *)0x060BFBBC)
#define G_060A13D2 (*(volatile u16 *)0x060A13D2)
#define G_060A481C (*(u8 * volatile *)0x060A481C)
#define G_060BFBCC (*(volatile s16 *)0x060BFBCC)
#define G_060A47AC (*(volatile s16 *)0x060A47AC)

s32 FUN_0601d930(u8 *obj)
{
    u16 mask;
    u8 *target;
    s8 idx;
    u16 bits;
    s16 mode;
    s8 flags;

    if ((s8)obj[18] == -1) {
        return -1;
    }

    mask = (u16)(G_060A13D2 & G_060BFBBC);
    if (mask == 0) {
        return 0;
    }

    target = G_060A481C;
    if (*(s32 *)(target + 36) != 0) {
        return 0;
    }

    idx = (s8)target[24];
    if (idx >= 4) {
        return 0;
    }

    bits = FUN_0600d17e((s32)idx);
    mode = G_060BFBCC;

    if (mode == 10 || mode == 29) {
        if ((((s32)(u32)bits & (s32)(s8)obj[18]) & 0x7F) == 0) {
            return 0;
        }
        return (mask != 0) ? 1 : 2;
    }

    flags = (s8)obj[18];
    if ((((s32)(u32)bits & (s32)flags) & 0x7F) == 0) {
        return 0;
    }

    if (((flags >> 7) & 1) != G_060A47AC) {
        return 0;
    }

    return (mask != 0) ? 1 : 2;
}

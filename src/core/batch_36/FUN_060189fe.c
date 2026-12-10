/* ROM 0x060189FE */
// @func 0x060189FE DECOMPILED
#include "sh2.h"

/* Updates an actor object state when global flag 0x060A4858 is clear.
 * Copies byte +24 from the target object at 0x060A481C, checks field +0x114
 * against 32 to either switch state (+12) to 2 (with optional FUN_0600b006
 * call) or update sub-components at +40 and +52 via FUN_0600b432, and then
 * transitions state to 15 if the target object's state (+12) is 15. */
extern void FUN_0600b006(u8 *dst, void *src);
extern void FUN_0600b432(u8 *sub);

#define G_060A4858 (*(volatile s8 *)0x060A4858)
#define G_060A481C (*(u8 * volatile *)0x060A481C)
#define G_060BFC52 ((volatile s8 *)0x060BFC52)

void FUN_060189fe(u8 *obj)
{
    s8 idx;
    s8 off;

    if (G_060A4858 != 0) {
        return;
    }

    obj[24] = G_060A481C[24];

    if (*(s32 *)(obj + 0x114) > 32) {
        idx = (s8)obj[0xFB];
        off = (s8)(idx * 10);
        if (G_060BFC52[off] == 0) {
            FUN_0600b006(obj + 20, (void *)0x0605A484);
        }
        obj[12] = 2;
        *(s16 *)(obj + 0xF8) = 0;
    } else {
        FUN_0600b432(obj + 40);
        FUN_0600b432(obj + 52);
    }

    if ((s8)G_060A481C[12] == 15) {
        idx = (s8)obj[0xFB];
        off = (s8)(idx * 10);
        if (G_060BFC52[off] == 0) {
            FUN_0600b006(obj + 20, (void *)0x0605A494);
        }
        obj[12] = 15;
        *(s16 *)(obj + 0xF8) = 0;
    }
}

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

#define G_060A4858 (*(s8 *)0x060A4858)
#define G_060A481C (*(u8 **)0x060A481C)
#define G_060BFC52 ((s8 *)0x060BFC52)

typedef struct {
    u8 pad0[12];
    s8 f0c;
    u8 pad1[7];
    u8 f14[4];
    u8 f18;
    u8 pad2[15];
    u8 f28[12];
    u8 f34[196];
    s16 fF8;
    u8 pad3;
    s8 fFB;
    u8 pad4[0x114 - 0xFC];
    s32 f114;
} Actor;

void FUN_060189fe(Actor *obj)
{
    s8 idx;
    s8 off;

    if (G_060A4858 != 0) {
        return;
    }

    obj->f18 = G_060A481C[24];

    if (obj->f114 > 32) {
        idx = obj->fFB;
        off = (s8)(idx * 10);
        if (G_060BFC52[off] == 0) {
            FUN_0600b006(obj->f14, (void *)0x0605A484);
        }
        obj->f0c = 2;
        obj->fF8 = 0;
    } else {
        FUN_0600b432(obj->f28);
        FUN_0600b432(obj->f34);
    }

    if ((s8)G_060A481C[12] == 15) {
        idx = obj->fFB;
        off = (s8)(idx * 10);
        if (G_060BFC52[off] == 0) {
            FUN_0600b006(obj->f14, (void *)0x0605A494);
        }
        obj->f0c = 15;
        obj->fF8 = 0;
    }
}

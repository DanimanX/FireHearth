/* ROM 0x060B5A1A */
// @func 0x060B5A1A DECOMPILED
#include "sh2.h"

extern void FUN_060bb51e(void);

/* Field offsets 0x1c/0x50/0x54/0x58 are all 32-bit (`mov.l @r4`, `mov.l
 * r[35],@(r0,r14)` with r0 = 80/84/88).
 *   if (p->0x1c == 0) FUN_060bb51e(p, v);   (r5 is not reloaded: the caller's
 *                                            second argument is forwarded)
 *   else { p->0x54 = v; p->0x58 = 0; }
 *   p->0x50 = 0;                            (runs on both paths)
 * FUN_060bb51e also stores its 2nd argument at +0x54, so the two paths agree
 * on that field. */
typedef struct {
    u8 pad0[0x1C];
    u32 f1c;
    u8 pad1[0x30];
    u32 f50;
    u32 f54;
    u32 f58;
} Obj_060b5a1a;

#define FN_060BB51E ((void (*)(Obj_060b5a1a *, u32))(void *)FUN_060bb51e)

void FUN_060b5a1a(Obj_060b5a1a *p, u32 v)
{
    if (p->f1c == 0) {
        FN_060BB51E(p, v);
    } else {
        p->f54 = v;
        p->f58 = 0;
    }
    p->f50 = 0;
}

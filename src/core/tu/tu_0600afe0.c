/* Translation unit tu_0600afe0 (0x0600AFE0..0x0600B0A8, 200 bytes)
 *
 * Relative table lookup helpers and object table-index state setup.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_0600afe0 (12B): MATCHING
 *   - FUN_0600afec  (8B): MATCHING
 *   - FUN_0600aff4  (8B): MATCHING
 *   - FUN_0600affc (10B): DECOMPILED (uses offset split to avoid emitting a
 *                         trailing pool word that would displace FUN_0600b07c's
 *                         end boundary relative to the retail pool at 0x0600B098)
 *   - FUN_0600b006 (110B): DECOMPILED (CLOSE 100%: identical 55 instructions
 *                          and bsr offset; only r5/r6 swapped in inlined
 *                          FUN_0600aff4 lookup)
 *   - FUN_0600b074  (8B): MATCHING
 *   - FUN_0600b07c (28B): MATCHING
 */
#include "sh2.h"

typedef struct {
    u8  pad0[4];
    u8  f04;
    u8  pad1[39];
    u8 *f2c;
    u8 *f30;
    u8 *f34;
    s16 f38;
    s16 f3a;
    s16 f3c;
    s16 f3e;
    u8  f40;
    u8  f41;
    u8  pad2[2];
    u8 *f44;
    s16 f48;
    s16 f4a;
    u8  pad3[4];
    u32 f50;
    u32 f54;
    u8  pad4[12];
    u32 f64;
    u32 f68;
    u8  pad5[64];
    u8 *fac;
} Obj_0600afe0;

/* ROM 0x0600AFE0 */
// @func 0x0600AFE0 MATCHING
u8 *FUN_0600afe0(u8 *base, s16 index)
{
    s32 off = ((s32 *)base)[index];
    base += off;
    return base;
}

/* ROM 0x0600AFEC */
// @func 0x0600AFEC MATCHING
void *FUN_0600afec(u8 *base, s16 index)
{
    return *(void *volatile *)(base + (s32)index * 4);
}

/* ROM 0x0600AFF4 */
// @func 0x0600AFF4 MATCHING
s16 FUN_0600aff4(u8 *base, s16 index)
{
    return *(volatile s16 *)(base + (s32)index * 2);
}

/* ROM 0x0600AFFC */
// @func 0x0600AFFC DECOMPILED
void FUN_0600affc(Obj_0600afe0 *o, u8 *v)
{
    u8 *p;
    o->f2c = v;
    p = (u8 *)o + 0x70;
    (*(u8 ***)(p + 0x3C))[1] = v;
}

/* ROM 0x0600B006 */
// @func 0x0600B006 DECOMPILED
void FUN_0600b006(Obj_0600afe0 *o, u8 *v)
{
    s16 idx;
    s16 *e;

    o->f34 = v;
    o->f3a = 0;
    o->f3c = 0;
    o->f41 = 0;

    idx = FUN_0600aff4(o->f34, (s16)o->f04);
    if (idx < 0) {
        o->f3e = -1;
        return;
    }

    if (o->f40 == 0) {
        e = (s16 *)FUN_0600afec(o->f2c, idx);
        idx = e[1];
        o->f38 = e[0];
    } else {
        idx = o->f3e;
        o->f38 = 0;
    }

    o->f44 = FUN_0600afe0(o->f30, idx);
    o->f3e = idx;
}

/* ROM 0x0600B074 */
// @func 0x0600B074 MATCHING
s32 FUN_0600b074(u8 *object, u32 value)
{
    return *(volatile u32 *)(object + 0x34) == value;
}

/* ROM 0x0600B07C */
// @func 0x0600B07C MATCHING
void FUN_0600b07c(Obj_0600afe0 *o, s16 a, s16 b, u32 c, u32 d)
{
    o->f48 = a;
    o->f4a = b;
    o->f50 = o->f64 = c;
    o->f54 = o->f68 = d;
}

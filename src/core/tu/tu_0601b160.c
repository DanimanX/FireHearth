/* Translation unit tu_0601b160 (0x0601B160..0x0601B368, 520 bytes)
 *
 * Object state machine, global state byte accessors (0x0609AC3A..0x0609AC3C),
 * sub-object action trigger, and probe wrapper.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_0601b160 (118B): DECOMPILED (PARTIAL 93% of 58 insns; SHC folds
 *                          constant addresses 0x0609AC3A and 0x0609AC3B via
 *                          r6+1 whereas retail linked them as separate externs)
 *   - FUN_0601b1d6  (34B): DECOMPILED (PARTIAL 81% of 16 insns)
 *   - FUN_0601b1f8   (6B): DECOMPILED (CLOSE 100% of 3 insns; mov.l pool
 *                          displacement differs by 8B due to constant-address
 *                          folding of 0x0609AC3A/B in FUN_0601b160)
 *   - FUN_0601b20a (190B): DECOMPILED (PARTIAL 75% of 95 insns; retail range
 *                          in symbols.txt includes the 28B mid-function pool
 *                          at 0x0601B234..0x0601B24F)
 *   - FUN_0601b2f2  (78B): DECOMPILED (PARTIAL 80% of 39 insns; retail uses
 *                          linker-relaxed bsr to FUN_0601b368/FUN_0601b5fc)
 *
 * Also contains three unlisted TU-local functions at 0x0601B1FE, 0x0601B204,
 * and 0x0601B2E4 that share the TU literal pools.
 */
#include "sh2.h"

extern void FUN_0600ac00(void);
extern void FUN_0601d0a6(void);
extern void FUN_0602c84c(void);

#define G_0609AC3A (*(s8 *)0x0609AC3A)
#define G_0609AC3B (*(s8 *)0x0609AC3B)
#define G_0609AC3C (*(s8 *)0x0609AC3C)
#define G_060A1448 (*(u32 *)0x060A1448)
#define G_060A144C (*(u32 *)0x060A144C)
#define G_060BFBB8 (*(s8 *)0x060BFBB8)
#define G_060BFBB9 (*(s8 *)0x060BFBB9)

#define CALL_0600AC00 ((void (*)(void *))(void *)FUN_0600ac00)
#define CALL_0601D0A6 ((void (*)(s32, s32))(void *)FUN_0601d0a6)
#define CALL_0602C84C ((void (*)(s32, s32, s32))(void *)FUN_0602c84c)

extern s32 FUN_0601b368(void *obj);
extern s32 FUN_0601b5fc(void *obj);

typedef struct {
    u8  pad0[0x14];
    u16 f14;        /* +0x14 */
    u8  pad1[0x46];
    s16 f5c;        /* +0x5C */
    u8  pad2[0x2C];
    s8  f8a;        /* +0x8A */
    s8  f8b;        /* +0x8B */
} SubObj_0601b160;

typedef struct {
    u8               pad0[0x10];
    s8               f10;       /* +0x10 */
    s8               f11;       /* +0x11 */
    u8               pad1[0x5E];
    SubObj_0601b160 *sub;       /* +0x70 */
    u8               pad2[0x0C];
    u16              flags;     /* +0x80 */
    u8               pad3[0x07];
    s8               f89;       /* +0x89 */
    u8               pad4[0x08];
    s8               f92;       /* +0x92 */
    u8               pad5[0x68];
    s8               ffb;       /* +0xFB */
} Obj_0601b160;

s32 FUN_0601b20a(Obj_0601b160 *obj);
s32 FUN_0601b2f2(Obj_0601b160 *obj);

/* ROM 0x0601B160 */
// @func 0x0601B160 DECOMPILED
s32 FUN_0601b160(Obj_0601b160 *obj)
{
    switch (G_0609AC3B) {
    case -2:
    case -1:
    case 0:
        return FUN_0601b20a(obj);
    case 1:
        G_0609AC3A = 90;
        G_0609AC3B = 2;
        /* fall through */
    case 2:
        if (--G_0609AC3A > 0) {
            if ((G_060A144C & 3) == 0) {
                if ((G_060A1448 & 1) != 0) {
                    obj->flags |= 1;
                } else {
                    obj->flags &= 0xFFFE;
                }
            }
        } else {
            obj->flags &= 0xFFFE;
            G_0609AC3B = 0;
            G_0609AC3C = 0;
        }
        return 0;
    }
    return 0;
}

/* ROM 0x0601B1D6 */
// @func 0x0601B1D6 DECOMPILED
s32 FUN_0601b1d6(void)
{
    s32 v = G_0609AC3B;

    if (v == -1) {
        return 0;
    }
    if (v != -2) {
        G_0609AC3B = 1;
        return 1;
    }
    return 1;
}

/* ROM 0x0601B1F8 */
// @func 0x0601B1F8 DECOMPILED
void FUN_0601b1f8(s8 value)
{
    G_0609AC3B = value;
}

/* Unlisted TU-local accessor at 0x0601B1FE */
void FUN_0601b1fe(s8 value)
{
    G_0609AC3C = value;
}

/* Unlisted TU-local accessor at 0x0601B204 */
s32 FUN_0601b204(void)
{
    return G_0609AC3C;
}

/* ROM 0x0601B20A */
// @func 0x0601B20A DECOMPILED
s32 FUN_0601b20a(Obj_0601b160 *obj)
{
    SubObj_0601b160 *sub;
    s16 val;
    u16 id;

    if (obj->f10 != 0 || obj->f11 != 0) {
        return -1;
    }
    if (obj->f89 <= 0) {
        return 0;
    }
    sub = obj->sub;
    if (sub == 0) {
        return 0;
    }
    if ((sub->f5c & 0x0600) == 0) {
        return 0;
    }

    val = sub->f8a;
    if (val != 0) {
        if (obj->f92 == 0) {
            obj->f10 = 1;
            obj->f11 = 1;
        }
        obj->f92 = (s8)val;
        CALL_0601D0A6(-val, 0);
        CALL_0602C84C(3, obj->ffb * 2 + 20, 5);
        G_0609AC3B = 0;
        return 1;
    }

    obj->f10 = 1;
    id = sub->f14;
    if (id == 0x0410 || (id >= 0x046A && id <= 0x0470)) {
        G_0609AC3B = 0;
        return 1;
    }
    G_0609AC3B = -2;
    return 2;
}

/* Unlisted TU-local wrapper at 0x0601B2E4 */
s32 FUN_0601b2e4(Obj_0601b160 *obj)
{
    return !FUN_0601b2f2(obj);
}

/* ROM 0x0601B2F2 */
// @func 0x0601B2F2 DECOMPILED
s32 FUN_0601b2f2(Obj_0601b160 *obj)
{
    s32 a;
    s32 b;
    s32 res;

    if (G_060BFBB8 != 0 && G_060BFBB9 != 0) {
        CALL_0600AC00(obj);
    }

    a = FUN_0601b368(obj);
    b = FUN_0601b5fc(obj);
    res = (a || b);
    if (!res) {
        obj->f92 = 0;
    }
    return res;
}

/* Translation unit tu_060baaf4 (0x060BAAF4..0x060BAF70, 1148 bytes) */
#include "sh2.h"

extern void FUN_060baacc(u32 handle, u32 node, u32 arg2);
extern void FUN_060bb378(u32 sub, u32 node);
extern u32 FUN_060bb144(u32 *ctx);
extern u32 FUN_060bb196(u32 *ctx);
extern u32 FUN_060bb278(u32 *ctx);
extern s32 FUN_06055958(s32 divisor, s32 dividend);
extern u32 FUN_060bb338(u32 p);
extern u32 FUN_060baa84(u32 p, u32 t);
extern void FUN_060bb34a(s32 *obj);
extern void FUN_060b5cf4(u32 *out, u32 idx);

#define P_060C46C8 (*(u32 *)0x060C46C8)
#define POOL_060BADEC (*(u32 *)0x060BADEC)

typedef struct {
    u32 pad00[6];   /* 0x00 .. 0x14 */
    u32 f_18;       /* 0x18 */
    u32 f_1c;       /* 0x1C */
    u32 pad20[5];   /* 0x20 .. 0x30 */
    s32 f_34;       /* 0x34 */
} Obj_060bab3a;

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0c;
    u32 f10;
    u32 f14;
} Obj_060bab54;

u32 FUN_060bab2a(u32 p, u32 v);
void FUN_060bab36(void *obj, u32 value);
s32 FUN_060bacf2(u32 *ctx, u32 *result_out);
u32 FUN_060badf0(u32 p);
u32 FUN_060bae68(s32 *obj);

/* @func 0x060baaf4 DECOMPILED */
/* Constructor: clears the words 0..4 of the object, stores 1 at word 5, zeroes
 * words 6, 7 and 8 (all with r13 = 0, `mov.l r13,@(disp,r14)`), calls
 * FUN_060bab36(obj, 1) - r5 = 1 comes from `mov #1,r3` / `mov r3,r5` - then
 * clears word 13 (+52) and calls FUN_060bab2a(obj, 3) (`mov #3,r5`).
 * The object pointer is returned (`mov r14,r0`). */
u32 *FUN_060baaf4(u32 *obj)
{
    obj[0] = 0;
    obj[1] = 0;
    obj[2] = 0;
    obj[3] = 0;
    obj[4] = 0;
    obj[5] = 1;
    obj[6] = 0;
    obj[7] = 0;
    obj[8] = 0;

    FUN_060bab36(obj, 1);

    obj[13] = 0;

    FUN_060bab2a((u32)obj, 3);

    return obj;
}

/* @func 0x060BAB2A MATCHING */
// Byte-exact with Hitachi SHC 5.0r32 `-O1 -speed` (`make verify SHC=1`);
// neither GNU compiler in this repository reproduces it.
/* Swaps the word at +0x38 for the new value, returns the old one and resets
 * the two words at +0x24 and +0x28. */
u32 FUN_060bab2a(u32 p, u32 v)
{
    u32 old = *(volatile u32 *)(p + 0x38);

    *(volatile u32 *)(p + 0x38) = v;
    *(volatile u32 *)(p + 0x24) = 0;
    *(volatile u32 *)(p + 0x28) = 0;
    return old;
}

/* @func 0x060BAB36 MATCHING */
/* 32-bit field store at +0x2C of the object in r4.
 *   ROM: 00 0b (rts) / 14 5b (mov.l r5,@(44,r4))
 * The store is executed in the `rts` delay slot, so the original source did
 * not qualify the access `volatile`; GCC only schedules a store there for
 * ordinary memory. The field offset 44 = 0x2C fits the `mov.l @(disp,r4)`
 * displacement range, so it is addressed directly. r4 is read before any
 * write, so it is the only pointer argument; r5 is the value being stored.
 * The object type behind r4 is not recovered, so the field is named by its
 * offset only. */
void FUN_060bab36(void *obj, u32 value)
{
    *(u32 *)((u8 *)obj + 0x2C) = value;
}

/* @func 0x060BAB3A MATCHING */
/* Sets +0x18 = v, clears +0x1C, and clears +0x34 if it was 6. */
void FUN_060bab3a(Obj_060bab3a *p, u32 v)
{
    p->f_18 = v;
    p->f_1c = 0;
    if (p->f_34 == 6)
        p->f_34 = 0;
}

/* @func 0x060BAB54 MATCHING */
/* Exchange a 32-bit field at offset 0x14 of the object in r4:
 * load the old value into r0, then store the new one (r5) over it in the delay
 * slot of `rts`. Returns the previous value.
 *
 * Verified byte-identical under both Hitachi SHC 5.0r32 (-optimize=1 -speed)
 * and modern sh-elf-gcc 13. */
u32 FUN_060bab54(Obj_060bab54 *o, u32 value)
{
    u32 old = o->f14;

    o->f14 = value;
    return old;
}

/* @func 0x060BAB5A MATCHING */
// Byte-exact with Hitachi SHC 5.0r32 `-O1 -speed` (`make verify SHC=1`);
// neither GNU compiler in this repository reproduces it.
/* Sets the 32-bit field at offset 0x30 (word index 12) of the object in r4 to
 * 1. The store sits in the delay slot of `rts`; r0 is not written, so the
 * routine returns nothing. */
void FUN_060bab5a(u32 *object)
{
    object[12] = 1;
}

/* @func 0x060BAB66 DECOMPILED */
/* Polls FUN_060bacf2 until the sub-object at (handle + 108) reaches state
 * 0, 6, or 7 (or until the global retry counter at *(u32*)0x060C46C8 + 0xC8
 * exceeds 0x00600000), then flushes any pending nodes at +12 and +16 and
 * sets the state at +52 to 6. */
void FUN_060bab66(u32 handle, u32 arg2)
{
    u32 status;
    u32 sub;
    u32 state;
    s32 cnt;
    u32 node;

    sub = handle + 108;
    *(u32 *)(P_060C46C8 + 0xC8) = 0;

    for (;;) {
        state = *(u32 *)(sub + 52);
        if (state == 0 || state == 6 || state == 7) {
            break;
        }
        FUN_060bacf2((u32 *)handle, &status);
        cnt = *(s32 *)(P_060C46C8 + 0xC8) + 1;
        *(s32 *)(P_060C46C8 + 0xC8) = cnt;
        if (cnt > 0x00600000) {
            break;
        }
    }

    if (*(u32 *)(sub + 12) != 0) {
        FUN_060baacc(handle, *(u32 *)(sub + 12), arg2);
        node = *(u32 *)(sub + 12);
        *(u32 *)(sub + 28) += *(u32 *)(node + 12);
        *(u32 *)(sub + 12) = 0;
    }

    if (*(u32 *)(sub + 16) != 0) {
        FUN_060bb378(sub, *(u32 *)(sub + 16));
        *(u32 *)(sub + 16) = 0;
    }

    *(u32 *)(sub + 52) = 6;
}

/* @func 0x060BABFC DECOMPILED */
/* Bounded retry loop around FUN_060bacf2.
 *
 * The retry count comes from the state word at object+108+56: states 0..2 use
 * 2 tries when the word at +108+52 is non-zero and 1 try otherwise, every
 * other state uses 1.  FUN_060bacf2(object, second_argument) is called once
 * per try; a result of 7 ends the loop immediately, as does any result other
 * than 0 and 6, while 0 or 6 retries until the count is exhausted (the loop
 * guard is a signed cmp/ge against 0 before the first pass).  The last result
 * is returned in r0. */
s32 FUN_060babfc(u32 object, u32 arg)
{
    u8 *p = (u8 *)(object + 108);
    s32 tries;
    s32 i;
    s32 result = 0;

    switch (*(const volatile u32 *)(p + 56)) {
    case 0:
    case 1:
    case 2:
        tries = (*(const volatile u32 *)(p + 52) != 0) ? 2 : 1;
        break;
    default:
        tries = 1;
        break;
    }

    for (i = 0; i < tries; i++) {
        result = FUN_060bacf2((u32 *)object, (u32 *)arg);
        if (result == 7)
            break;
        if (result != 0 && result != 6)
            break;
    }

    return result;
}

/* @func 0x060BAC7E DECOMPILED */
/* Steps the small state machine that lives at obj+108 and returns its new
 * state word (obj+160).
 *
 * Evidence:
 *   r14 = obj+108, so the fields are: +12 -> 120 (`mov.l @(12,r14)`),
 *   +24 -> 132, +28 -> 136, +48 -> 156, +52 -> 160.
 *   `mov.l @(24,r14),r3` / `cmp/pl r3` returns 6 (`mov #6,r0` in the bra delay
 *   slot) when the +132 limit is not positive.
 *   `mov.l @(48,r14),r0` / `tst r0,r0`: zero returns the state word
 *   (`bra` to the epilogue with `mov.l @(52,r14),r0` in the delay slot).
 *   Otherwise the state word is dispatched at 0x060BACE0: 0 enters the start
 *   path (`bsr 0x060BADF0` = FUN_060badf0(obj), then +120 zero returns the
 *   state, else the state word is set to 5 and the body is shared), 5 enters
 *   the body directly, anything else just returns the state word.
 *   Body: `mov #-1,r6` / `mov.l @(12,r14),r5` / pool 0x060BAD48 = 0x060BAACC ->
 *   FUN_060baacc(obj, +120, -1), then +136 accumulates `*(u32 *)(+120)`
 *   (`mov.l @(12,r2),r3`, `add r3,r2`, `mov.l r2,@(28,r14)`), +120 is cleared
 *   and the state word becomes 6 when +136 has reached +132, else 0. */
u32 FUN_060bac7e(u8 *obj)
{
    u32 *st = (u32 *)(obj + 108);   /* st[3]=+120 st[6]=+132 st[7]=+136
                                       st[12]=+156 st[13]=+160 */

    if ((s32)st[6] <= 0)
        return 6;

    if (st[12] == 0)
        return st[13];

    if (st[13] != 0 && st[13] != 5)
        return st[13];

    if (st[13] == 0) {
        FUN_060badf0((u32)obj);
        if (st[3] == 0)
            return st[13];
        st[13] = 5;
    }

    FUN_060baacc((u32)obj, st[3], (u32)-1);
    st[7] += *(u32 *)st[3];
    st[3] = 0;
    st[13] = (st[7] >= st[6]) ? 6 : 0;

    return st[13];
}

/* @func 0x060BACF2 DECOMPILED */
s32 FUN_060bacf2(u32 *ctx, u32 *result_out)
{
    u32 *ctx_base;
    u32 zero;
    u32 result;
    u32 state;
    u32 field48;
    u32 field52;
    u32 field12;
    u32 field16;
    u32 field28;
    u32 field32;
    u32 field8;
    u32 temp;

    ctx_base = ctx + 27;
    zero = 0;
    result = zero;
    field48 = *(u32 *)((u8 *)ctx_base + 108);
    if ((s32)field48 > (s32)zero) {
        result = zero;
        goto store_result;
    }
    field52 = *(u32 *)((u8 *)ctx_base + 120);
    if (field52 != 0) {
        field52 = *(u32 *)((u8 *)ctx_base + 124);
        goto dispatch;
    }
    field52 = *(u32 *)((u8 *)ctx_base + 124);

dispatch:
    if (field52 == 0) {
        result = FUN_060badf0((u32)ctx);
        field12 = *(u32 *)((u8 *)ctx_base + 24);
        if (field12 == 0) {
            goto store_result;
        }
        state = 1;
        *(u32 *)((u8 *)ctx_base + 124) = state;
        result = FUN_060bae68((s32 *)ctx_base);
        field16 = *(u32 *)((u8 *)ctx_base + 28);
        if (field16 == 0) {
            goto store_result;
        }
        state = 2;
        *(u32 *)((u8 *)ctx_base + 124) = state;
        result = FUN_060bb144(ctx_base);
        if (result == 0) {
            goto store_result;
        }
        state = 3;
        *(u32 *)((u8 *)ctx_base + 124) = state;
        result = FUN_060bb196(ctx);
        if (result == 0) {
            goto store_result;
        }
        state = 4;
        *(u32 *)((u8 *)ctx_base + 124) = state;
        result = FUN_060bb278(ctx_base);
        if ((s32)result < 0) {
            goto store_result;
        }
        result = 1;
        state = 5;
        *(u32 *)((u8 *)ctx_base + 124) = state;
        field12 = *(u32 *)((u8 *)ctx_base + 24);
        field32 = *(u32 *)((u8 *)ctx_base + 44);
        field8 = *(u32 *)((u8 *)field12 + 8);
        if (field8 != field32) {
            field12 = *(u32 *)((u8 *)ctx_base + 24);
            temp = POOL_060BADEC;
            ((u32 (*)(u32 *, u32, u32))temp)(ctx, field12, (u32)-1);
            field12 = *(u32 *)((u8 *)ctx_base + 24);
            field12 = *(u32 *)field12;
            field28 = *(u32 *)((u8 *)ctx_base + 40);
            field28 = field28 + field12;
            *(u32 *)((u8 *)ctx_base + 40) = field28;
            *(u32 *)((u8 *)ctx_base + 24) = zero;
        }
        field16 = *(u32 *)((u8 *)ctx_base + 28);
        FUN_060bb378((u32)ctx_base, field16);
        *(u32 *)((u8 *)ctx_base + 28) = zero;
        field28 = *(u32 *)((u8 *)ctx_base + 40);
        temp = *(u32 *)((u8 *)ctx_base + 96);
        if ((s32)field28 >= (s32)temp) {
            state = 6;
            *(u32 *)((u8 *)ctx_base + 124) = state;
        } else {
            *(u32 *)((u8 *)ctx_base + 124) = zero;
        }
        goto store_result;
    }
    if (field52 == 1) {
        goto case_1;
    }
    if (field52 == 2) {
        goto case_2;
    }
    if (field52 == 3) {
        goto case_3;
    }
    if (field52 == 4) {
        goto case_4;
    }
    if (field52 == 5) {
        goto case_5;
    }

case_1:
    state = 1;
    *(u32 *)((u8 *)ctx_base + 124) = state;
    result = FUN_060bae68((s32 *)ctx_base);
    field16 = *(u32 *)((u8 *)ctx_base + 28);
    if (field16 == 0) {
        goto store_result;
    }
    goto case_2;

case_2:
    state = 2;
    *(u32 *)((u8 *)ctx_base + 124) = state;
    result = FUN_060bb144(ctx_base);
    if (result == 0) {
        goto store_result;
    }
    goto case_3;

case_3:
    state = 3;
    *(u32 *)((u8 *)ctx_base + 124) = state;
    result = FUN_060bb196(ctx);
    if (result == 0) {
        goto store_result;
    }
    goto case_4;

case_4:
    state = 4;
    *(u32 *)((u8 *)ctx_base + 124) = state;
    result = FUN_060bb278(ctx_base);
    if ((s32)result < 0) {
        goto store_result;
    }
    goto case_5;

case_5:
    result = 1;
    state = 5;
    *(u32 *)((u8 *)ctx_base + 124) = state;
    field12 = *(u32 *)((u8 *)ctx_base + 24);
    field32 = *(u32 *)((u8 *)ctx_base + 44);
    field8 = *(u32 *)((u8 *)field12 + 8);
    if (field8 != field32) {
        field12 = *(u32 *)((u8 *)ctx_base + 24);
        temp = POOL_060BADEC;
        ((u32 (*)(u32 *, u32, u32))temp)(ctx, field12, (u32)-1);
        field12 = *(u32 *)((u8 *)ctx_base + 24);
        field12 = *(u32 *)field12;
        field28 = *(u32 *)((u8 *)ctx_base + 40);
        field28 = field28 + field12;
        *(u32 *)((u8 *)ctx_base + 40) = field28;
        *(u32 *)((u8 *)ctx_base + 24) = zero;
    }
    field16 = *(u32 *)((u8 *)ctx_base + 28);
    FUN_060bb378((u32)ctx_base, field16);
    *(u32 *)((u8 *)ctx_base + 28) = zero;
    field28 = *(u32 *)((u8 *)ctx_base + 40);
    temp = *(u32 *)((u8 *)ctx_base + 96);
    if ((s32)field28 >= (s32)temp) {
        state = 6;
        *(u32 *)((u8 *)ctx_base + 124) = state;
    } else {
        *(u32 *)((u8 *)ctx_base + 124) = zero;
    }

store_result:
    *result_out = result;
    return (s32)result;
}

/* @func 0x060BADF0 DECOMPILED */
/* Clamps a frame budget and (re)opens a stream descriptor.
 *   f = arg1 + 108 (`add #108,r14`) is the working record.
 *   t = min(*(u32 *)(f+24) - *(u32 *)(f+28), *(u32 *)(f+20))  (signed:
 *       `cmp/ge r5,r4`).
 *   if ((s32)*(u32 *)(f+44) > 1) {        (`cmp/gt` with r3 = 1)
 *       if (*(u32 *)(f+12) != 0)
 *           t = FUN_06055958(divisor = *(u32 *)(f+44),
 *                            dividend = *(u32 *)(*(u32 *)(f+12)+8)
 *                                       - *(u32 *)(f+32));
 *       q = FUN_06055958(divisor = *(u32 *)(f+44),
 *                        dividend = FUN_060BB338(f));
 *       if ((s32)t >= (s32)q) t = q;
 *   }
 * FUN_06055958 is the signed divide helper: it reads the divisor in r0 and
 * the dividend in r1 (see src/core/batch_22/FUN_060088ea.c), which matches
 * the `mov.l @(44,r14),r0` / `mov r0,r1` setup around each `jsr`.
 *   if (*(u32 *)(f+12) == 0) {
 *       r = FUN_060BAA84(arg1, t);       (`mov r13,r5`, `mov.l @r15,r4`)
 *       *(u32 *)(f+12) = r;
 *       if (r != 0) *(u32 *)(f+32) = 0;
 *   }
 * The frame slot at sp holds arg1 for that call; the routine returns
 * nothing. */
u32 FUN_060badf0(u32 p)
{
    u32 f = p + 108;
    u32 t, q, div;

    t = *(u32 *)(f + 24) - *(u32 *)(f + 28);
    if ((s32)t >= (s32)*(u32 *)(f + 20))
        t = *(u32 *)(f + 20);

    if ((s32)*(u32 *)(f + 44) > 1) {
        if (*(u32 *)(f + 12) != 0) {
            div = *(u32 *)(f + 44);
            t = (u32)FUN_06055958((s32)div,
                                  (s32)(*(u32 *)(*(u32 *)(f + 12) + 8)
                                        - *(u32 *)(f + 32)));
        }
        div = *(u32 *)(f + 44);
        q = (u32)FUN_06055958((s32)div, (s32)FUN_060bb338(f));
        if ((s32)t >= (s32)q)
            t = q;
    }

    if (*(u32 *)(f + 12) == 0) {
        q = FUN_060baa84(p, t);
        *(u32 *)(f + 12) = q;
        if (q != 0)
            *(u32 *)(f + 32) = 0;
    }

    return 0;
}

/* @func 0x060BAE68 DECOMPILED */
/* Allocates or resizes a buffer within the object, then finalizes. */
u32 FUN_060bae68(s32 *obj)
{
    s32 field_44;
    s32 field_12;
    s32 field_32;
    s32 *linked;
    s32 alloc_size;
    s32 result;

    field_44 = obj[0x11];
    field_12 = obj[0x03];

    if (field_44 > 1) {
        linked = (s32 *)field_12;
        field_12 = linked[2];
        alloc_size = obj[0x08];
        result = alloc_size;
    } else {
        field_12 = obj[0x03];
        field_32 = obj[0x08];
        linked = (s32 *)field_12;
        alloc_size = linked[2] - field_32;
        result = (s32)FUN_060bb338((u32)obj);
        if (alloc_size >= 0) {
            result = (s32)FUN_060bb338((u32)obj);
        }
    }

    FUN_060bb34a(obj);
    return (u32)result;
}

/* @func 0x060BAF2C DECOMPILED */
/* Switch-case body (the symbol name comes from the jump table that reaches
 * it).  It asks FUN_060b5cf4 for byte 0 of the table at 0x060C46E8 and
 * reports whether that byte is 1.
 *   sts.l pr ; mov #0,r5 ; add #-4,r15 ; jsr FUN_060b5cf4 ; mov r15,r4
 *   mov.l @r15,r0 ; cmp/eq #1,r0 ; bf -> mov #0,r0 */
u32 caseD_0(void)
{
    u32 local;

    FUN_060b5cf4(&local, 0);
    return local == 1;
}

/* Translation unit tu_0601d930 (0x0601D930..0x0601DCC2, 914 bytes)
 *
 * Trigger/event condition evaluators, event-flag bitmap (set/clear/test),
 * display fade wait loops, and byte field accessors at offset +0xE8.
 */
#include "sh2.h"

extern void vdp2_enable_display(void);
extern void vdp2_disable_display(void);
extern void FUN_06005b24(void);
extern void FUN_0600612c(void);
extern void FUN_06006134(void);
extern void FUN_0600613c(void);
extern void FUN_06006144(void);
extern void FUN_0600d17e(void);
extern void FUN_06041670(void);
extern void FUN_060416c4(void);
extern void FUN_0602de62(void);
extern void FUN_060164e8(void);
extern void FUN_0601b1f8(void);

#define CALL_06004AF6 ((void (*)(void))(void *)vdp2_enable_display)
#define CALL_06004B74 ((void (*)(void))(void *)vdp2_disable_display)
#define CALL_06005B24 ((void (*)(void))(void *)FUN_06005b24)
#define CALL_0600612C ((void (*)(void))(void *)FUN_0600612c)
#define CALL_06006134 ((void (*)(void))(void *)FUN_06006134)
#define CALL_0600613C ((u32 (*)(void))(void *)FUN_0600613c)
#define CALL_06006144 ((s32 (*)(void))(void *)FUN_06006144)
#define CALL_0600D17E ((u16 (*)(s32))(void *)FUN_0600d17e)

u32 FUN_0601dbae(u16 idx);

#define G_0607AF5E (*(s16 *)0x0607AF5E)
#define G_060A13D2 (*(u16 *)0x060A13D2)
#define G_060A47AC (*(s16 *)0x060A47AC)
#define G_060A481C (*(u8 **)0x060A481C)
#define G_060BFBBC (*(u16 *)0x060BFBBC)
#define G_060BFBCC (*(s16 *)0x060BFBCC)
#define G_060BFC6A ((u8 *)0x060BFC6A)

typedef struct {
    s16 id;       /* +0x00 */
    s16 pad02;    /* +0x02 */
    s16 flags[3]; /* +0x04..+0x08 */
    s16 x1;       /* +0x0A */
    s16 y1;       /* +0x0C */
    s16 x2;       /* +0x0E */
    s16 y2;       /* +0x10 */
    s8  f12;      /* +0x12 */
    s8  f13;      /* +0x13 */
} TriggerObj;

typedef struct {
    u8 pad[0xE8];
    s8 fE8;       /* +0xE8 */
} ObjE8;

s32 FUN_0601dc50(ObjE8 *p, s8 v);

/* ROM 0x0601D930 */
// @func 0x0601D930 DECOMPILED
s32 FUN_0601d930(TriggerObj *obj)
{
    u16 mask;
    u8 *target;
    s8 idx;
    u16 bits;
    s16 mode;
    s8 flags;

    if (obj->f12 == -1) {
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

    bits = CALL_0600D17E((s32)idx);
    mode = G_060BFBCC;

    if (mode == 10 || mode == 29) {
        if ((((s32)(u32)bits & (s32)obj->f12) & 0x7F) == 0) {
            return 0;
        }
        return (mask != 0) ? 1 : 2;
    }

    flags = obj->f12;
    if ((((s32)(u32)bits & (s32)flags) & 0x7F) == 0) {
        return 0;
    }

    if (((flags >> 7) & 1) != G_060A47AC) {
        return 0;
    }

    return (mask != 0) ? 1 : 2;
}

/* ROM 0x0601D9E4 */
// @func 0x0601D9E4 DECOMPILED
s32 FUN_0601d9e4(s16 *param)
{
    s16 flag_val;
    s16 *p;
    s32 i;
    s32 ret;
    s16 entry;

    flag_val = G_0607AF5E;
    if (flag_val < 0) {
        if ((flag_val & 0x7FFF) == param[0]) {
            G_0607AF5E = 0;
            return 1;
        }
    }

    p = param + 2;
    ret = -1;
    for (i = 0; i < 3; i++) {
        entry = *p++;
        if (entry == -1) {
            return ret;
        }
        if ((s16)FUN_0601dbae((u16)(entry & 0x7FFF)) != (((s32)entry >> 15) & 1)) {
            return 0;
        }
        ret = 1;
    }

    return ret;
}

/* ROM 0x0601DA8E */
// @func 0x0601DA8E DECOMPILED
s8 FUN_0601da8e(TriggerObj *obj)
{
    u8 *player;
    s16 px;
    s16 py;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;

    player = G_060A481C;
    px = (s16)((*(u32 *)(player + 28) + 0x00008000UL) >> 16);
    py = (s16)((*(u32 *)(player + 32) + 0x00008000UL) >> 16);

    x1 = obj->x1;
    y1 = obj->y1;
    x2 = obj->x2;
    y2 = obj->y2;

    if (x1 < 0 || y1 < 0 || x2 < 0 || y2 < 0) {
        return -1;
    }

    if (px < x1) {
        return (obj->f13 = 0);
    }
    if (py < y1) {
        return (obj->f13 = 0);
    }
    if (x2 < px) {
        return (obj->f13 = 0);
    }
    if (y2 < py) {
        return (obj->f13 = 0);
    }

    if (obj->f12 != -1) {
        return (obj->f13 = 1);
    }

    if (obj->f13 == 0) {
        return (obj->f13 = 1);
    }

    return 0;
}

/* Unlisted retail helper at ROM 0x0601DB4E */
void FUN_0601db4e(void)
{
    CALL_06005B24();
}

/* Unlisted retail helper at ROM 0x0601DB54 */
void FUN_0601db54(s16 a)
{
    ((void (*)(s16, void *))(void *)FUN_06041670)(a, *(void **)0x0609AC5C);
    ((void (*)(void))(void *)FUN_060416c4)();
}

/* ROM 0x0601DB64 */
// @func 0x0601DB64 DECOMPILED
void FUN_0601db64(u16 idx)
{
    G_060BFC6A[idx >> 3] |= (u8)(1 << (idx & 7));
}

/* ROM 0x0601DB88 */
// @func 0x0601DB88 DECOMPILED
void FUN_0601db88(u16 idx)
{
    G_060BFC6A[idx >> 3] &= (u8)~(1 << (idx & 7));
}

/* ROM 0x0601DBAE */
// @func 0x0601DBAE DECOMPILED
u32 FUN_0601dbae(u16 idx)
{
    return (G_060BFC6A[idx >> 3] & (1 << (idx & 7))) != 0;
}

/* Unlisted retail helper at ROM 0x0601DBD6 */
void FUN_0601dbd6(s32 a0, s32 a1, s32 a2, s32 a3, s8 a4, s8 a5)
{
    ((void (*)(s32, s32, s32, s32, s8, s8))0x0602DE40)(a0, a1, a2, a3, a4, a5);
    ((void (*)(void))(void *)FUN_0602de62)();
}

/* ROM 0x0601DBF4 */
// @func 0x0601DBF4 MATCHING
void FUN_0601dbf4(void)
{
}

/* ROM 0x0601DBF8 */
// @func 0x0601DBF8 DECOMPILED
void FUN_0601dbf8(void)
{
    CALL_06004AF6();
    CALL_0600612C();
    while (CALL_0600613C() != 1) {
        CALL_06005B24();
    }
}

/* ROM 0x0601DC26 */
// @func 0x0601DC26 DECOMPILED
void FUN_0601dc26(void)
{
    CALL_06006134();
    while (CALL_06006144() != 1) {
        CALL_06005B24();
    }
    CALL_06004B74();
}

/* ROM 0x0601DC50 */
// @func 0x0601DC50 DECOMPILED
s32 FUN_0601dc50(ObjE8 *p, s8 v)
{
    s32 old = p->fE8;

    p->fE8 = v;
    return old;
}

/* ROM 0x0601DC5A */
// @func 0x0601DC5A DECOMPILED
s32 FUN_0601dc5a(ObjE8 *base)
{
    return (s32)base->fE8;
}

/* Unlisted retail helper at ROM 0x0601DC60 */
s32 FUN_0601dc60(ObjE8 *p)
{
    return FUN_0601dc50(p, 0);
}

/* Unlisted retail helper at ROM 0x0601DCA0 */
void FUN_0601dca0(s8 v)
{
    u8 **arr = (u8 **)0x060A4828;
    u8 *p0 = arr[0];
    u8 *p1 = arr[1];
    u8 *p2 = arr[2];

    p2[0x11D] = (u8)v;
    p1[0x11D] = (u8)v;
    p0[0x11D] = (u8)v;
}

/* Unlisted retail helper at ROM 0x0601DCB2 */
void FUN_0601dcb2(void)
{
    ((void (*)(void))(void *)FUN_060164e8)();
    ((void (*)(s32))(void *)FUN_0601b1f8)(0);
}

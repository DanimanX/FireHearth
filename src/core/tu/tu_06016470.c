/* Translation unit tu_06016470 (0x06016470..0x060165B4, 324 bytes)
 *
 * Player/actor state transitions sharing a 13-word literal pool at
 * 0x06016580..0x060165B4.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - All 6 functions land at their exact retail offsets and sizes, and all
 *     13 literal pool words match retail in exact order.
 *   - FUN_060164e8 (44B), FUN_06016514 (28B), FUN_06016530 (28B), and
 *     FUN_0601654c (50B) are byte-identical (MATCHING).
 *   - FUN_06016470 (76B) and FUN_060164bc (44B) match in length, control
 *     flow, and pool offsets, differing only in scratch register allocation.
 */
#include "sh2.h"

extern void FUN_06039390(void);
extern void FUN_0600b006(void);
extern void FUN_0600b432(void);

typedef struct {
    u8  pad0[12];
    s8  f0c;
    s8  f0d;
    s8  f0e;
    u8  pad1[5];
    u8  f14[20];
    u8  f28[12];
    u8  f34[24];
    s16 f4c;
} Actor_06016470;

typedef struct {
    s8 pad[6];
    s8 max;
    s8 cur;
    s8 pad2[2];
} Slot_06016470;

#define G_060BFC30 (*(s8 *)0x060BFC30)
#define G_060A481C (*(Actor_06016470 **)0x060A481C)
#define G_060A4818 (*(u16 *)0x060A4818)
#define G_060BFBC6 (*(u16 *)0x060BFBC6)
#define G_060BFC4A ((s8 *)0x060BFC4A)
#define G_060A48F3 (*(s8 *)0x060A48F3)
#define G_060BFBC4 (*(u16 *)0x060BFBC4)

#define CALL_06039390 ((void (*)(void))(void *)FUN_06039390)
#define CALL_0600B006 ((void (*)(void *, void *))(void *)FUN_0600b006)
#define CALL_0600B432 ((void (*)(void *))(void *)FUN_0600b432)

/* ROM 0x06016470 */
// @func 0x06016470 DECOMPILED
void FUN_06016470(void)
{
    s8 idx = G_060BFC30;

    if (G_060A481C->f0c == 9)
        return;
    if (G_060A4818 & G_060BFBC6) {
        Slot_06016470 *volatile p = (Slot_06016470 *)(G_060BFC4A + (s8)(idx * 10));
        s32 next = p->cur + 1;
        if (next >= p->max)
            next = 0;
        p->cur = (s8)next;
    }
}

/* ROM 0x060164BC */
// @func 0x060164BC DECOMPILED
void FUN_060164bc(void)
{
    if (G_060A48F3 != 0)
        return;
    if (G_060A481C->f0c != 1)
        return;
    if ((G_060A4818 & G_060BFBC4) == 0)
        return;
    CALL_06039390();
}

/* ROM 0x060164E8 */
// @func 0x060164E8 MATCHING
void FUN_060164e8(Actor_06016470 *o)
{
    CALL_0600B006(o->f14, (void *)0x0605A474);
    CALL_0600B432(o->f28);
    CALL_0600B432(o->f34);
    o->f0c = 1;
    o->f0e = 0;
}

/* ROM 0x06016514 */
// @func 0x06016514 MATCHING
void FUN_06016514(Actor_06016470 *o)
{
    CALL_0600B006(o->f14, (void *)0x0605A484);
    o->f0c = 2;
    o->f0e = 0;
}

/* ROM 0x06016530 */
// @func 0x06016530 MATCHING
void FUN_06016530(Actor_06016470 *o)
{
    CALL_0600B006(o->f14, (void *)0x0605A494);
    o->f0c = 3;
    o->f0e = 0;
}

/* ROM 0x0601654C */
// @func 0x0601654C MATCHING
void FUN_0601654c(Actor_06016470 *o)
{
    CALL_0600B006(o->f14, (void *)0x0605A494);
    CALL_0600B432(o->f28);
    CALL_0600B432(o->f34);
    o->f4c = 2;
    o->f0c = 15;
    o->f0e = 0;
}

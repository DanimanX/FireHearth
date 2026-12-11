/* Translation unit tu_060165b4 (0x060165B4..0x06016724, 368 bytes)
 *
 * Player/actor state transitions sharing a literal pool at
 * 0x060166F2..0x06016724 (includes unlisted FUN_060165e2 at 0x060165E2).
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060165b4 (46B) and FUN_060165fe (28B) are byte-identical (MATCHING).
 *   - FUN_0601665c (28B) is 100% instruction/operand match (CLOSE), differing
 *     only by one literal pool displacement due to external FUN_06016854.
 *   - FUN_0601661a (66B) and FUN_06016678 (122B) match retail sizes and
 *     control flow (retail uses bra/bsr to FUN_06016854 / FUN_06017054).
 */
#include "sh2.h"

extern void FUN_0600b006(void);
extern void FUN_0602c84c(void);

typedef struct {
    u8  pad0[12];
    s8  f0c;
    s8  f0d;
    s8  f0e;
    u8  pad1[5];
    u8  f14[28];
    s32 f30;
    u8  pad2[8];
    s32 f3c;
    u8  pad3[187];
    s8  ffb;
} Actor_060165b4;

typedef struct {
    s8 f0;
    u8 pad[8];
    s8 f9;
} Slot_060165b4;

#define G_060BFC4A ((s8 *)0x060BFC4A)
#define G_0609AB03 (*(s8 *)0x0609AB03)
#define G_0605A654 ((void *(*)[4])0x0605A654)
#define G_060A4857 (*(s8 *)0x060A4857)

#define CALL_0600B006 ((void (*)(void *, void *))(void *)FUN_0600b006)
#define CALL_0602C84C ((void (*)(s32, s32, s32))(void *)FUN_0602c84c)

extern void FUN_06016854(Actor_060165b4 *o);
extern void FUN_06017054(s32 sel);

/* ROM 0x060165B4 */
// @func 0x060165B4 MATCHING
void FUN_060165b4(Actor_060165b4 *o)
{
    o->f3c = -13107;
    o->f30 = 0x00038000;
    CALL_0600B006(o->f14, (void *)0x0605A4A4);
    o->f0c = 4;
    o->f0e = 0;
    CALL_0602C84C(0, 15, 5);
}

/* ROM 0x060165E2 (unlisted in symbols.txt) */
void FUN_060165e2(Actor_060165b4 *o)
{
    CALL_0600B006(o->f14, (void *)0x0605A4B4);
    o->f0c = 5;
    o->f0e = 0;
}

/* ROM 0x060165FE */
// @func 0x060165FE MATCHING
void FUN_060165fe(Actor_060165b4 *o)
{
    CALL_0600B006(o->f14, (void *)0x0605A4C4);
    o->f0c = 6;
    o->f0e = 0;
}

/* ROM 0x0601661A */
// @func 0x0601661A DECOMPILED
void FUN_0601661a(Actor_060165b4 *o)
{
    if (((Slot_060165b4 *)(G_060BFC4A + (s8)(o->ffb * 10)))->f9 != 0)
        o->f0d = 13;
    else
        o->f0d = 1;
    o->f0e = 0;
    if (G_060BFC4A[(s8)(o->ffb * 10) + 9] != 0)
        FUN_06016854(o);
}

/* ROM 0x0601665C */
// @func 0x0601665C DECOMPILED
void FUN_0601665c(Actor_060165b4 *o)
{
    CALL_0600B006(o->f14, (void *)0x0605A594);
    o->f0c = 7;
    o->f0e = 0;
}

/* ROM 0x06016678 */
// @func 0x06016678 DECOMPILED
void FUN_06016678(Actor_060165b4 *o)
{
    volatile s8 id;

    if (G_0609AB03 == 0) {
        CALL_0602C84C(3, o->ffb + 4, 5);
        FUN_06017054(0);
    } else {
        CALL_0602C84C(3, o->ffb + 17, 5);
        FUN_06017054(1);
    }
    id = o->ffb;
    CALL_0600B006(o->f14, G_0605A654[id][((Slot_060165b4 *)(G_060BFC4A + (s8)(id * 10)))->f0]);
    o->f0c = 8;
    o->f0e = 0;
    G_060A4857 = 1;
}

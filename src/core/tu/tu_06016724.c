/* Translation unit tu_06016724 (0x06016724..0x060168A8, 388 bytes)
 *
 * Player/actor state transitions sharing a literal pool at
 * 0x06016870..0x060168A8 (includes unlisted gap helpers at
 * 0x060167AE and 0x0601680C).
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - All 7 listed functions are 100% byte-identical (MATCHING).
 */
#include "sh2.h"

extern void FUN_0600b006(void);
extern void FUN_0602c84c(void);

typedef struct {
    u8  pad0[12];
    s8  f0c;
    s8  f0d;
    s8  f0e;
    u8  pad1[3];
    s16 f12;
    u8  f14[28];
    s32 f30;
    u8  pad2[8];
    s32 f3c;
    u8  pad3[187];
    s8  ffb;
} Actor_06016724;

typedef struct {
    void *p[3];
} Row12_06016724;

typedef struct {
    s8 v;
    u8 pad[9];
} Slot10_06016724;

#define G_060BFC51 ((s8 *)0x060BFC51)
#define G_0605A684 ((s8 *)0x0605A684)
#define G_0609AB04 (*(s8 *)0x0609AB04)

#define CALL_0600B006 ((void (*)(void *, void *))(void *)FUN_0600b006)
#define CALL_0602C84C ((void (*)(s32, s32, s32))(void *)FUN_0602c84c)

/* ROM 0x06016724 */
// @func 0x06016724 MATCHING
void FUN_06016724(Actor_06016724 *o)
{
    CALL_0600B006(o->f14,
        ((Row12_06016724 *)(G_0605A684 + (s8)(o->ffb * 12)))->p[
            ((Slot10_06016724 *)(G_060BFC51 + (s8)(o->ffb * 10)))->v]);
    o->f0c = 9;
    o->f0e = 0;
}

/* ROM 0x06016770 */
// @func 0x06016770 MATCHING
void FUN_06016770(Actor_06016724 *o)
{
    CALL_0600B006(o->f14, (void *)0x0605A574);
    o->f0c = 10;
    o->f0e = 0;
}

/* ROM 0x0601678C */
// @func 0x0601678C MATCHING
void FUN_0601678c(Actor_06016724 *o)
{
    CALL_0600B006(o->f14, (void *)0x0605A5E4);
    G_0609AB04 = 0;
    o->f0c = 14;
    o->f0e = 0;
}

/* ROM 0x060167AE (unlisted in symbols.txt) */
void FUN_060167ae(Actor_06016724 *o)
{
    CALL_0600B006(o->f14, (void *)0x0605A554);
    o->f0c = 16;
    o->f0e = 0;
}

/* ROM 0x060167CA */
// @func 0x060167CA MATCHING
void FUN_060167ca(Actor_06016724 *o)
{
    o->f3c = -13107;
    o->f30 = 0x0001C000;
    CALL_0600B006(o->f14, (void *)0x0605A4A4);
    o->f0c = 16;
    o->f0e = 0;
}

/* ROM 0x060167F0 */
// @func 0x060167F0 MATCHING
void FUN_060167f0(Actor_06016724 *o)
{
    CALL_0600B006(o->f14, (void *)0x0605A5E4);
    o->f0c = 17;
    o->f0e = 0;
}

/* ROM 0x0601680C (unlisted in symbols.txt) */
void FUN_0601680c(Actor_06016724 *o)
{
    CALL_0600B006(o->f14, (void *)0x0605A5A4);
    o->f0c = 18;
    o->f0e = 0;
}

/* ROM 0x06016828 */
// @func 0x06016828 MATCHING
void FUN_06016828(Actor_06016724 *o)
{
    CALL_0600B006(o->f14, (void *)0x0605A5B4);
    o->f0c = 11;
    o->f0e = 0;
    o->f12 = 0;
    CALL_0602C84C(3, o->ffb * 2 + 21, 5);
}

/* ROM 0x06016854 */
// @func 0x06016854 MATCHING
void FUN_06016854(Actor_06016724 *o)
{
    CALL_0600B006(o->f14, (void *)0x0605A584);
    o->f0c = 13;
    o->f0e = 0;
}

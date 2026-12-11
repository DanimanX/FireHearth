/* Translation unit tu_0604ff14 (0x0604FF14..0x06050020, 268 bytes)
 *
 * Enemy AI helper predicates and state initializers sharing a literal pool at
 * 0x0604FFF4..0x06050020.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - All 5 functions land at their exact retail offsets and sizes, and all
 *     literal pool entries match retail in exact order.
 *   - FUN_0604ff14 (28B), FUN_0604ff5e (56B), FUN_0604ff96 (50B), and
 *     FUN_0604ffc8 (44B) are byte-identical (MATCHING).
 *   - FUN_0604ff30 (46B) matches in size and all instructions except the
 *     jsr delay slot (`mov.l @r15,r4` from volatile parameter vs retail `nop`;
 *     without volatile, SHC 5.0r32 folds `mov.l r4,@r15` into the delay slot).
 */
#include "sh2.h"

extern void FUN_0600cb32(void);
extern void FUN_0600b006(void);
extern void mkr_rand_next(void);
extern void FUN_0600ce9a(void);
extern void FUN_0600cfd4(void);

typedef struct {
    u8  pad0[12];
    s8  f0c;
    u8  pad1[7];
    u8  f14[4];
    s8  f18;
    u8  pad2[15];
    s32 f28;
    s32 f2c;
    u8  pad3[188];
    s16 fec;
    u8  pad4[2];
    s8  ff0;
} Actor_0604ff14;

#define CALL_0600CB32 ((s32 (*)(Actor_0604ff14 *))(void *)FUN_0600cb32)
#define CALL_0600B006 ((void (*)(void *, void *))(void *)FUN_0600b006)
#define CALL_060B21E6 ((s32 (*)(void))(void *)mkr_rand_next)
#define CALL_0600CE9A ((s8 (*)(Actor_0604ff14 *, s32))(void *)FUN_0600ce9a)
#define CALL_0600CFD4 ((void (*)(Actor_0604ff14 *, s32, s32, s32))(void *)FUN_0600cfd4)

/* ROM 0x0604FF14 */
// @func 0x0604FF14 MATCHING
s32 FUN_0604ff14(Actor_0604ff14 *o)
{
    if (CALL_0600CB32(o) < 0x900)
        return 1;
    return 0;
}

/* ROM 0x0604FF30 */
// @func 0x0604FF30 DECOMPILED
s32 FUN_0604ff30(Actor_0604ff14 *volatile o)
{
    if (CALL_0600CB32(o) < 0x4000 && o->ff0 == 0)
        return 1;
    return 0;
}

/* ROM 0x0604FF5E */
// @func 0x0604FF5E MATCHING
void FUN_0604ff5e(Actor_0604ff14 *o)
{
    o->f0c = 2;
    CALL_0600B006(o->f14, (void *)0x06082438);
    o->f28 = 0;
    o->f2c = 0;
    o->fec = (s16)(((CALL_060B21E6() & 1) + 1) * 36);
}

/* ROM 0x0604FF96 */
// @func 0x0604FF96 MATCHING
void FUN_0604ff96(Actor_0604ff14 *o)
{
    o->f0c = 5;
    CALL_0600B006(o->f14, (void *)0x06082458);
    o->f18 = CALL_0600CE9A(o, 1);
    CALL_0600CFD4(o, 0x00026666, 1, 0);
}

/* ROM 0x0604FFC8 */
// @func 0x0604FFC8 MATCHING
void FUN_0604ffc8(Actor_0604ff14 *o)
{
    o->f0c = 3;
    CALL_0600B006(o->f14, (void *)0x06082458);
    CALL_0600CFD4(o, 0x00013333, 1, 0);
    o->fec = 60;
}

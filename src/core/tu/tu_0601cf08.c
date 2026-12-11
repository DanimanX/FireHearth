/* Translation unit tu_0601cf08 (0x0601CF08..0x0601D082, 378 bytes)
 *
 * Party/status record table helpers (10-byte records at 0x060BFC4A):
 * refresh all 3 records, clamp 16-bit counter [0, 999], clear record tail
 * bytes, dispatch record fields +1/+3 to updaters, and adjust record field +1.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_0601cf08 (132B): DECOMPILED (80% of 66 insns; 3x-unrolled loop
 *                          matches retail; extern calls use jsr/jmp instead of
 *                          same-TU PC-relative bsr/bra)
 *   - FUN_0601cf8c  (42B): DECOMPILED (CLOSE 100% of 20 insns; only r2/r3
 *                          swapped on the mirror store to 0x060A48C6)
 *   - FUN_0601cfcc  (24B): DECOMPILED (CLOSE 100% of 12 insns; only r6 vs r5
 *                          for the record pointer)
 *   - FUN_0601cfe4  (24B): DECOMPILED (71% of 12 insns; extern tail-call uses
 *                          jmp @r3 instead of same-TU bra)
 *   - FUN_0601cffc  (24B): DECOMPILED (71% of 12 insns; extern tail-call uses
 *                          jmp @r3 instead of same-TU bra)
 *   - FUN_0601d026  (36B): DECOMPILED (89% of 18 insns; exact registers and
 *                          ops, two adjacent independent pairs swapped)
 */
#include "sh2.h"

extern void FUN_0601d0b8(void);
extern void FUN_0601d138(void);
extern void FUN_0601d198(void);

#define CALL_0601D0B8 ((void (*)(s32, s32))(void *)FUN_0601d0b8)
#define CALL_0601D138 ((void (*)(s32, s32))(void *)FUN_0601d138)
#define CALL_0601D198 ((void (*)(s32))(void *)FUN_0601d198)

typedef struct {
    s8 f0;
    s8 f1;
    s8 f2;
    s8 f3;
    s8 f4;
    s8 f5;
    s8 f6;
    s8 f7;
    s8 f8;
    s8 f9;
} Rec_060BFC4A;

#define G_REC_BASE  ((u8 *)0x060BFC4A)
#define REC(i)      ((Rec_060BFC4A *)(G_REC_BASE + (s8)((i) * 10)))
#define G_060BFC30  (*(s8 *)0x060BFC30)
#define G_060BFC68  (*(u16 *)0x060BFC68)
#define G_060A48C6  (*(u16 *)0x060A48C6)
#define G_060A48C8  (*(u16 *)0x060A48C8)

/* ROM 0x0601CF08 */
// @func 0x0601CF08 DECOMPILED
void FUN_0601cf08(void)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        Rec_060BFC4A *rec = REC(i);
        CALL_0601D0B8(rec->f1, i);
        CALL_0601D138(rec->f3, i);
    }

    CALL_0601D198(G_060BFC30);
}

/* ROM 0x0601CF8C */
// @func 0x0601CF8C DECOMPILED
u32 FUN_0601cf8c(s16 delta)
{
    s16 v = G_060BFC68;

    v += delta;
    if (v < 0) {
        return 0xFFFFFFFFu;
    }
    if (v >= 999) {
        G_060BFC68 = 999;
    } else {
        G_060BFC68 = (u16)v;
    }
    G_060A48C6 = G_060BFC68;
    return G_060BFC68;
}

/* Unlisted retail helper at ROM 0x0601CFB6 */
s32 FUN_0601cfb6(s8 a0, s32 a1)
{
    REC(a1)->f0 = a0;
    return a0;
}

/* ROM 0x0601CFCC */
// @func 0x0601CFCC DECOMPILED
void FUN_0601cfcc(s32 a0)
{
    REC(a0)->f9 = 0;
    REC(a0)->f8 = 0;
}

/* ROM 0x0601CFE4 */
// @func 0x0601CFE4 DECOMPILED
void FUN_0601cfe4(s32 a0)
{
    CALL_0601D0B8(((s8 *)0x060BFC4B)[(s8)(a0 * 10)], a0);
}

/* ROM 0x0601CFFC */
// @func 0x0601CFFC DECOMPILED
void FUN_0601cffc(s32 a0)
{
    CALL_0601D138(((s8 *)0x060BFC4D)[(s8)(a0 * 10)], a0);
}

/* ROM 0x0601D026 */
// @func 0x0601D026 DECOMPILED
s32 FUN_0601d026(s32 a0, s32 a1)
{
    s8 v = REC(a1)->f1;

    v += a0;
    REC(a1)->f1 = v;
    G_060A48C8 = (u16)(s16)v;
    return v;
}

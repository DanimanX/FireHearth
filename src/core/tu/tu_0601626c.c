/* Translation unit tu_0601626c (0x0601626C..0x06016470, 516 bytes)
 *
 * Input/action flag gating and state-transition helpers.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_0601626c (8B) and FUN_06016382 (8B) are CLOSE (100% mnemonics and
 *     operands, differing only in scratch register and pool displacement).
 *   - FUN_06016274, FUN_06016296, FUN_0601638a, and FUN_060163da match
 *     control flow and semantics; differences are due to retail linker bsr
 *     relaxation, mid-function pool placement in FUN_06016296, and SHC 5.0r32
 *     register/pipeline scheduling.
 */
#include "sh2.h"

extern void FUN_0601654c(void);
extern void FUN_060165b4(void);
extern void FUN_06016724(void);
extern void FUN_06017fdc(void);
extern void FUN_06027f50(void);
extern void FUN_0602c84c(void);
extern void FUN_060416be(void);

#define G_0609AB00 (*(s8 *)0x0609AB00)
#define G_0609AB01 (*(u8 *)0x0609AB01)
#define G_0609AB02 (*(u8 *)0x0609AB02)
#define G_0609AB03 (*(s8 *)0x0609AB03)
#define G_0609AB06 (*(s8 *)0x0609AB06)
#define G_0609AB07 (*(s8 *)0x0609AB07)
#define G_0609AB10 (*(s16 *)0x0609AB10)
#define G_060A4816 (*(u16 *)0x060A4816)
#define G_060A4818 (*(u16 *)0x060A4818)
#define G_060A4856 (*(s8 *)0x060A4856)
#define G_060A4928 (*(u32 *)0x060A4928)
#define G_060BFBBE (*(u16 *)0x060BFBBE)
#define G_060BFBC2 (*(u16 *)0x060BFBC2)
#define G_060BFBCC (*(s16 *)0x060BFBCC)
#define G_060BFC30 (*(volatile s8 *)0x060BFC30)
#define G_060BFC4F ((s8 *)0x060BFC4F)
#define G_060BFC51 ((s8 *)0x060BFC51)

#define CALL_0601654C ((void (*)(u8 *))(void *)FUN_0601654c)
#define CALL_060165B4 ((void (*)(u8 *))(void *)FUN_060165b4)
#define CALL_06016724 ((void (*)(u32))(void *)FUN_06016724)
#define CALL_06017FDC ((s32 (*)(s32, s32))(void *)FUN_06017fdc)
#define CALL_06027F50 ((s16 (*)(s16))(void *)FUN_06027f50)
#define CALL_0602C84C ((void (*)(s32, s32, s32))(void *)FUN_0602c84c)
#define CALL_060416BE ((s32 (*)(void))(void *)FUN_060416be)

/* ROM 0x0601626C */
// @func 0x0601626C DECOMPILED
void FUN_0601626c(void)
{
    G_0609AB02 = 0;
}

/* ROM 0x06016274 */
// @func 0x06016274 DECOMPILED
s32 FUN_06016274(u8 *obj)
{
    if (G_0609AB02 != 0) {
        CALL_060165B4(obj);
        G_0609AB02 = 0;
        return 1;
    }
    return 0;
}

/* ROM 0x06016296 */
// @func 0x06016296 DECOMPILED
void FUN_06016296(u8 *obj)
{
    s32 state = *(s8 *)(obj + 12);

    if (G_060A4928 != 0 ||
        CALL_060416BE() != 0 ||
        state == 10 ||
        state == 11 ||
        state == 12 ||
        state == 14 ||
        state == 16 ||
        state == 17 ||
        G_0609AB00 != 0 ||
        G_0609AB02 != 0 ||
        G_0609AB03 != 0 ||
        G_0609AB06 != 0 ||
        G_0609AB07 != 0) {
        G_0609AB01 = 0;
        return;
    }

    if (G_060BFBCC == 7) {
        G_0609AB01 = 0;
        return;
    }

    G_0609AB01 |= (G_060A4856 == 0 &&
                   (G_060A4818 & G_060BFBBE) != 0 &&
                   CALL_06027F50(G_060BFBCC) != 0);
}

/* ROM 0x06016382 */
// @func 0x06016382 DECOMPILED
void FUN_06016382(void)
{
    G_0609AB01 = 0;
}

/* ROM 0x0601638A */
// @func 0x0601638A DECOMPILED
u32 FUN_0601638a(u32 arg)
{
    if (G_0609AB01 == 0)
        return 0;

    G_0609AB01 = 0;

    if (CALL_06017FDC(G_060BFC30, G_060BFC51[(s8)(G_060BFC30 * 10)]) >= 0) {
        CALL_06016724(arg);
        return 1;
    }

    CALL_0602C84C(3, 2, 5);
    return 0;
}

/* ROM 0x060163DA */
// @func 0x060163DA DECOMPILED
s32 FUN_060163da(u8 *obj)
{
    s32 mode = *(s8 *)(obj + 12);

    if (mode != 1 && mode != 2)
        goto reset;

    if ((G_060BFC4F[(s8)(*(s8 *)(obj + 251) * 10)] & 2) == 0)
        goto reset;

    if ((G_060A4816 & G_060BFBC2) == 0)
        goto reset;

    if (++G_0609AB10 < 10)
        return 0;

    CALL_0601654C(obj);
    return 1;

reset:
    G_0609AB10 = 0;
    return 0;
}

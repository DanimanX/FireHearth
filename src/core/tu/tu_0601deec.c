/* Translation unit tu_0601deec (0x0601DEEC..0x0601E258)
 *
 * Small helper/descriptor routines sharing the literal pool at
 * 0x0601E1C0..0x0601E258 (plus standalone FUN_0601deec at 0x0601DEEC,
 * placed after the shared pool so SHC keeps FUN_0601e116 before the pool
 * flush, and unlisted gap helpers at 0x0601DF3C..0x0601DFB4,
 * 0x0601E056..0x0601E06C, 0x0601E072..0x0601E0C2, and 0x0601E116..0x0601E1BE).
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - 5/9 listed functions are 100% byte-identical (MATCHING):
 *     FUN_0601deec (26B), FUN_0601dfe2 (34B), FUN_0601e004 (22B),
 *     FUN_0601e01a (26B), thunk_thunk_FUN_0602c4fc (6B).
 *   - FUN_0601e034 (34B) is 100% mnem/operands (only r2/r3 vs r3/r1 on
 *     fixed-address deref); FUN_0601e0c2 (84B) is 98% (100% mnem, reg coloring).
 *   - FUN_0601dfc8 (26B) is inlined by SHC 5.0 -speed into FUN_0601dfb4.
 */
#include "sh2.h"

extern void FUN_0600b432(void);
extern void FUN_060164e8(void);
extern void FUN_0602c4fc(void);
extern void FUN_06005b24(void);
extern void FUN_0602bf8e(void);
extern void FUN_0603a4e8(void);
extern void FUN_0603a2d4(void);
extern void FUN_0603a54c(void);
extern void FUN_0601b10c(void);
extern void FUN_0601afd6(void);

typedef struct {
    u8 pad00[16];   /* 0x00 .. 0x0F */
    s8 f_10;        /* 0x10 */
    s8 f_11;        /* 0x11 */
} Obj_0601deec;

typedef struct {
    s16 f0;
    s16 f2;
} Pair16_0601df88;

typedef struct {
    s8  f0;
    s8  f1;
    s8  f2;
    s8  f3;
    s32 f4;
    s32 f8;
    s32 f12;
    s32 f16;
} Desc_060A4840;

#define G_060A4858 (*(s8 *)0x060A4858)
#define G_060A4820 (*(u8 **)0x060A4820)
#define G_060A4824 (*(u8 **)0x060A4824)
#define G_060BFBCC ((Pair16_0601df88 *)0x060BFBCC)
#define G_060A141C (*(s32 *)0x060A141C)
#define G_0609AD68 (*(s8 *)0x0609AD68)
#define G_060A1458 (*(s32 *)0x060A1458)
#define G_060A145C (*(s32 *)0x060A145C)
#define G_060A4840 ((Desc_060A4840 *)0x060A4840)
#define G_0609AD6A (*(s8 *)0x0609AD6A)
#define G_060BFBB8 (*(s8 *)0x060BFBB8)
#define G_060BFBB9 (*(s8 *)0x060BFBB9)
#define G_060A4928 (*(s16 **)0x060A4928)
#define G_060BFC4A ((s8 *)0x060BFC4A)
#define G_060BFC30 (*(s8 *)0x060BFC30)

#define CALL_0600B432 ((void (*)(void *))(void *)FUN_0600b432)
#define CALL_060164E8 ((void (*)(void *))(void *)FUN_060164e8)
#define CALL_0602C5A4 ((void (*)(void))0x0602C5A4)
#define CALL_0602C4FC ((void (*)(void))(void *)FUN_0602c4fc)
#define CALL_06005B24 ((void (*)(void))(void *)FUN_06005b24)
#define CALL_0602BF8E ((void (*)(s32))(void *)FUN_0602bf8e)
#define CALL_0603A4E8 ((void (*)(void))(void *)FUN_0603a4e8)
#define CALL_0603A2D4 ((void (*)(void))(void *)FUN_0603a2d4)
#define CALL_0603A54C ((void (*)(void))(void *)FUN_0603a54c)
#define CALL_0603A4DE ((void (*)(void))0x0603A4DE)
#define CALL_0601B10C ((void (*)(void *, s32, s32))(void *)FUN_0601b10c)
#define CALL_0601AFD6 ((void (*)(s32, s32, s32))(void *)FUN_0601afd6)

extern void FUN_0601cfcc(s32);
extern void FUN_0601d026(s32, s32);
extern void FUN_0601d082(s32, s32);
extern void FUN_0601cfe4(s32);
extern void FUN_0601cffc(s32);
extern void FUN_0601d1c6(s32);
extern void FUN_0601d198(s32);

void FUN_0601dfe2(u32 a0, u32 a1, u32 a2, u32 a3);

/* ROM 0x0601DF3C (unlisted in symbols.txt) */
void FUN_0601df3c(s8 flag)
{
    G_060A4858 = flag;
    if (flag != 0) {
        CALL_0600B432(G_060A4820 + 40);
        CALL_0600B432(G_060A4820 + 52);
        CALL_0600B432(G_060A4824 + 40);
        CALL_0600B432(G_060A4824 + 52);
        CALL_060164E8(G_060A4820);
        CALL_060164E8(G_060A4824);
    }
}

/* ROM 0x0601DF88 (unlisted in symbols.txt) */
void FUN_0601df88(s16 a, s16 b)
{
    G_060BFBCC->f0 = a;
    G_060BFBCC->f2 = b;
    G_060A141C = 4;
    G_0609AD68 = 0;
}

/* ROM 0x0601DF9E (unlisted in symbols.txt) */
void FUN_0601df9e(s16 a, s16 b)
{
    FUN_0601df88(a, b);
    G_0609AD68 = 1;
}

/* ROM 0x0601DFAE (unlisted in symbols.txt) */
s8 FUN_0601dfae(void)
{
    return G_0609AD68;
}

/* ROM 0x0601DFB4 */
// @func 0x0601DFB4 DECOMPILED
void FUN_0601dfb4(u32 a0, u32 a1, u32 a2, u32 a3)
{
    FUN_0601dfe2(a0 + 0x00A00000, a1 + 0x00780000, a2, a3);
}

/* ROM 0x0601DFC8 */
// @func 0x0601DFC8 DECOMPILED
void FUN_0601dfc8(u32 a0, u32 a1, u32 a2, u32 a3)
{
    FUN_0601dfb4(G_060A1458 + a0, G_060A145C + a1, a2, a3);
}

/* ROM 0x0601DFE2 */
// @func 0x0601DFE2 MATCHING
void FUN_0601dfe2(u32 a0, u32 a1, u32 a2, u32 a3)
{
    G_060A4840->f0 = 1;
    G_060A4840->f1 = 1;
    G_060A4840->f2 = 0;
    G_060A4840->f3 = 0;
    G_060A4840->f4 = a0 + 0x00008000;
    G_060A4840->f8 = a1 + 0x00008000;
    G_060A4840->f12 = a2;
    G_060A4840->f16 = a3;
}

/* ROM 0x0601E004 */
// @func 0x0601E004 MATCHING
void FUN_0601e004(void)
{
    FUN_0601dfe2(G_060A1458 + 0x00A00000, G_060A145C + 0x00700000, 0, 0);
}

/* ROM 0x0601E01A */
// @func 0x0601E01A MATCHING
u32 FUN_0601e01a(void)
{
    s32 both = G_060A4840->f2 & G_060A4840->f3;

    if (both != 0) {
        G_060A4840->f2 = G_060A4840->f3 = 0;
    }
    return both;
}

/* ROM 0x0601E034 */
// @func 0x0601E034 DECOMPILED
void FUN_0601e034(void)
{
    if (G_0609AD6A == 0) {
        G_060A4840->f0 = 0;
        G_060A4840->f1 = 0;
        G_060A4840->f2 = 0;
        G_060A4840->f3 = 0;
        G_060A4840->f4 = 0;
        G_060A4840->f8 = 0;
        G_060A4840->f12 = 0;
        G_060A4840->f16 = 0;
    }
}

/* ROM 0x0601E056 (unlisted in symbols.txt) */
void FUN_0601e056(void)
{
    G_0609AD6A = 1;
}

/* ROM 0x0601E05E (unlisted in symbols.txt) */
void FUN_0601e05e(void)
{
    G_0609AD6A = 0;
}

/* ROM 0x0601E066 (unlisted in symbols.txt) */
void FUN_0601e066(void)
{
    CALL_0602C5A4();
}

/* ROM 0x0601E06C */
// @func 0x0601E06C MATCHING
void thunk_thunk_FUN_0602c4fc(void)
{
    CALL_0602C4FC();
}

/* ROM 0x0601E072 (unlisted in symbols.txt) */
void FUN_0601e072(s16 a)
{
    CALL_06005B24();
    CALL_06005B24();
    CALL_0602BF8E((s8)a);
}

/* ROM 0x0601E08E (unlisted in symbols.txt) */
s32 FUN_0601e08e(void)
{
    CALL_0603A4E8();
    CALL_0603A2D4();
    CALL_0603A54C();
    CALL_06005B24();
    return 0;
}

/* ROM 0x0601E0AE (unlisted in symbols.txt) */
s32 FUN_0601e0ae(void)
{
    CALL_0603A4DE();
    CALL_06005B24();
    return 0;
}

/* ROM 0x0601E0C2 */
// @func 0x0601E0C2 DECOMPILED
void FUN_0601e0c2(void)
{
    s32 buf[8];

    if (G_060BFBB8 != 0 && G_060BFBB9 != 0 && G_060A4928 != 0) {
        CALL_0601B10C(buf, *G_060A4928, 16);
        CALL_0601AFD6(24, 24, buf[2]);
        CALL_0601AFD6(32, 24, buf[1]);
        CALL_0601AFD6(40, 24, buf[0]);
    }
}

/* ROM 0x0601E116 (unlisted in symbols.txt) */
void FUN_0601e116(s8 idx)
{
    s32 i;

    G_060BFC4A[(s8)(idx * 10)]++;
    for (i = 0; i < 3; i++) {
        FUN_0601cfcc(i);
        FUN_0601d026(1, i);
        FUN_0601d082(1, i);
        FUN_0601cfe4(i);
        FUN_0601cffc(i);
        FUN_0601d1c6(i);
    }
    FUN_0601d198(G_060BFC30);
}

/* ROM 0x0601DEEC (standalone; zero literal pool references) */
// @func 0x0601DEEC MATCHING
s32 FUN_0601deec(Obj_0601deec *o)
{
    return (o->f_10 == 0 && o->f_11 == 0) ? 1 : 0;
}

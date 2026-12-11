/* Translation unit tu_06030744 (0x06030744..0x06030ABC, 888 bytes)
 *
 * HUD / status bar drawing wrappers, HP/MP animated gauge updates,
 * portrait/blink animation state machine, and sprite tile upload helpers.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_06030744 (102B): DECOMPILED (85%; SHC 5.0 -speed inlines FUN_06030a72)
 *   - FUN_060307aa (220B): DECOMPILED (82%; extern jsr vs retail same-TU bsr to
 *                                      FUN_06030c1e / FUN_06030cec)
 *   - FUN_060308a6 (108B): DECOMPILED (83%; extern jsr vs retail same-TU bsr to
 *                                      FUN_06030abc / FUN_06030b98)
 *   - FUN_06030912  (52B): DECOMPILED (65%; extern jsr @r14 vs retail bsr/bra to
 *                                      FUN_06030d8a)
 *   - FUN_06030946 (170B): DECOMPILED (85%; inline pool grows for extern targets)
 *   - FUN_06030a0c  (62B): MATCHING   (62 bytes byte-identical under SHC 5.0r32)
 *   - FUN_06030a4a  (40B): DECOMPILED (50%; extern jmp vs retail bra FUN_06030d8a)
 *   - FUN_06030a72   (8B): DECOMPILED (50%; extern jmp vs retail bra FUN_06030d8a)
 *   - FUN_06030a7a  (30B): DECOMPILED (60%; extern jmp vs retail bra FUN_06030d8a)
 */
#include "sh2.h"

extern void FUN_06007ac8(void);
extern void FUN_060afdce(void);
extern void mkr_rand_next(void);

typedef struct {
    s16 x;
    s16 y;
} XyInt;

typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
} Status_06030744;

#define CALL_06007AC8 ((void (*)(s16, s16, const void *))(void *)FUN_06007ac8)
#define CALL_060AFDCE ((void (*)(s16, XyInt *))(void *)FUN_060afdce)
#define CALL_060B21E6 ((s32 (*)(void))(void *)mkr_rand_next)

extern void FUN_06030abc(void);
extern void FUN_06030b98(s16 val);
extern void FUN_06030c1e(s16 cur, s16 max);
extern void FUN_06030cec(s16 cur, s16 max);
extern void FUN_06030d8a(s32 x, s32 y, s32 id);

#define G_0606C902 (*(s16 *)0x0606C902)
#define G_0606C904 (*(s16 *)0x0606C904)
#define G_0606C906 ((const u16 (*)[8])0x0606C906)
#define G_0606C946 ((const s16 *)0x0606C946)
#define G_0606C94C ((const XyInt *)0x0606C94C)
#define G_0606C970 ((const s16 (*)[4])0x0606C970)

#define G_060A48C4 ((Status_06030744 *)0x060A48C4)
#define G_060A48C6 (*(s16 *)0x060A48C6)
#define G_060A48D2 ((Status_06030744 *)0x060A48D2)
#define G_060A4938 (*(s16 *)0x060A4938)
#define G_060A493A (*(s16 *)0x060A493A)
#define G_060A493C ((const u16 (*)[16])0x060A493C)

#define G_060BFC30 (*(s8 *)0x060BFC30)
#define G_060BFC4A ((s8 *)0x060BFC4A)

void FUN_06030912(void);
void FUN_06030946(void);
void FUN_06030a0c(s32 index);
void FUN_06030a4a(s32 idx, s32 sub);
void FUN_06030a72(void);
void FUN_06030a7a(s32 x, s32 y, s16 row, s16 col);

/* ROM 0x06030744 */
// @func 0x06030744 DECOMPILED
void FUN_06030744(s16 x, s16 y)
{
    XyInt pt;
    s8 idx;
    s8 *rec;

    pt.x = x;
    pt.y = y;
    CALL_060AFDCE(0x03BF, &pt);

    FUN_06030912();
    FUN_06030a72();
    FUN_06030946();

    idx = G_060BFC30;
    rec = G_060BFC4A + (s8)(idx * 10);
    if (rec[6] > 0) {
        FUN_06030a7a(27, 26, idx, rec[7]);
    }

    pt.x = 0;
    pt.y = 0;
    CALL_060AFDCE(0x03BF, &pt);
}

/* ROM 0x060307AA */
// @func 0x060307AA DECOMPILED
void FUN_060307aa(s16 x, s16 y)
{
    XyInt pt;
    s16 v;

    pt.x = x;
    pt.y = y;
    CALL_060AFDCE(0x03BF, &pt);

    v = G_060A48C4->f4;
    if (v > G_060A48D2->f4) {
        G_060A48C4->f6 = v;
        G_060A48D2->f4 = G_060A48C4->f4;
        G_060A4938 = 0;
    }

    v = G_060A48C4->f6;
    if (v > G_060A48D2->f6) {
        if ((G_060A4938++ & 7) == 0) {
            G_060A48D2->f6++;
        }
        FUN_06030c1e(G_060A48D2->f6, G_060A48C4->f4);
    } else {
        FUN_06030c1e(v, G_060A48C4->f4);
        G_060A48D2->f6 = G_060A48C4->f6;
    }

    v = G_060A48C4->f8;
    if (v > G_060A48D2->f8) {
        G_060A48C4->fA = v;
        G_060A48D2->f8 = G_060A48C4->f8;
        G_060A493A = 0;
    }

    v = G_060A48C4->fA;
    if (v > G_060A48D2->fA) {
        if ((G_060A493A++ & 7) == 0) {
            G_060A48D2->fA++;
        }
        FUN_06030cec(G_060A48D2->fA, G_060A48C4->f8);
    } else {
        FUN_06030cec(v, G_060A48C4->f8);
        G_060A48D2->fA = G_060A48C4->fA;
    }

    pt.x = 0;
    pt.y = 0;
    CALL_060AFDCE(0x03BF, &pt);
}

/* ROM 0x060308A6 */
// @func 0x060308A6 DECOMPILED
void FUN_060308a6(s16 x, s16 y)
{
    XyInt pt;
    s16 lim;
    s32 cur;

    pt.x = x;
    pt.y = y;
    CALL_060AFDCE(0x03BF, &pt);

    FUN_06030abc();

    cur = G_060A48D2->f2;
    lim = G_060A48C6;
    if (lim > cur) {
        FUN_06030b98(G_060A48D2->f2++);
    } else if (lim < cur) {
        FUN_06030b98(G_060A48D2->f2--);
    } else {
        FUN_06030b98(lim);
        G_060A48D2->f2 = G_060A48C6;
    }

    pt.x = 0;
    pt.y = 0;
    CALL_060AFDCE(0x03BF, &pt);
}

/* ROM 0x06030912 */
// @func 0x06030912 DECOMPILED
void FUN_06030912(void)
{
    FUN_06030d8a(0, 28, 28);
    FUN_06030d8a(8, 52, 29);
    FUN_06030d8a(24, 60, 30);
    FUN_06030d8a(48, 12, 31);
    FUN_06030d8a(48, 36, 32);
    FUN_06030d8a(72, 12, 33);
}

/* ROM 0x06030946 */
// @func 0x06030946 DECOMPILED
void FUN_06030946(void)
{
    if (G_060A48C4->f0 != G_060A48D2->f0) {
        FUN_06030a0c(G_060A48C4->f0);
        G_060A48D2->f0 = G_060A48C4->f0;
    }

    FUN_06030a4a(G_060A48C4->f0, 0);

    switch (G_0606C902) {
    case 0:
        if (--G_0606C904 < 0) {
            G_0606C904 = 9;
            G_0606C902 = 1;
        }
        break;
    case 1:
        if (--G_0606C904 < 0) {
            G_0606C904 = 3;
            G_0606C902 = 2;
        }
        FUN_06030a4a(G_060A48C4->f0, 1);
        break;
    case 2:
        if (--G_0606C904 < 0) {
            G_0606C904 = (s16)((CALL_060B21E6() & 127) + 0x012B);
            G_0606C902 = 0;
        }
        FUN_06030a4a((u16)G_060A48C4->f0, 2);
        break;
    }
}

/* ROM 0x06030A0C */
// @func 0x06030A0C MATCHING
void FUN_06030a0c(s32 index)
{
    CALL_06007AC8(0x03E0, 16, G_060A493C[index]);
    CALL_06007AC8(0x03D0, 8, G_0606C906[0]);
    CALL_06007AC8(0x03D8, 8, G_0606C906[index + 1]);
}

/* ROM 0x06030A4A */
// @func 0x06030A4A DECOMPILED
void FUN_06030a4a(s32 idx, s32 sub)
{
    s32 i = G_0606C946[idx] + sub;
    const XyInt *rec = &G_0606C94C[i];

    FUN_06030d8a(rec->x, rec->y, i);
}

/* ROM 0x06030A72 */
// @func 0x06030A72 DECOMPILED
void FUN_06030a72(void)
{
    FUN_06030d8a(16, 12, 27);
}

/* ROM 0x06030A7A */
// @func 0x06030A7A DECOMPILED
void FUN_06030a7a(s32 x, s32 y, s16 row, s16 col)
{
    FUN_06030d8a(x, y, G_0606C970[(u16)row][(u16)col]);
}

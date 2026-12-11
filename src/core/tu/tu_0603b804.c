/* Translation unit tu_0603b804 (0x0603B804..0x0603B918, 276 bytes)
 *
 * Menu/selection lookup tables and dispatch helpers.
 */
#include "sh2.h"

extern void FUN_0603bdbc(void);
extern void FUN_0603c60c(void);
extern void FUN_0603d6d8(void);

typedef union {
    s16 m[18][6];
    u32 align;
} Table216;

typedef union {
    s16 m[2][2];
    u32 align;
} Table8;

typedef union {
    s16 m[2][6];
    u32 align;
} Table24;

#define G_060A4CFC (*(s16 *)0x060A4CFC)
#define G_060A4CFE (*(s16 *)0x060A4CFE)

#define CALL_0603BDBC ((void (*)(s16, s16, s16))(void *)FUN_0603bdbc)
#define CALL_0603C60C ((void (*)(s16, s16))(void *)FUN_0603c60c)
#define CALL_0603D6D8 ((void (*)(s16, s16, s16))(void *)FUN_0603d6d8)

/* ROM 0x0603B804 */
// @func 0x0603B804 DECOMPILED
void FUN_0603b804(u16 idx)
{
    Table216 tbl;
    volatile s16 old;

    tbl = *(const Table216 *)0x060A92EC;
    old = G_060A4CFC;
    if (idx != 0) {
        G_060A4CFC = tbl.m[old][idx - 1];
    }
    CALL_0603C60C(old, G_060A4CFC);
}

/* ROM 0x0603B850 */
// @func 0x0603B850 DECOMPILED
void FUN_0603b850(u16 idx)
{
    Table8 tbl;
    volatile s16 *volatile p1;
    volatile u16 v_idx = idx;
    volatile s16 *volatile p0;

    tbl = *(const Table8 *)0x060A93C4;
    p0 = &tbl.m[v_idx][0];
    p1 = &tbl.m[v_idx][1];
    CALL_0603BDBC(*p0, *p1, 26);
    CALL_0603D6D8(*p0, *p1, 152);
}

/* ROM 0x0603B89A */
// @func 0x0603B89A DECOMPILED
void FUN_0603b89a(u16 idx)
{
    Table24 tbl;
    volatile s16 old;

    tbl = *(const Table24 *)0x060A93CC;
    old = G_060A4CFE;
    if (idx != 0) {
        G_060A4CFE = tbl.m[old][idx - 1];
    }
    CALL_0603C60C(old, G_060A4CFE);
}

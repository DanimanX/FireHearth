/* Translation unit tu_060af91c (0x060AF91C..0x060AFB14, 504 bytes)
 *
 * 10-byte table record release/reset/lookup, linked-list summary, and two
 * unnamed bounds-checked index helpers at 0x060AF9C2 and 0x060AF9FA.
 */
#include "sh2.h"

typedef struct {
    u16 flag;
    u16 f02;
    u16 f04;
    u16 f06;
    s16 f08;
} Rec_060af91c;

typedef struct Node_060af91c {
    struct Node_060af91c *next;
    u16 key;
    u16 pad;
} Node_060af91c;

typedef struct {
    u16 f00;
    u16 pad02;
    u16 f04;
    u16 pad06;
    u16 f08;
    u16 pad0a;
    u32 pad0c;
    u32 pad10;
    Node_060af91c *f14;
    u16 f18;
    u16 pad1a;
} State_060af91c;

#define G_060C3BE0 (*(Rec_060af91c **)0x060C3BE0)
#define G_060C3BE4 (*(s32 *)0x060C3BE4)
#define G_060C3BE6 (*(u16 *)0x060C3BE6)
#define G_060C3BEA (*(u16 *)0x060C3BEA)
#define G_060C3BEE (*(u16 *)0x060C3BEE)
#define G_060C3C14 (*(u32 *)0x060C3C14)
#define G_060C3C1C ((State_060af91c *)0x060C3C1C)
#define G_060C3C20 (*(u16 *)0x060C3C20)
#define G_060C3C24 (*(u16 *)0x060C3C24)
#define G_060C3C2C (*(u16 *)0x060C3C2C)
#define G_060C3C44 ((u8 *)0x060C3C44)
#define G_060C3C58 (*(Node_060af91c **)0x060C3C58)

extern void FUN_06042e00(u32 a, u32 b, u32 c);
extern void FUN_06042e04(void);
extern void FUN_060b0ca6(s16 a, s16 b);

/* ROM 0x060AF91C */
// @func 0x060AF91C DECOMPILED
void FUN_060af91c(u16 idx)
{
    if ((s32)idx >= G_060C3BE4) {
        FUN_06042e00(0x060C58B4, 0x060C57C4, 0x060C577C);
        FUN_06042e04();
    }

    if (G_060C3BE0[idx].flag != 0) {
        FUN_060b0ca6((s16)G_060C3BE0[idx].flag, G_060C3BE0[idx].f08);
        G_060C3BE0[idx].flag = 0;
    }
}

/* ROM 0x060AF984 */
// @func 0x060AF984 DECOMPILED
void FUN_060af984(void)
{
    s32 *cnt = (s32 *)0x060C3BE4;
    u8 **tbl = (u8 **)0x060C3BE0;
    s32 i = 0;
    s32 off = 0;

    goto cond;
loop:
    *(u16 *)(*tbl + off) = 0;
    i++;
    off += 10;
cond:
    if (i < *cnt) {
        goto loop;
    }

    if (G_060C3C1C->f18 != 0) {
        G_060C3C58 = G_060C3C1C->f14;
        G_060C3C58->next = 0;
        G_060C3C58->key = G_060C3C1C->f18;
    } else {
        G_060C3C58 = 0;
    }
}

/* ROM 0x060AF9C2 (unnamed function in symbols.txt) */
u16 FUN_060af9c2(u16 idx)
{
    if (idx >= G_060C3C20) {
        FUN_06042e00(0x060C58B4, 0x060C57D0, 0x060C5730);
        FUN_06042e04();
    }
    return *(u16 *)(G_060C3C44 + (G_060C3C14 << 4)) + idx;
}

/* ROM 0x060AF9FA (unnamed function in symbols.txt) */
u16 FUN_060af9fa(u16 idx)
{
    if (idx >= G_060C3C24) {
        FUN_06042e00(0x060C58B4, 0x060C57E4, 0x060C5758);
        FUN_06042e04();
    }
    return (idx << 2) + G_060C3C2C;
}

/* ROM 0x060AFA2C */
// @func 0x060AFA2C DECOMPILED
s16 FUN_060afa2c(u16 idx)
{
    if ((s32)idx >= G_060C3BE4) {
        FUN_06042e00(0x060C58B4, 0x060C57FC, 0x060C577C);
        FUN_06042e04();
    }
    return (s16)G_060C3BE0[idx].flag;
}

/* ROM 0x060AFA6A */
// @func 0x060AFA6A DECOMPILED
void FUN_060afa6a(u16 *out)
{
    Node_060af91c *node;
    u16 sum;
    u16 best;

    best = 0;
    node = G_060C3C58;
    sum = 0;
    goto cond;
loop:
    {
        u16 c = node->key;
        if (best < c) {
            best = c;
        }
        sum += c;
    }
    node = node->next;
cond:
    if (node != 0) {
        goto loop;
    }

    out[6] = sum;
    out[7] = best;
    out[0] = G_060C3C1C->f00;
    out[1] = G_060C3C1C->f04;
    out[2] = G_060C3C1C->f08;
    out[3] = G_060C3BE6;
    out[4] = G_060C3BEA;
    out[5] = G_060C3BEE;
}

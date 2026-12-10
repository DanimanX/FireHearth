/* Translation unit tu_06039c08 (0x06039C08..0x06039F52, 842 bytes) */
#include "sh2.h"

extern void FUN_060af756(s32 id, s32 a1, s32 attr, s32 w, s32 h, void *data);
extern void FUN_060af91c(s32 id);

typedef struct {
    u8 pad00[0x02];
    u16 pal_cnt;
    s16 w;
    s16 h;
    u8 pad08[0x08];
    u16 data[1];
} TexHdr_06039c08;

/* @func 0x06039C08 DECOMPILED */
void FUN_06039c08(void)
{
    u16 base_id;
    u16 i;
    u8 *base;
    TexHdr_06039c08 *tex;
    u32 off;

    base_id = *(u16 *)0x060A1432;
    for (i = 0; i < 48; i++) {
        base = *(u8 **)0x060A4CDC;
        off = *(u32 *)(base + 56 + ((u32)i << 2));
        tex = (TexHdr_06039c08 *)(base + ((off >> 2) << 2));
        FUN_060af756(
            (s16)(base_id + i),
            0,
            ((((*(s8 *)(0x06074810 + 14 + i)) & 63) << 4) & 0x03F0) | 0x5000,
            tex->w,
            tex->h,
            tex->data + tex->pal_cnt
        );
        (*(u16 *)0x060A1432)++;
    }

    base = *(u8 **)0x060A4CDC;
    off = *(u32 *)(base + 0x0198);
    tex = (TexHdr_06039c08 *)(base + ((off >> 2) << 2));
    FUN_060af756(
        (s16)(base_id + i),
        0,
        ((((*(s8 *)(0x06074810 + 102)) & 63) << 4) & 0x03F0) | 0x5000,
        tex->w,
        tex->h,
        tex->data + tex->pal_cnt
    );
    i++;
    (*(u16 *)0x060A1432)++;

    base = *(u8 **)0x060A4CDC;
    off = *(u32 *)(base + 0x019C);
    tex = (TexHdr_06039c08 *)(base + ((off >> 2) << 2));
    FUN_060af756(
        (s16)(base_id + i),
        0,
        ((((*(s8 *)(0x06074810 + 103)) & 63) << 4) & 0x03F0) | 0x5000,
        tex->w,
        tex->h,
        tex->data + tex->pal_cnt
    );
    i++;
    (*(u16 *)0x060A1432)++;

    *(u16 *)0x060A4CCE += i;
}

/* @func 0x06039E04 DECOMPILED */
void FUN_06039e04(void)
{
    u16 base_id;
    u16 i;
    u8 *base;
    TexHdr_06039c08 *tex;
    u32 off;
    s8 *tbl;

    base_id = *(u16 *)0x060A1432;
    tbl = (s8 *)0x06074810;
    i = 0;
    goto cond;
    do {
        base = *(u8 **)0x060A4CDC;
        off = *(u32 *)(base + 0x00F8 + ((u32)i << 2));
        tex = (TexHdr_06039c08 *)(base + ((off >> 2) << 2));
        FUN_060af756(
            (s16)(base_id + i),
            0,
            (((tbl[62 + i] & 63) << 4) & 0x03F0) | 0x5000,
            tex->w,
            tex->h,
            tex->data + tex->pal_cnt
        );
        (*(u16 *)0x060A1432)++;
        i++;
    cond:;
    } while (tbl[62 + i] != -1);

    *(u16 *)0x060A4CCE += i;
}

/* @func 0x06039EA4 DECOMPILED */
void FUN_06039ea4(void)
{
    s32 id;
    u16 i;

    id = *(s16 *)0x060A4CC8;
    i = 0;
    goto cond;
    do {
        FUN_060af91c(id);
        id++;
        i++;
    cond:;
    } while ((s32)i < (s32)*(u16 *)0x060A4CCC + (s32)*(u16 *)0x060A4CCE);
    *(u16 *)0x060A1432 = *(u16 *)0x060A4CC8;
}

/* @func 0x06039EEC DECOMPILED */
void FUN_06039eec(void)
{
    s32 id;
    u16 i;

    id = *(s16 *)0x060A4CCA;
    i = 0;
    for (;;) {
        if ((s32)i >= (s32)*(u16 *)0x060A4CCE) {
            break;
        }
        FUN_060af91c(id);
        id++;
        i++;
    }
    *(u16 *)0x060A1432 = *(u16 *)0x060A4CCA;
}

/* Translation unit tu_0603bb84 (0x0603BB84..0x0603BDBC, 568 bytes) */
#include "sh2.h"

#define G_060A4CF4 (*(u16 *)0x060A4CF4)
#define G_060A4CF6 (*(u16 *)0x060A4CF6)
#define G_060A4CF9 (*(s8  *)0x060A4CF9)
#define G_060A4D04 (*(u16 *)0x060A4D04)
#define G_060A4D0B (*(u8  *)0x060A4D0B)
#define G_060A4D0C (*(u8  *)0x060A4D0C)
#define G_060A4D20 (*(s32 *)0x060A4D20)
#define G_060A4D3A (*(s16 *)0x060A4D3A)
#define G_060A4D3C (*(s16 *)0x060A4D3C)
#define G_060A9444 ((u32 *)0x060A9444)
#define G_060A944C ((u32 *)0x060A944C)
#define G_060BFC51 ((s8  *)0x060BFC51)

extern void FUN_0602c84c(s32 a, s32 b, s32 c);
extern void FUN_0603afb4(u32 arg1);
extern void FUN_0603bdbc(s32 x, s32 y, s32 arg3);
extern void FUN_0603d6d8(s32 x, s32 y, s32 arg3);
extern void FUN_0603d73c(s32 x, s32 y, u32 arg3);

typedef struct {
    u16 x;
    u16 y;
} CoordU16;

typedef struct {
    s16 x;
    s16 y;
} CoordS16;

typedef struct {
    CoordU16 items[2];
} Table2;

typedef struct {
    CoordS16 items[3];
} Table3;

/* @func 0x0603BB84 DECOMPILED */
void FUN_0603bb84(u16 item_index)
{
    union {
        u32 w[2];
        CoordU16 items[2];
    } local_buf;
    u32 *src;

    src = G_060A9444;
    local_buf.w[0] = src[0];
    local_buf.w[1] = src[1];

    FUN_0603bdbc(local_buf.items[item_index].x, local_buf.items[item_index].y, 26);

    if (G_060A4D04 == 0) {
        FUN_0603afb4(G_060A4D0C + 1);
        FUN_0603d73c(local_buf.items[item_index].x + 112, local_buf.items[item_index].y, G_060A4D0C);
    } else {
        FUN_0603d6d8(local_buf.items[item_index].x, local_buf.items[item_index].y, 120);
    }
}

/* Unlisted retail gap helper 0x0603BC0A */
void FUN_0603bc0a(u16 action)
{
    u16 orig_d04;
    u16 orig_d0c;
    u16 orig_d0b;
    u8 cur_d0c;
    u8 cur_d0b;

    orig_d04 = G_060A4D04;
    cur_d0c = G_060A4D0C;
    orig_d0c = cur_d0c;
    cur_d0b = G_060A4D0B;
    orig_d0b = cur_d0b;

    switch (orig_d04) {
    case 0:
        switch (action) {
        case 1:
            if (cur_d0c >= 1) {
                G_060A4D0C--;
            }
            break;
        case 2:
            if (cur_d0c <= 1) {
                G_060A4D0C++;
            }
            break;
        case 4:
            G_060A4D04 = 1;
            break;
        }
        break;
    case 1:
        switch (action) {
        case 1:
            if (cur_d0b != 0) {
                G_060A4D0B--;
            }
            break;
        case 2:
            if (cur_d0b != 1) {
                G_060A4D0B++;
            }
            break;
        case 3:
            G_060A4D04 = 0;
            break;
        }
        break;
    }

    if (orig_d04 != G_060A4D04 || orig_d0c != G_060A4D0C || orig_d0b != G_060A4D0B) {
        FUN_0602c84c(0, 15, 0);
    }
}

/* @func 0x0603BCEC DECOMPILED */
void FUN_0603bcec(void)
{
    union {
        u32 w[3];
        CoordS16 items[3];
    } local_tbl;
    u32 *src;
    s8 idx;
    s8 sub_idx;

    src = G_060A944C;
    local_tbl.w[0] = src[0];
    local_tbl.w[1] = src[1];
    local_tbl.w[2] = src[2];

    idx = (s8)(G_060A4CF9 * 10);
    sub_idx = G_060BFC51[idx];

    FUN_0603bdbc(local_tbl.items[sub_idx].x + G_060A4D3A,
                 local_tbl.items[sub_idx].y + G_060A4D3C,
                 61);
}

/* @func 0x0603BD3C DECOMPILED */
void FUN_0603bd3c(u16 mode)
{
    switch (mode) {
    case 4:
        if (G_060A4D20 > 0) {
            G_060A4CF4 = 14;
            G_060A4CF6 = 1;
        } else {
            G_060A4CF4 = 17;
            G_060A4CF6 = 2;
        }
        break;
    case 6:
        G_060A4CF4 = 20;
        G_060A4CF6 = 3;
        break;
    case 8:
        G_060A4CF4 = 23;
        G_060A4CF6 = 4;
        break;
    }
}

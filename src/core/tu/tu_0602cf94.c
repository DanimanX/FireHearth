/* Translation unit tu_0602cf94 (0x0602CF94..0x0602D184, 496 bytes) */
#include "sh2.h"

extern void FUN_060b3450(void);
extern void gfs_close(void);
extern void FUN_06006a50(void);
extern void FUN_0602ca08(void);
extern void FUN_06006648(void);
extern void thunk_thunk_FUN_06006706(void);
extern void FUN_060b34be(void);
extern void FUN_060b4d90(void);

#define CALL_060B3450 ((u8 (*)(u32))(void *)FUN_060b3450)
#define CALL_060B4954 ((void (*)(u32))(void *)gfs_close)
#define CALL_06006A50 ((void (*)(void))(void *)FUN_06006a50)
#define CALL_0602CA08 ((u32 (*)(u32))(void *)FUN_0602ca08)
#define CALL_06006648 ((u32 (*)(u32))(void *)FUN_06006648)
#define CALL_06006650 ((void (*)(u32))(void *)thunk_thunk_FUN_06006706)
#define CALL_060B34BE ((u8 (*)(u8 *))(void *)FUN_060b34be)
#define CALL_060B4D90 ((void (*)(u32, u32, u32, u32))(void *)FUN_060b4d90)

#define G_06000344 (*(u32 *)0x06000344)
#define G_0606B974 (*(u32 *)0x0606B974)
#define G_0606B978 (*(u32 *)0x0606B978)
#define G_0609E1B8 (*(u8 *)0x0609E1B8)
#define G_060A4918 (*(u32 *)0x060A4918)
#define G_060A491C (*(u32 *)0x060A491C)
#define G_060A4920 (*(u32 *)0x060A4920)

/* ROM 0x0602CF94 */
// @func 0x0602CF94 DECOMPILED
void FUN_0602cf94(void)
{
    s32 i;
    u32 h;

    ((void (*)(s32, s32))G_06000344)(-1, 64);
    *(u8 *)G_0606B974 = 1;
    *(u8 *)G_0606B978 = 3;
    i = 0;
    while (i++ < 100 && CALL_060B3450(6) != 0) {
    }
    h = G_060A4920;
    if (h != 0) {
        CALL_060B4954(h);
        G_060A4920 = 0;
    }
}

/* ROM 0x0602CFE6 */
// @func 0x0602CFE6 DECOMPILED
void FUN_0602cfe6(void)
{
    u32 base;
    u32 count;
    u32 p;
    u32 table_bytes;
    u32 *table;
    u32 *sizes;

    if (G_060A4918 != 0) {
        return;
    }

    CALL_06006A50();
    base = CALL_0602CA08(0x060A7E3C);
    G_060A4918 = base;

    count = *(u32 *)base;
    table_bytes = count * 4;
    table = (u32 *)CALL_06006648(table_bytes);
    G_060A491C = (u32)table;
    if (table == 0) {
        for (;;) {
        }
    }

    sizes = (u32 *)(G_060A4918 + 4);
    p = (u32)sizes + table_bytes;
    table = (u32 *)G_060A491C;
    for (; count != 0; count--) {
        *table++ = p;
        p += *sizes++;
    }
}

/* ROM 0x0602D046 */
// @func 0x0602D046 DECOMPILED
void FUN_0602d046(void)
{
    u32 p = G_060A4918;

    if (p != 0) {
        CALL_06006650(p);
        CALL_06006650(G_060A491C);
        G_060A4918 = G_060A491C = 0;
    }
}

/* ROM 0x0602D06E */
// @func 0x0602D06E DECOMPILED
void FUN_0602d06e(u16 arg0, u8 arg1, u8 arg2)
{
    struct {
        u8 b0;
        u8 b1;
        u8 b2;
        u8 b3;
        u16 w4;
        u8 b6;
        u8 b7;
        u8 b8;
        u8 b9;
        u8 b10;
        u8 b11;
    } cmd;
    u32 idx;
    u32 entry;
    s32 rem;
    s32 tries;

    idx = (u32)arg0;
    if (*(u32 *)G_060A4918 <= idx) {
        return;
    }

    entry = 0x2609D164UL;
    for (rem = 7; rem != 0; rem--, entry += 12UL) {
        if (*(u32 *)(entry + 4) == 0UL) {
            *(u32 *)entry = *(u32 *)(G_060A491C + (idx << 2));
            *(u8 *)(entry + 8) = arg1;
            *(u8 *)(entry + 9) = arg1;
            *(u32 *)(entry + 4) = *(u32 *)(G_060A4918 + (idx << 2) + 4);
            *(u8 *)(entry + 10) = 0;

            cmd.b0 = 6;
            cmd.b1 = 7;
            cmd.b2 = arg2;
            cmd.w4 = 0x7800U;
            cmd.b6 = 2;
            cmd.b7 = 0;
            cmd.b8 = 2;
            cmd.b9 = 0;

            tries = 0;
            while (tries++ < 100 && CALL_060B34BE((u8 *)&cmd) != 0) {
            }
            return;
        }
    }
}

/* ROM 0x0602D148 */
// @func 0x0602D148 DECOMPILED
void FUN_0602d148(void)
{
    u32 src;

    if (G_0609E1B8 != 0) {
        src = 0x2609D1B8UL;
    } else {
        src = 0x2609D9B8UL;
    }
    CALL_060B4D90(G_060A4920, 1, src, 0x0800);
}

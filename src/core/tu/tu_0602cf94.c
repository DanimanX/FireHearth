/* Translation unit tu_0602cf94 (0x0602CF94..0x0602D184, 496 bytes) */
#include "sh2.h"

extern u8 FUN_060b3450(u32 cmd);
extern void FUN_060b4954(u32 p);
extern void FUN_06006a50(void);
extern u32 FUN_0602ca08(u32 p);
extern u32 FUN_06006648(u32 size);
extern void thunk_thunk_FUN_06006706(u32 p);
extern u8 FUN_060b34be(u8 *cmd);
extern void FUN_060b4d90(u32, u32, u32, u32);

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
    for (i = 0; i < 100; i++) {
        if (FUN_060b3450(6) == 0) {
            break;
        }
    }
    h = G_060A4920;
    if (h != 0) {
        FUN_060b4954(h);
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
    u32 *table;
    u32 *sizes;

    if (G_060A4918 != 0) {
        return;
    }

    FUN_06006a50();
    base = FUN_0602ca08(0x060A7E3C);
    G_060A4918 = base;

    count = *(u32 *)base;
    table = (u32 *)FUN_06006648(count * 4);
    G_060A491C = (u32)table;
    if (table == 0) {
        for (;;) {
        }
    }

    p = G_060A4918 + 4 + count * 4;
    sizes = (u32 *)(G_060A4918 + 4);
    table = (u32 *)G_060A491C;
    while (count != 0) {
        count--;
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
        thunk_thunk_FUN_06006706(p);
        thunk_thunk_FUN_06006706(G_060A491C);
        G_060A4918 = 0;
        G_060A491C = 0;
    }
}

/* ROM 0x0602D06E */
// @func 0x0602D06E DECOMPILED
void FUN_0602d06e(u16 arg0, u8 arg1, u8 arg2)
{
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
            u8 cmd[12];

            *(u32 *)entry = *(u32 *)(G_060A491C + (idx << 2));
            *(u8 *)(entry + 8) = arg1;
            *(u8 *)(entry + 9) = arg1;
            *(u32 *)(entry + 4) = *(u32 *)(G_060A4918 + (idx << 2) + 4);
            *(u8 *)(entry + 10) = 0;

            cmd[0] = 6;
            cmd[1] = 7;
            cmd[2] = arg2;
            *(u16 *)(cmd + 4) = 0x7800U;
            cmd[6] = 2;
            cmd[7] = 0;
            cmd[8] = 2;
            cmd[9] = 0;

            for (tries = 0; tries < 100; tries++) {
                if (FUN_060b34be(cmd) == 0) {
                    break;
                }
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
    FUN_060b4d90(G_060A4920, 1, src, 0x0800);
}

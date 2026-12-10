/* ROM 0x0603FC0E */
// @func 0x0603FC0E DECOMPILED
#include "sh2.h"

#define G_060A694C (*(u16 *)0x060A694C)
#define G_060A630C (*(u8  *)0x060A630C)
#define G_060A1432 (*(u16 *)0x060A1432)
#define G_060A6950 (*(u16 *)0x060A6950)
#define G_060A6952 (*(u16 *)0x060A6952)
#define G_060A6954 (*(u16 *)0x060A6954)
#define G_060A694E (*(u8  *)0x060A694E)
#define G_060A6960 (*(u8  *)0x060A6960)

extern void FUN_060af756(void);

void FUN_0603fc0e(void)
{
    u16 counter;
    u8 *src;
    u8 *dst;
    s32 i;
    u16 loop_count;
    u16 step;
    u16 limit;
    u8 *data_ptr;
    u8 *table_ptr;
    u16 *out_ptr;
    u16 val;
    u8 *tbl;
    u16 *p;
    u16 *q;
    s32 n;

    counter = 0;
    dst = (u8 *)0x060A694C;
    G_060A694C = 0;

    src = (u8 *)0x060A630C;
    i = 8;

    do {
        i--;
        G_060A694C = (u16)(G_060A694C + 1);
    } while (i >= 0);

    counter = 16;
    out_ptr = (u16 *)0x060A1432;
    loop_count = 24;
    p = (u16 *)0x060A6950;
    n = 0;
    step = *(u16 *)0x0603FDBC;
    val = *(u16 *)out_ptr;
    q = (u16 *)0x060AF756;
    tbl = (u8 *)0x0607495C;

    G_060A6950 = val;

    FUN_060af756();

    tbl = (u8 *)0x06074A1C;
    n = 0;
    FUN_060af756();

    tbl = (u8 *)0x06074A5C;
    n = 0;
    FUN_060af756();

    tbl = (u8 *)0x06074A9C;
    n = 0;
    FUN_060af756();

    tbl = (u8 *)0x06074B5C;
    n = 0;
    FUN_060af756();

    tbl = (u8 *)0x06074B7C;
    n = 0;
    FUN_060af756();

    tbl = (u8 *)0x06074C3C;
    n = 0;
    FUN_060af756();

    tbl = (u8 *)0x06074C7C;
    n = 0;
    FUN_060af756();

    tbl = (u8 *)0x06074CFC;
    n = 0;
    FUN_060af756();

    G_060A6960 = 0xFF;
    val = *(u16 *)out_ptr;
    G_060A6952 = val;

    step = *(u16 *)0x0603FDBE;
    data_ptr = (u8 *)0x06074DFC;

    do {
        FUN_060af756();
        data_ptr += step;

        val = *(u16 *)(data_ptr + 8);
        val++;
        *(u16 *)(data_ptr + 8) = val;
        FUN_060af756();
        data_ptr += step;

        val = *(u16 *)(data_ptr + 16);
        val++;
        *(u16 *)(data_ptr + 16) = val;
        FUN_060af756();
        data_ptr += step;

        val = *(u16 *)(data_ptr + 24);
        val++;
        *(u16 *)(data_ptr + 24) = val;
    } while ((s16)val < 3);

    val = *(u16 *)out_ptr;
    G_060A6954 = val;

    tbl = (u8 *)0x06074F7C;
    step = *(u16 *)0x0603FDC0;
    limit = *(u16 *)0x0603FDC2;

    do {
        FUN_060af756();
        tbl += limit;

        val = *(u16 *)(tbl + 8);
        val++;
        *(u16 *)(tbl + 8) = val;
        FUN_060af756();
        tbl += limit;

        val = *(u16 *)(tbl + 16);
        val++;
        *(u16 *)(tbl + 16) = val;
        FUN_060af756();
        tbl += limit;

        val = *(u16 *)(tbl + 24);
        val++;
        *(u16 *)(tbl + 24) = val;
    } while ((s16)val < 9);

    val = *(u16 *)out_ptr;
    G_060A694E = (u8)val;
}

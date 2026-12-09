/* ROM 0x060333D8 */
// @func 0x060333D8 DECOMPILED
#include "sh2.h"

extern void FUN_060acce8(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void FUN_060ac868(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void FUN_060aca88(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void FUN_060acbcc(u32 arg0, u32 arg1, u32 arg2, u32 arg3);

#define G_06033514 (*(u16 *)0x06033514)
#define G_06033516 (*(u16 *)0x06033516)
#define G_06033518 (*(u16 *)0x06033518)
#define G_0603351A (*(u16 *)0x0603351A)
#define G_06033524 (*(u32 *)0x06033524)
#define G_06033528 (*(u32 *)0x06033528)
#define G_0603352C (*(u32 *)0x0603352C)
#define G_06033530 (*(u32 *)0x06033530)
#define G_06033534 (*(u32 *)0x06033534)
#define G_06033538 (*(u32 *)0x06033538)
#define G_0603353C (*(u32 *)0x0603353C)
#define G_06033540 (*(u32 *)0x06033540)
#define G_06033544 (*(u32 *)0x06033544)
#define G_06033548 (*(u32 *)0x06033548)
#define G_0603354C (*(u32 *)0x0603354C)
#define G_06033550 (*(u32 *)0x06033550)
#define G_06033554 (*(u32 *)0x06033554)

void FUN_060333d8(void)
{
    u8 *counter_ptr;
    u32 *table_base;
    u32 cmd_val;
    u8 idx;
    u32 table_index;

    G_06033524 = 0x06074430;
    table_base = (u32 *)G_06033528;
    counter_ptr = (u8 *)G_0603352C;

    cmd_val = G_06033530;
    idx = *counter_ptr;
    cmd_val = cmd_val + 1;
    *counter_ptr = idx + 1;
    idx = idx & 0xFF;
    table_index = (idx << 2);
    *(u32 *)((u8 *)table_base + table_index) = cmd_val;

    cmd_val = cmd_val + 1;
    idx = *counter_ptr;
    *counter_ptr = idx + 1;
    idx = idx & 0xFF;
    table_index = (idx << 2);
    *(u32 *)((u8 *)table_base + table_index) = cmd_val;

    FUN_060acce8(0x0000FF00, 7, 0, 0);

    idx = *counter_ptr;
    *counter_ptr = idx + 1;
    idx = idx & 0xFF;
    table_index = (idx << 2);
    *(u32 *)((u8 *)table_base + table_index) = G_0603353C;

    FUN_060ac868(0, 0, 0, 0);

    idx = *counter_ptr;
    *counter_ptr = idx + 1;
    idx = idx & 0xFF;
    table_index = (idx << 2);
    *(u32 *)((u8 *)table_base + table_index) = G_06033544;

    FUN_060aca88(3, 0, 0, 0);

    idx = *counter_ptr;
    *counter_ptr = idx + 1;
    idx = idx & 0xFF;
    table_index = (idx << 2);
    *(u32 *)((u8 *)table_base + table_index) = G_0603354C;

    FUN_060acbcc(G_06033518, G_06033516, 0, 0);

    idx = *counter_ptr;
    *counter_ptr = idx + 1;
    idx = idx & 0xFF;
    table_index = (idx << 2);
    *(u32 *)((u8 *)table_base + table_index) = G_06033554;

    G_06033524 = G_0603351A;

    idx = *counter_ptr;
    *counter_ptr = idx + 1;
    idx = idx & 0xFF;
    table_index = (idx << 2);
    *(u32 *)((u8 *)table_base + table_index) = cmd_val + 1;
}

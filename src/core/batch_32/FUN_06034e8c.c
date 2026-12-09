/* ROM 0x06034E8C */
// @func 0x06034E8C DECOMPILED
#include "sh2.h"

#define G_06034F96 (*(u16 *)0x06034F96)
#define G_06034F98 (*(u16 *)0x06034F98)
#define G_06034F9A (*(u16 *)0x06034F9A)
#define G_06074430 (*(u32 *)0x06074430)
#define G_060A6CE8 ((u32 *)0x060A6CE8)
#define G_0607AF8C ((u8 *)0x0607AF8C)
#define G_0607442E ((u8 *)0x0607442E)
#define G_060A49FC ((u8 *)0x060A49FC)
#define G_060A13D2 ((u16 *)0x060A13D2)
#define G_0600026C (*(u32 *)0x0600026C)
#define G_060BFBCC ((u32 *)0x060BFBCC)

extern void FUN_0603049c(u32);
extern u32 FUN_06031654(u32, u32, u8);
extern u32 FUN_060313be(u32, u32, u32);
extern void FUN_06042e00(u32 *);
extern void FUN_060aeb48(u32);
extern u32 FUN_06027d86(u32, u16);

void FUN_06034e8c(u32 arg0)
{
    u32 local_8;
    u32 local_4;
    u32 slot_index;
    u32 cmd_value;
    u32 table_base;
    u32 counter_ptr;
    u32 counter;
    u32 result;
    u32 wait_result;
    u32 loop_flag;
    u32 saved_value;
    u32 *callback_ptr;

    local_8 = arg0;

    G_06074430 = G_06034F96;

    table_base = (u32)G_060A6CE8;
    counter_ptr = (u32)G_0607AF8C;

    counter = *G_0607AF8C;
    *G_0607AF8C = counter + 1;
    slot_index = counter & 0xFF;
    G_060A6CE8[slot_index] = 0x000207AB;

    counter = *G_0607AF8C;
    *G_0607AF8C = counter + 1;
    slot_index = counter & 0xFF;
    cmd_value = 0x000207AC;
    FUN_0603049c(slot_index);
    G_060A6CE8[slot_index] = cmd_value;
    local_4 = cmd_value;

    counter = *G_0607AF8C;
    *G_0607AF8C = counter + 1;
    slot_index = counter & 0xFF;
    G_060A6CE8[slot_index] = 0x000207AE;

    result = FUN_06031654(G_06034F9A, (u32)*G_0607442E, G_060A49FC[(u32)*G_0607442E]);

    wait_result = FUN_060313be(result, local_4, 1);
    if ((s32)wait_result >= 0) {
        goto done;
    }

    counter = *G_0607AF8C;
    *G_0607AF8C = counter + 1;
    slot_index = counter & 0xFF;
    G_060A6CE8[slot_index] = 0x000207B0;

    callback_ptr = (u32 *)0x060A8E34;
    FUN_06042e00(callback_ptr);

    loop_flag = G_06034F98;
    do {
        FUN_060aeb48(0);
        saved_value = *G_060A13D2;
    } while ((loop_flag & saved_value) == 0);

    callback_ptr = (u32 *)G_0600026C;
    FUN_060313be(*callback_ptr, 0, 0);

done:
    counter = *G_0607AF8C;
    *G_0607AF8C = counter + 1;
    slot_index = counter & 0xFF;
    G_060A6CE8[slot_index] = 0x000207BC;

    saved_value = *G_060BFBCC;
    *G_060BFBCC = slot_index;

    counter = *G_0607AF8C;
    *G_0607AF8C = counter + 1;
    slot_index = counter & 0xFF;
    cmd_value = 0x000207BE;
    G_060A6CE8[slot_index] = cmd_value;
    G_060BFBCC[1] = 1;

    counter = *G_0607AF8C;
    *G_0607AF8C = counter + 1;
    slot_index = counter & 0xFF;
    cmd_value += 2;
    G_060A6CE8[slot_index] = cmd_value;

    G_06074430 = G_06034F9A;

    counter = *G_0607AF8C;
    *G_0607AF8C = counter + 1;
    slot_index = counter & 0xFF;
    cmd_value += 1;
    G_060A6CE8[slot_index] = cmd_value;
}

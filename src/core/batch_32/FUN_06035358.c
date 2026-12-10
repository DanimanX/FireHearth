/* ROM 0x06035358 */
// @func 0x06035358 DECOMPILED
#include "sh2.h"

#define G_06035456 (*(u16 *)0x06035456)
#define G_06035458 (*(u16 *)0x06035458)
#define G_0603545A (*(u16 *)0x0603545A)
#define G_06074430 (*(u32 *)0x06074430)
#define G_0607443C (*(u32 *)0x0607443C)
#define G_06074444 (*(u32 *)0x06074444)
#define G_0607AF8C (*(u8  *)0x0607AF8C)
#define G_060A6CE8 (*(u32 *)0x060A6CE8)

extern void FUN_060311C6(void);
extern void FUN_060311AC(u32);
extern u32  FUN_06031462(u32 *);
extern u32  FUN_06031220(u32, u32, u32, u32, u32);
extern u32  FUN_0601DBAE(u32);
extern void FUN_060311A0(void);

void FUN_06035358(void)
{
    u32 *table_base;
    u8  *slot_counter;
    u32  slot_index;
    u32  entry_value;
    u32 *list_head;
    u32 *list_entry;
    u32 *next_entry;
    u32  result;

    G_06074430 = G_06035456;
    slot_counter = &G_0607AF8C;
    table_base = &G_060A6CE8;

    G_0607AF8C = G_0607AF8C + 1;
    slot_index = G_0607AF8C & 0xFF;
    table_base[slot_index] = 0x000208C0;

    FUN_060311C6();

    if ((s32)table_base >= 0) {
        FUN_060311AC(0);
    }

    list_head = &G_0607443C;
    list_entry = (u32 *)FUN_06031462(list_head);

    next_entry = list_entry;
    FUN_06031220(G_06074444, (u32)next_entry, 0, 10, (u32)list_entry);

    result = FUN_0601DBAE(G_06035458);
    if (result != 0) {
        next_entry = list_head + 1;
        list_entry = (u32 *)FUN_06031462(next_entry);
        FUN_06031220(G_06074444 + 4, (u32)list_entry, 0, 10, (u32)list_entry);
    }

    FUN_060311A0();

    if ((s32)table_base >= 0) {
        FUN_060311AC(1);

        list_entry = (u32 *)FUN_06031462(list_head);
        next_entry = list_entry;
        FUN_06031220(G_06074444, (u32)next_entry, 0, 10, (u32)list_entry);

        result = FUN_0601DBAE(G_06035458);
        if (result != 0) {
            next_entry = list_head + 1;
            list_entry = (u32 *)FUN_06031462(next_entry);
            FUN_06031220(G_06074444 + 4, (u32)list_entry, 0, 10, (u32)list_entry);
        }
    }

    G_06074430 = G_0603545A;
    G_0607AF8C = G_0607AF8C + 1;
    slot_index = G_0607AF8C & 0xFF;
    table_base[slot_index] = 0x000208D3;
}

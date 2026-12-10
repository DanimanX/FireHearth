/* ROM 0x06004F08 */
// @func 0x06004F08 DECOMPILED
#include "sh2.h"

#define G_060AF670 (*(u32 *)0x060AF670)
#define G_060A6CE8 (*(u32 *)0x060A6CE8)
#define G_0607AF8C (*(u8  *)0x0607AF8C)
#define G_060AC10C (*(u32 *)0x060AC10C)
#define G_060AABDC (*(u32 *)0x060AABDC)
#define G_060ACCE8 (*(u32 *)0x060ACCE8)
#define G_060AEB68 (*(u32 *)0x060AEB68)
#define G_0600AD6C (*(u32 *)0x0600AD6C)
#define G_06007A80 (*(u32 *)0x06007A80)
#define G_060BFBB8 (*(u8  *)0x060BFBB8)
#define G_060BFBB9 (*(u8  *)0x060BFBB9)
#define G_06000344 (*(u32 *)0x06000344)
#define G_06000300 (*(u32 *)0x06000300)
#define G_0600643E (*(u32 *)0x0600643E)
#define G_06004A64 (*(u32 *)0x06004A64)
#define G_06004A20 (*(u32 *)0x06004A20)

extern u32 FUN_060046ae(u32 a, u32 b, u32 c, u32 d);
extern u32 sys_push_vblank_handlers(u32 a, u32 b, u32 c, u32 d);

void FUN_06004f08(void)
{
    u32 *work_table;
    u8 *slot_counter;
    u32 slot_index;
    u32 (*fn)(u32, u32, u32, u32);
    u32 value;

    work_table = (u32 *)G_060A6CE8;
    slot_counter = &G_0607AF8C;

    /* Slot 0: call thunk at 0x060AF670 with (0, 0, 0x00010299, 0) */
    slot_index = (u32)(*slot_counter++);
    work_table[slot_index] = 0x00010299;
    fn = (u32 (*)(u32, u32, u32, u32))G_060AF670;
    fn(0, 0, 0x00010299, 0);

    /* Slot 1: call FUN_060AC10C with (0, 0, 0x000102A0, 0) */
    slot_index = (u32)(*slot_counter++);
    work_table[slot_index] = 0x000102A0;
    fn = (u32 (*)(u32, u32, u32, u32))G_060AC10C;
    fn(0, 0, 0x000102A0, 0);

    /* Slot 2: call FUN_060AABDC with (0, 0, 0x000102A4, 0) */
    slot_index = (u32)(*slot_counter++);
    work_table[slot_index] = 0x000102A4;
    fn = (u32 (*)(u32, u32, u32, u32))G_060AABDC;
    fn(0, 0, 0x000102A4, 0);

    /* Slot 3: call FUN_060ACCE8 with (0, 0xFFBF, 0x000102AB, 0) */
    slot_index = (u32)(*slot_counter++);
    work_table[slot_index] = 0x000102AB;
    fn = (u32 (*)(u32, u32, u32, u32))G_060ACCE8;
    fn(0, 0x0000FFBF, 0x000102AB, 0);

    /* Slot 4: call FUN_060AEB68 with (0, 0, 0x000102B3, 0) */
    slot_index = (u32)(*slot_counter++);
    work_table[slot_index] = 0x000102B3;
    fn = (u32 (*)(u32, u32, u32, u32))G_060AEB68;
    fn(0, 0, 0x000102B3, 0);

    /* Slot 5: call FUN_0600AD6C with (0, 0, 0x000102B6, 0) */
    slot_index = (u32)(*slot_counter++);
    work_table[slot_index] = 0x000102B6;
    fn = (u32 (*)(u32, u32, u32, u32))G_0600AD6C;
    fn(0, 0, 0x000102B6, 0);

    /* Slot 6: call FUN_06007A80 with (0, 64, 0, 0) */
    slot_index = (u32)(*slot_counter++);
    work_table[slot_index] = 0x000102BD;
    fn = (u32 (*)(u32, u32, u32, u32))G_06007A80;
    fn(0, 64, 0, 0);

    /* Slot 7: call FUN_060046AE with (0, 0, 0x000102BF, 0) */
    slot_index = (u32)(*slot_counter++);
    work_table[slot_index] = 0x000102BF;
    FUN_060046ae(0, 0, 0x000102BF, 0);

    /* Slot 8: call sys_push_vblank_handlers with (0x06004A20, 0x06004A64, 0x000102C1, 0) */
    slot_index = (u32)(*slot_counter++);
    work_table[slot_index] = 0x000102C1;
    sys_push_vblank_handlers(G_06004A20, G_06004A64, 0x000102C1, 0);

    /* Conditional block based on two flag bytes */
    if (G_060BFBB8 == G_060BFBB9) {
        /* Flags equal: call three function pointers */
        fn = (u32 (*)(u32, u32, u32, u32))G_06000344;
        fn(0xFFFFFFFF, (u32)(*(u16 *)0x0600503A), 0, 0);

        fn = (u32 (*)(u32, u32, u32, u32))G_06000300;
        fn(0, 0, G_0600643E, 0);

        fn = (u32 (*)(u32, u32, u32, u32))G_06000344;
        fn((u32)(*(u16 *)0x0600503C), 0, 0, 77);
    }

    /* Slot 9: store 0x000102CB */
    slot_index = (u32)(*slot_counter++);
    work_table[slot_index] = 0x000102CB;
}

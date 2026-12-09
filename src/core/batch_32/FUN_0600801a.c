/* ROM 0x0600801A */
// @func 0x0600801A DECOMPILED
#include "sh2.h"

extern void FUN_0601805c(void);
extern void FUN_06018650(void);
extern void FUN_06005416(u32 *p);
extern u32 FUN_0605591c(u32 arg1, u32 arg2);

#define G_0600808C (*(u16 *)0x0600808C)
#define G_0600808E (*(u16 *)0x0600808E)
#define G_060080F8 (*(u32 *)0x060080F8)

void FUN_0600801a(void)
{
    u32 *high_work_ram;
    u32 *current_node;
    u32 *next_node;
    u32 *temp;
    u32 *base;
    u32 *result;
    u16 search_value;
    u16 compare_value;
    s8 type_field;
    u32 offset;
    u32 *child;
    u32 *check_ptr;
    u32 *lookup_result;

    FUN_0601805c();
    FUN_06018650();

    high_work_ram = (u32 *)0x060A1368;
    search_value = G_0600808C;
    current_node = (u32 *)*(u32 *)((u8 *)high_work_ram + 4);
    current_node = (u32 *)*(u32 *)((u8 *)current_node + 4);

    for (;;) {
        type_field = *(s8 *)((u8 *)current_node + 15);
        offset = (u32)type_field;
        offset = offset * 4;
        offset = offset + (u32)type_field;
        offset = offset * 4;
        offset = (u32)(s8)type_field;
        child = (u32 *)((u8 *)high_work_ram + offset + 4);

        if (*child == (u32)current_node) {
            break;
        }

        if (*(u16 *)((u8 *)current_node + 92) == 1) {
            compare_value = G_0600808E;
            if ((u32)compare_value == (u32)(u16)type_field) {
                next_node = (u32 *)*(u32 *)((u8 *)current_node + 4);
                current_node = next_node;
                continue;
            }
        } else {
            compare_value = *(u16 *)((u8 *)current_node + 20);
            if (search_value != compare_value) {
                FUN_06005416(current_node);
                current_node = (u32 *)*(u32 *)((u8 *)current_node + 4);
                continue;
            }
            FUN_0601805c();
            next_node = (u32 *)*(u32 *)((u8 *)current_node + 4);
            current_node = next_node;
            continue;
        }
        next_node = (u32 *)*(u32 *)((u8 *)current_node + 4);
        current_node = next_node;
    }

    base = high_work_ram;
    base = base + 20;
    temp = high_work_ram;
    temp = temp + 80;

    for (;;) {
        next_node = (u32 *)*(u32 *)((u8 *)base + 4);
        base = next_node;

        type_field = *(s8 *)((u8 *)next_node + 15);
        offset = (u32)type_field;
        offset = offset * 4;
        offset = offset + (u32)type_field;
        offset = offset * 4;
        offset = (u32)(s8)type_field;
        child = (u32 *)((u8 *)high_work_ram + offset + 4);

        if (*child == (u32)next_node) {
            break;
        }

        if (*(u16 *)((u8 *)next_node + 92) == 1) {
            compare_value = G_0600808E;
            if ((u32)compare_value == (u32)(u16)type_field) {
                lookup_result = (u32 *)*(u32 *)((u8 *)next_node + 4);
                next_node = lookup_result;
                continue;
            }
        } else {
            compare_value = *(u16 *)((u8 *)next_node + 20);
            if (search_value != compare_value) {
                FUN_06005416(next_node);
                next_node = (u32 *)*(u32 *)((u8 *)next_node + 4);
                continue;
            }
            FUN_0601805c();
            lookup_result = (u32 *)*(u32 *)((u8 *)next_node + 4);
            next_node = lookup_result;
            continue;
        }
        lookup_result = (u32 *)*(u32 *)((u8 *)next_node + 4);
        next_node = lookup_result;
    }

    lookup_result = (u32 *)G_060080F8;
    lookup_result = (u32 *)((u8 *)next_node + *(u32 *)G_060080F8);

    if (*lookup_result != 0) {
        result = FUN_0605591c((u32)*lookup_result + 6, 2);
        if (result == 1) {
            return;
        }
    }

    FUN_06005416(next_node);
    next_node = (u32 *)*(u32 *)((u8 *)next_node + 4);
}

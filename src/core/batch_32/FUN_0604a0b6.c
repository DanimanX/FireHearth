/* ROM 0x0604A0B6 */
// @func 0x0604A0B6 DECOMPILED
#include "sh2.h"

extern u32 FUN_06056308(u32);
extern u32 FUN_0602ba5c(u32, u32, u32, u32, u32, u32);

#define G_060A481C (*(u32 *)0x060A481C)
#define G_060A1458 (*(u32 *)0x060A1458)
#define G_060A1456 (*(u16 *)0x060A1456)
#define G_060A294  (*(u16 *)0x060A294)

void FUN_0604a0b6(u32 *out_entry)
{
    u32 *work_base;
    u32 *table_base;
    u32 mask;
    u32 zero;
    u32 offset_8000;
    u32 result;
    u32 val_a;
    u32 val_b;
    u32 abs_a;
    u32 abs_b;
    u32 max_abs;
    u32 max_abs2;
    u32 threshold;
    u32 limit;
    u32 saved_val;
    u32 entry_field28;
    u32 entry_field32;
    u32 table_field16;
    u32 table_field24;
    u32 table_field20;
    u32 table_field28;
    u32 shifted_a;
    u32 shifted_b;
    u32 masked_result;

    work_base = out_entry;
    table_base = (u32 *)0x060A1458;
    mask = G_060A1456;
    zero = 0;
    offset_8000 = 0x00008000;

    result = FUN_06056308((u32)G_060A481C);
    val_a = (result & mask) << 16;
    val_a += 0xFF800000;
    val_b = 0xFF800000 + ((result & mask) << 16);

    if ((s32)val_a >= 0) {
        abs_a = val_a;
    } else {
        abs_a = -val_a;
    }

    if ((s32)val_b >= 0) {
        abs_b = val_b;
    } else {
        abs_b = -val_b;
    }

    if ((s32)abs_b > (s32)abs_a) {
        if ((s32)val_a >= 0) {
            threshold = 0x00300000;
            if ((s32)val_a >= (s32)threshold) {
                threshold = 0x00700000;
            }
            out_entry[24] = (threshold >= 0x00700000) ? 3 : 2;
        } else {
            limit = 0xFFD00000;
            if ((s32)val_a > (s32)limit) {
                val_a = 0xFF900000;
            }
            out_entry[24] = 2;
        }
    } else {
        if ((s32)val_b >= 0) {
            threshold = 0x00300000;
            if ((s32)val_b >= (s32)threshold) {
                threshold = 0x00700000;
            }
            out_entry[24] = 0;
        } else {
            limit = 0xFFD00000;
            if ((s32)val_b > (s32)limit) {
                val_b = 0xFF900000;
            }
            out_entry[24] = 1;
        }
    }

    entry_field28 = val_a + *(u32 *)((u32)G_060A481C + 28);
    out_entry[28] = entry_field28;
    entry_field32 = val_b + *(u32 *)((u32)G_060A481C + 32);
    out_entry[32] = entry_field32;
    out_entry[36] = 0;

    table_field16 = *(u32 *)((u32)table_base + 16);
    if ((s32)entry_field28 < (s32)table_field16) goto done;

    saved_val = entry_field28;
    table_field24 = *(u32 *)((u32)table_base + 24) + 0x01400000;
    if ((s32)saved_val >= (s32)table_field24) goto done;

    entry_field32 = out_entry[32];
    table_field20 = *(u32 *)((u32)table_base + 20);
    if ((s32)entry_field32 < (s32)table_field20) goto done;

    table_field28 = *(u32 *)((u32)table_base + 28) + 0x00E00000;
    if ((s32)entry_field32 >= (s32)table_field28) goto done;

    shifted_a = entry_field28 + offset_8000;
    shifted_b = entry_field32 + offset_8000;
    shifted_a >>= 16;
    shifted_a = (s16)shifted_a;
    shifted_b >>= 16;
    shifted_b = (s16)shifted_b;

    result = FUN_0602ba5c(0, 0, 0, shifted_a, shifted_b, out_entry[24]);

    masked_result = result & 127;
    if (masked_result == 127) goto done;

    G_060A294 = G_060A294;

done:
    return;
}

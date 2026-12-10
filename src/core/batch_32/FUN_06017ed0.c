/* ROM 0x06017ED0 */
// @func 0x06017ED0 DECOMPILED
#include "sh2.h"

#define G_0609AC30 (*(u16 *)0x0609AC30)
#define G_060A4928 (*(u32 *)0x060A4928)
#define G_060BFBCC (*(u16 *)0x060BFBCC)
#define G_0609AC34 (*(u16 *)0x0609AC34)
#define G_060BFC30 (*(u8  *)0x060BFC30)
#define G_0609AC36 (*(u16 *)0x0609AC36)
#define G_0609AC32 (*(u16 *)0x0609AC32)
#define G_060BFC4A ((u8 *)0x060BFC4A)
#define G_060BFC3F (*(u8  *)0x060BFC3F)
#define G_06017FAE (*(u16 *)0x06017FAE)
#define G_06017FB0 (*(u16 *)0x06017FB0)

extern void FUN_0601d138(u32 arg0, u32 arg1);

void FUN_06017ed0(u32 *entity)
{
    s8 entity_type;
    s16 result;
    s16 counter;
    s16 max_value;
    s16 table_index;
    s16 two;
    s8 *table_base;
    u16 *counter_ptr;
    s16 temp;
    s8 byte_val;
    s8 byte_val2;
    u32 *ptr;
    s8 *table_ptr;
    s8 offset;

    entity_type = *(s8 *)((u8 *)entity + *(u16 *)0x6017fac);
    result = 0;

    if (entity[3] != 1) {
        ptr = (u32 *)0x060A4928;
        if (*ptr != 0) {
            ptr = (u32 *)0x060BFBCC;
            if (*ptr != 0) {
                goto write_result;
            }
        }
    }

write_result:
    G_0609AC30 = result;

    counter = G_0609AC34;
    byte_val = G_060BFC30;

    if (counter == (s16)byte_val) {
        two = 2;
    } else {
        byte_val2 = (s8)(s8)byte_val;
        G_0609AC34 = byte_val2;
        G_0609AC30 = result;
        two = 0;
    }

    counter_ptr = &G_0609AC32;

    if (G_0609AC30 == 0) {
        table_index = entity_type * 5;
        table_base = G_060BFC4A;
        offset = (s8)(s8)((u8)((u32)table_index << 1));
        table_ptr = table_base + offset;
        byte_val = table_ptr[4];
        byte_val2 = table_ptr[3];
        if ((s8)byte_val2 <= (s8)byte_val) {
            return;
        }
        G_0609AC32 = result;
        if ((u8)G_060BFC3F == 1) {
            temp = G_06017FAE;
        } else {
            temp = G_06017FB0;
        }
        G_0609AC36 = temp;
        G_0609AC30 = two;
        return;
    }

    if (G_0609AC30 == 1) {
        temp = G_0609AC32;
        G_0609AC32 = temp + 1;
        temp = (s16)(s8)(s16)(temp + 1 - 1);
        if (G_06017FB0 <= temp) {
            return;
        }
        G_0609AC32 = result;
        G_0609AC30 = two;
        return;
    }

    if (G_0609AC30 == 2) {
        temp = G_0609AC32;
        G_0609AC32 = temp + 1;
        temp = (s16)(temp + 1 - 1);
        if (G_0609AC36 <= temp) {
            goto check_table;
        }
        G_0609AC32 = result;
        FUN_0601d138(entity_type, 1);

check_table:
        table_index = entity_type * 5;
        table_base = G_060BFC4A;
        offset = (s8)(s8)((u8)((u32)table_index << 1));
        table_ptr = table_base + offset;
        byte_val = table_ptr[4];
        byte_val2 = table_ptr[3];
        if (byte_val2 == byte_val) {
            G_0609AC30 = result;
        }
        return;
    }
}

/* ROM 0x060B5C24 */
// @func 0x060B5C24 DECOMPILED
#include "sh2.h"

extern u32 __get_sr(void);
extern void __set_sr(u32 v);

#define G_060B5C5C (*(u16 *)0x060B5C5C)
#define G_060B5D28 (*(u16 *)0x060B5D28)
#define G_060B5D2C (*(u32 *)0x060B5D2C)
#define G_060B5D30 (*(u32 *)0x060B5D30)
#define G_060B5D34 (*(u32 *)0x060B5D34)
#define G_060B5D38 (*(u32 *)0x060B5D38)
#define G_060B5D3C (*(u32 *)0x060B5D3C)
#define G_060B5D40 (*(u32 *)0x060B5D40)
#define G_060B5D44 (*(u32 *)0x060B5D44)
#define G_060B5D48 (*(u32 *)0x060B5D48)

/* Selects a handler table and a parameter value based on the object type,
   then calls three functions to process the object and store results. */
void FUN_060b5c24(u32 *object)
{
    u32 object_type;
    u32 *handler_table;
    u32 param_value;
    u32 saved_sr;
    u32 *dest_addr;
    u32 result;

    saved_sr = __get_sr();
    object_type = (saved_sr >> 2) & 0xF;
    __set_sr((saved_sr & G_060B5C5C) | 0xF0);

    handler_table = 0;
    param_value = 0;

    if (object_type == 0) {
        handler_table = (u32 *)0x060B5D4C;
    } else if (object_type == 1) {
        handler_table = (u32 *)0x060B5DBC;
        param_value = 75;
    } else if (object_type == 2) {
        handler_table = (u32 *)0x060B5E2C;
        param_value = 73;
    }

    dest_addr = (u32 *)((u32)object * 4);

    /* First call: process object with param_value */
    result = ((u32 (*)(u32, u32))(*(u32 *)G_060B5D30))(
        G_060B5D2C + (u32)object * 4, param_value);
    *(u32 *)dest_addr = result;

    /* Second call: process object with param_value */
    result = ((u32 (*)(u32, u32))(*(u32 *)G_060B5D38))(
        G_060B5D34 + (u32)object * 4, param_value);
    *(u32 *)dest_addr = result;

    /* Set a flag byte to 1 at table_base + object_index */
    *(u8 *)(G_060B5D3C + (u32)object) = 1;

    /* Third call: notify with param_value */
    ((void (*)(u32))(*(u32 *)G_060B5D40))(param_value);

    /* Fourth call: notify with 0 */
    ((void (*)(u32))(*(u32 *)G_060B5D44))(0);

    /* Store the mask value at an offset into a global table */
    *(u16 *)(G_060B5D48 + ((u32)object << 5)) = G_060B5D28;

    __set_sr((saved_sr & 0xF0) | (saved_sr & 0xF));
}

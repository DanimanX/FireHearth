/* ROM 0x060B886E */
// @func 0x060B886E DECOMPILED
#include "sh2.h"

extern u32 get_sr(void);
extern void set_sr(u32 v);
extern void FUN_060bf65c(void);
extern void FUN_060b99d4(void);

#define G_060B8942 (*(u16 *)0x060B8942)
#define G_060B8944 (*(u16 *)0x060B8944)
#define G_060B8946 (*(u16 *)0x060B8946)
#define G_060B8948 (*(u16 *)0x060B8948)
#define G_060B894C (*(u32 *)0x060B894C)
#define G_060B8950 (*(u32 *)0x060B8950)
#define G_060B8954 (*(u32 *)0x060B8954)
#define G_060B8958 (*(u32 *)0x060B8958)
#define G_060B895C (*(u32 *)0x060B895C)
#define G_060B8960 (*(u32 *)0x060B8960)
#define G_060B8964 (*(u32 *)0x060B8964)
#define G_060B8968 (*(u32 *)0x060B8968)
#define G_060B896C (*(u32 *)0x060B896C)

void FUN_060b886e(u32 *param_struct)
{
    u32 *base_ptr;
    u32 field_at_8;
    u32 field_at_72;
    u32 saved_sr;
    u32 saved_priority;
    u32 *ptr_a;
    u32 *ptr_b;
    u32 result;
    u32 temp;

    base_ptr = param_struct;
    field_at_8 = *(u32 *)((u8 *)param_struct + 8);
    field_at_72 = *(u32 *)((u8 *)param_struct + 72);

    if (field_at_72 >= field_at_8) {
        saved_sr = get_sr();
        saved_priority = saved_sr & 0xF;

        set_sr((saved_sr & G_060B8942) | 0xF0);

        ptr_a = (u32 *)G_060B894C;
        temp = *(u16 *)ptr_a;

        if (temp & 1) {
            ptr_b = (u32 *)G_060B8950;
            if (*(u32 *)ptr_b) {
                result = G_060B8958;
            } else {
                result = G_060B895C;
            }
        } else {
            ptr_b = (u32 *)G_060B8950;
            if (*(u32 *)ptr_b) {
                result = G_060B8954;
            } else {
                result = G_060B8960;
            }
        }

        result = result >> 13;
        result = (result + 1) >> 1;
        *(u32 *)((u8 *)base_ptr + 72) = result;

        FUN_060bf65c();
        FUN_060b99d4();

        *(u32 *)((u8 *)base_ptr + 4) = 4;
        *(u32 *)((u8 *)base_ptr + G_060B8946) = 0;
        ptr_b = (u32 *)G_060B896C;
        *(u32 *)((u8 *)base_ptr + G_060B8948) = *(u32 *)ptr_b;

        set_sr(((saved_priority & 0xF) << 4) | (get_sr() & G_060B8942));
    }
}

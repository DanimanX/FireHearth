/* ROM 0x060316F0 */
// @func 0x060316F0 DECOMPILED
#include "sh2.h"

#define G_06074430 (*(u32 *)0x06074430)
#define G_060A6CE8 (*(u32 *)0x060A6CE8)
#define G_0607AF8C (*(u32 *)0x0607AF8C)
#define G_00020134 (*(u32 *)0x00020134)
#define G_00020145 (*(u32 *)0x00020145)
#define G_06074434 (*(u32 *)0x06074434)
#define G_00020139 (*(u32 *)0x00020139)
#define G_0002013C (*(u32 *)0x0002013C)
#define G_0002013E (*(u32 *)0x0002013E)
#define G_00020143 (*(u32 *)0x00020143)
#define G_00020148 (*(u32 *)0x00020148)
#define G_0002014A (*(u32 *)0x0002014A)
#define G_060A8AC4 (*(u32 *)0x060A8AC4)
#define G_060A8AD0 (*(u32 *)0x060A8AD0)
#define G_060BFBD6 (*(u32 *)0x060BFBD6)
#define G_060BFBD7 (*(u32 *)0x060BFBD7)
#define G_060BFBD8 (*(u32 *)0x060BFBD8)

#define G_06031864 (*(u16 *)0x06031864)
#define G_06031866 (*(u16 *)0x06031866)
#define G_06031868 (*(u16 *)0x06031868)
#define G_0603186A (*(u16 *)0x0603186A)
#define G_0603186C (*(u16 *)0x0603186C)
#define G_0603186E (*(u16 *)0x0603186E)
#define G_06031870 (*(u16 *)0x06031870)
#define G_060319B6 (*(u16 *)0x060319B6)
#define G_060319B8 (*(u16 *)0x060319B8)
#define G_060319BA (*(u16 *)0x060319BA)

extern void FUN_06032f80(void);
extern void FUN_06006a50(u32);
extern void FUN_060330dc(void);
extern void vdp2_enable_display(u32);
extern void FUN_06033488(u32);
extern void FUN_060043da(u32);
extern void FUN_06004490(u32);
extern void FUN_0602e14c(u32);
extern void FUN_06006b20(void);
extern void FUN_0602bf8e(void);

void FUN_060316f0(void)
{
    u32 *work_base;
    u32 *table_base;
    u32 *loop_counter_ptr;
    u32 *param_a;
    u32 *param_b;
    u32 *param_c = (u32 *)0;
    u8 *counter_byte_ptr;
    u16 val_0143;
    u16 val_0145;
    u32 slot_index;
    u32 tmp;

    work_base = (u32 *)G_06074430;
    table_base = (u32 *)G_060A6CE8;
    counter_byte_ptr = (u8 *)G_0607AF8C;
    param_a = (u32 *)G_00020134;
    param_b = (u32 *)G_00020145;
    val_0143 = G_06031866;
    val_0145 = G_06031866 + 2;

    *work_base = G_06031864;
    tmp = *counter_byte_ptr;
    tmp = tmp + 1;
    *counter_byte_ptr = (u8)tmp;
    tmp = tmp - 1;
    slot_index = (tmp & 0xFF) << 2;
    table_base[slot_index] = (u32)param_a;

    if (*(u32 *)G_06074434 != 1) {
        goto done;
    }

    FUN_06032f80();

    *work_base = G_06031868;
    tmp = *counter_byte_ptr;
    tmp = tmp + 1;
    *counter_byte_ptr = (u8)tmp;
    tmp = tmp - 1;
    slot_index = (tmp & 0xFF) << 2;
    table_base[slot_index] = G_00020139;
    FUN_06006a50(slot_index);
    FUN_060330dc();

    *work_base = G_0603186A;
    tmp = *counter_byte_ptr;
    tmp = tmp + 1;
    *counter_byte_ptr = (u8)tmp;
    tmp = tmp - 1;
    slot_index = (tmp & 0xFF) << 2;
    table_base[slot_index] = G_0002013C;
    vdp2_enable_display(slot_index);

    *work_base = G_0603186C;
    tmp = *counter_byte_ptr;
    tmp = tmp + 1;
    *counter_byte_ptr = (u8)tmp;
    tmp = tmp - 1;
    slot_index = (tmp & 0xFF) << 2;
    table_base[slot_index] = G_0002013E;
    tmp = G_0603186E;

loop_body:
    FUN_06033488(0);

    *work_base = G_06031870;
    tmp = *counter_byte_ptr;
    tmp = tmp + 1;
    *counter_byte_ptr = (u8)tmp;
    tmp = tmp - 1;
    slot_index = (tmp & 0xFF) << 2;
    table_base[slot_index] = (u32)param_b;

    *work_base = val_0143;
    tmp = *counter_byte_ptr;
    tmp = tmp + 1;
    *counter_byte_ptr = (u8)tmp;
    tmp = tmp - 1;
    slot_index = (tmp & 0xFF) << 2;
    table_base[slot_index] = G_00020143;
    FUN_06004490(slot_index);

    *work_base = val_0145;
    tmp = *counter_byte_ptr;
    tmp = tmp + 1;
    *counter_byte_ptr = (u8)tmp;
    tmp = tmp - 1;
    slot_index = (tmp & 0xFF) << 2;
    table_base[slot_index] = (u32)param_c;
    FUN_06033488(--tmp);

    if (tmp != 0) {
        goto loop_body;
    }

    FUN_06032f80();

    *work_base = G_060319B6;
    tmp = *counter_byte_ptr;
    tmp = tmp + 1;
    *counter_byte_ptr = (u8)tmp;
    tmp = tmp - 1;
    slot_index = (tmp & 0xFF) << 2;
    table_base[slot_index] = (u32)param_b;

    *work_base = val_0143;
    tmp = *counter_byte_ptr;
    tmp = tmp + 1;
    *counter_byte_ptr = (u8)tmp;
    tmp = tmp - 1;
    slot_index = (tmp & 0xFF) << 2;
    table_base[slot_index] = G_00020143;
    FUN_06004490(slot_index);

    *work_base = val_0145;
    tmp = *counter_byte_ptr;
    tmp = tmp + 1;
    *counter_byte_ptr = (u8)tmp;
    tmp = tmp - 1;
    slot_index = (tmp & 0xFF) << 2;
    table_base[slot_index] = (u32)param_c;
    tmp = tmp - 1;

    if (tmp != 0) {
        goto loop_body;
    }

    FUN_06032f80();

    *work_base = G_060319B8;
    tmp = *counter_byte_ptr;
    tmp = tmp + 1;
    *counter_byte_ptr = (u8)tmp;
    tmp = tmp - 1;
    slot_index = (tmp & 0xFF) << 2;
    table_base[slot_index] = G_00020148;

done:
    *work_base = G_060319BA;
    tmp = *counter_byte_ptr;
    tmp = tmp + 1;
    *counter_byte_ptr = (u8)tmp;
    tmp = tmp - 1;
    slot_index = (tmp & 0xFF) << 2;
    table_base[slot_index] = G_0002014A;
    FUN_0602e14c(slot_index);

    tmp = 1;
    FUN_06032f80();
    *(u32 *)G_06074434 = tmp;

    FUN_06006b20();

    *(u8 *)G_060BFBD6 = 65;
    *(u8 *)G_060BFBD7 = 68;
    *(u8 *)G_060BFBD8 = 86;
    FUN_0602bf8e();
}

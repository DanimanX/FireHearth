/* ROM 0x06004708 */
// @func 0x06004708 DECOMPILED
#include "sh2.h"

#define G_060A6CE8 (*(u32 *)0x060A6CE8)
#define G_0607AF8C (*(u8  *)0x0607AF8C)
#define G_0001014D (*(u32 *)0x0001014D)
#define G_00010151 (*(u32 *)0x00010151)
#define G_00010155 (*(u32 *)0x00010155)
#define G_06083ED4 (*(u32 *)0x06083ED4)
#define G_00010157 (*(u32 *)0x00010157)
#define G_00010159 (*(u32 *)0x00010159)
#define G_0001015C (*(u32 *)0x0001015C)
#define G_0001015E (*(u32 *)0x0001015E)
#define G_00010161 (*(u32 *)0x00010161)
#define G_00010163 (*(u32 *)0x00010163)
#define G_00010166 (*(u32 *)0x00010166)
#define G_00010168 (*(u32 *)0x00010168)
#define G_06056A4C (*(u32 *)0x06056A4C)
#define G_06000344 (*(u32 *)0x06000344)
#define G_06000304 (*(u32 *)0x06000304)
#define G_06000300 (*(u32 *)0x06000300)
#define G_06004862 (*(u16 *)0x06004862)
#define G_06004864 (*(u16 *)0x06004864)
#define G_06004866 (*(u16 *)0x06004866)

#define CALL_BIOS_06000344 (*(void (**)(u32, u32, u32))0x06000344)
#define CALL_BIOS_06000304 (*(void (**)(u32, u32, u32))0x06000304)
#define CALL_BIOS_06000300 (*(void (**)(u32, u32, u32))0x06000300)

extern u32 __sts_sr(void);
extern void __ldc_sr(u32 v);

void FUN_06004708(u32 *param1, u32 *param2)
{
    u32 *work_ram_base = (u32 *)0x060A6CE8;
    u8 *command_counter = (u8 *)0x0607AF8C;
    u32 saved_sr;
    u32 *output_ptr;
    u32 slot_index;
    u32 *func_ptr;

    G_0607AF8C++;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    work_ram_base[slot_index] = G_0001014D;

    saved_sr = __sts_sr();
    __ldc_sr((saved_sr & (u32)G_06004862) | 240);

    G_0607AF8C++;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    work_ram_base[slot_index] = G_0001014D + 2;

    func_ptr = (u32 *)G_06000344;
    CALL_BIOS_06000344(0xFFFFFFFF, (u32)G_06004864, 0);

    G_0607AF8C++;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    work_ram_base[slot_index] = G_00010151;

    G_06056A4C++;
    output_ptr = (u32 *)((G_06056A4C - 1) * 8 + (u32)G_06083ED4);

    G_0607AF8C++;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    work_ram_base[slot_index] = G_00010155;

    func_ptr = (u32 *)G_06000304;
    CALL_BIOS_06000304(64, 0, *(u32 *)G_06000304);
    *output_ptr = (u32)func_ptr;

    G_0607AF8C++;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    work_ram_base[slot_index] = G_00010157;

    func_ptr = (u32 *)G_06000304;
    CALL_BIOS_06000304(65, 0, *(u32 *)G_06000304);
    output_ptr[1] = (u32)func_ptr;

    G_0607AF8C++;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    work_ram_base[slot_index] = G_00010159;

    if (param1 != 0) {
        G_0607AF8C++;
        slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
        work_ram_base[slot_index] = G_0001015C;

        func_ptr = (u32 *)G_06000300;
        CALL_BIOS_06000300(64, (u32)param1, *(u32 *)G_06000300);

        G_0607AF8C++;
        slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
        work_ram_base[slot_index] = G_0001015E;
    }

    if (param2 != 0) {
        G_0607AF8C++;
        slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
        work_ram_base[slot_index] = G_00010161;

        func_ptr = (u32 *)G_06000300;
        CALL_BIOS_06000300(65, (u32)param2, *(u32 *)G_06000300);

        G_0607AF8C++;
        slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
        work_ram_base[slot_index] = G_00010163;
    }

    G_0607AF8C++;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    work_ram_base[slot_index] = G_00010166;

    func_ptr = (u32 *)G_06000344;
    CALL_BIOS_06000344(0, (u32)G_06004866, 0);

    G_0607AF8C++;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    work_ram_base[slot_index] = G_00010168;

    saved_sr = __sts_sr();
    __ldc_sr(saved_sr & (u32)G_06004862);

    G_0607AF8C++;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    work_ram_base[slot_index] = G_00010168 + 2;
}

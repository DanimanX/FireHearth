/* ROM 0x060B73A8 */
// @func 0x060B73A8 DECOMPILED
#include "sh2.h"

extern u32 FUN_060b1b94(u32 arg);
extern u32 FUN_060b61f8(u32 arg);
extern u32 FUN_060b615c(u32 arg);

#define HIGH_WORK_RAM_BASE (*(u32 *)0x060B7408)
#define POINTER_TABLE_BASE (*(u32 *)0x060B740C)
#define TABLE_A_BASE (*(u32 *)0x060B7410)
#define TABLE_B_BASE (*(u32 *)0x060B7414)
#define TABLE_C_BASE (*(u32 *)0x060B7418)
#define THRESHOLD_01680000 (*(u32 *)0x060B7510)
#define STRUCT_ARRAY_BASE (*(u32 *)0x060B7518)
#define PTR_B1B94 (*(u32 *)0x060B7514)
#define PTR_B61F8 (*(u32 *)0x060B7520)
#define PTR_B615C (*(u32 *)0x060B7528)
#define TABLE_D_BASE (*(u32 *)0x060B7524)

void FUN_060b73a8(void)
{
    u32 *highWorkRam;
    u32 *ptrTable;
    u32 selector;
    u32 idx;
    u32 *tableA;
    u32 *tableB;
    u32 *tableC;
    u32 *tableD;
    u32 *structArray;
    u32 *structPtr;
    u32 *structEntry;
    u32 val1;
    u32 val2;
    u32 result;

    selector = 0;
    highWorkRam = (u32 *)HIGH_WORK_RAM_BASE;
    ptrTable = (u32 *)POINTER_TABLE_BASE;

    val1 = *ptrTable;

    if (val1 == 1) {
        selector = (u16)selector;
        goto process_selector;
    }
    if (val1 == 2) {
        selector = 1;
        goto process_selector;
    }
    goto store_result;

process_selector:
    idx = (u16)selector;
    tableA = (u32 *)TABLE_A_BASE;
    tableB = (u32 *)TABLE_B_BASE;
    tableC = (u32 *)TABLE_C_BASE;

    idx = idx * 4;

    val1 = *(u32 *)((u8 *)tableA + idx);
    if (val1 != 0) {
        goto store_result;
    }

    val1 = *(u32 *)((u8 *)tableB + idx);
    if (val1 == 0) {
        val2 = *(u32 *)((u8 *)tableC + idx);
        if (val2 == 0) {
            goto store_result;
        }
    }

    idx = (u16)selector * 4;
    *(u32 *)((u8 *)highWorkRam + idx) = selector;
    goto done;

store_result:
    idx = (u16)selector * 4;
    *(u32 *)((u8 *)highWorkRam + idx) = selector;

done:
    idx = (u16)selector * 4;
    val1 = *(u32 *)((u8 *)highWorkRam + idx);

    if ((s32)val1 >= 0) {
        result = val1 + THRESHOLD_01680000;
        *(u32 *)((u8 *)highWorkRam + idx) = result;
    } else {
        result = val1 - THRESHOLD_01680000;
        *(u32 *)((u8 *)highWorkRam + idx) = result;
    }

    idx = (u16)selector;
    structArray = (u32 *)STRUCT_ARRAY_BASE;
    structPtr = (u32 *)((u8 *)highWorkRam + idx * 4);
    structEntry = (u32 *)((u8 *)structArray + idx * 12);
    tableD = (u32 *)TABLE_D_BASE;

    val1 = *(u32 *)((u8 *)tableD + idx * 4);
    val2 = *(u32 *)val1;

    result = FUN_060b61f8(*structPtr);
    FUN_060b1b94(val2);

    val1 = val2 - result;
    result = *(u32 *)((u8 *)tableD + idx * 4);
    val2 = *(u32 *)result;

    result = FUN_060b615c(*structPtr);
    FUN_060b1b94((u32)(-(s32)val2));

    val1 = val2 - result;
    structEntry[0] = val1;
    structEntry[1] = selector;

    result = *(u32 *)val1;
    val2 = result;

    result = FUN_060b615c(*structPtr);
    FUN_060b1b94(val2);

    val1 = val2 - result;
    val2 = *(u32 *)val1;

    result = FUN_060b61f8(*structPtr);
    FUN_060b1b94(val2);

    val1 = val2 - result;
    structEntry[2] = val1;

    result = FUN_060b615c(*structPtr);
    FUN_060b1b94((u32)(-(s32)result));
    structEntry[3] = (u32)(-(s32)result);

    result = FUN_060b61f8(*structPtr);
    FUN_060b1b94(result);
    structEntry[4] = result;

    result = FUN_060b61f8(*structPtr);
    FUN_060b1b94(result);
    structEntry[5] = result;

    result = FUN_060b615c(*structPtr);
    FUN_060b1b94(result);
}

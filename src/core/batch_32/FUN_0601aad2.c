/* ROM 0x0601AAD2 */
// @func 0x0601AAD2 DECOMPILED
#include "sh2.h"

extern void FUN_0601a6c8(u32, u32, u32);
extern void FUN_0601afd6(u32, u32, u32);
extern void FUN_0601b10c(u32, u32, u32);

#define G_0601AC36 (*(u16 *)0x0601AC36)
#define G_0601AC38 (*(u16 *)0x0601AC38)
#define G_0601AC3A (*(u16 *)0x0601AC3A)
#define G_0601AC3C (*(u16 *)0x0601AC3C)
#define G_0601AC3E (*(u16 *)0x0601AC3E)
#define G_0601AC40 (*(u16 *)0x0601AC40)
#define G_0601AC42 (*(u16 *)0x0601AC42)
#define G_0601AC44 (*(u16 *)0x0601AC44)
#define G_0601AC46 (*(u16 *)0x0601AC46)
#define G_0601AC48 (*(u16 *)0x0601AC48)
#define G_0601AC4A (*(u16 *)0x0601AC4A)
#define G_0601AC4C (*(u16 *)0x0601AC4C)
#define G_0601AC4E (*(u16 *)0x0601AC4E)
#define G_0601AC50 (*(u32 *)0x0601AC50)
#define G_0601ADB2 (*(u16 *)0x0601ADB2)
#define G_0601ADB4 (*(u16 *)0x0601ADB4)
#define G_0601ADB6 (*(u16 *)0x0601ADB6)
#define G_0601ADB8 (*(u16 *)0x0601ADB8)
#define G_0601ADBA (*(u16 *)0x0601ADBA)
#define G_0601ADBC (*(u16 *)0x0601ADBC)
#define G_0601ADBE (*(u16 *)0x0601ADBE)
#define G_0601ADC0 (*(u16 *)0x0601ADC0)
#define G_0601ADC2 (*(u16 *)0x0601ADC2)
#define G_0601ADC4 (*(u16 *)0x0601ADC4)
#define G_0601ADC6 (*(u16 *)0x0601ADC6)
#define G_0601ADC8 (*(u16 *)0x0601ADC8)
#define G_0601ADCA (*(u16 *)0x0601ADCA)
#define G_0601ADCC (*(u16 *)0x0601ADCC)
#define G_0601ADCE (*(u16 *)0x0601ADCE)
#define G_0601ADD0 (*(u16 *)0x0601ADD0)

void FUN_0601aad2(void)
{
    u32 base_addr_a;
    u32 base_addr_b;
    u32 work_ram;
    u32 *local_buf;
    u32 *ptr_field1;
    u32 *ptr_field2;
    u32 *ptr_field3;
    u32 *ptr_field4;
    u32 *ptr_field5;
    u32 *ptr_field6;
    u32 byte_val;

    base_addr_a = G_0601AC36;
    base_addr_b = G_0601AC38 - 122;
    FUN_0601a6c8(14, base_addr_a, base_addr_b);

    base_addr_b = G_0601AC3A;

    FUN_0601afd6(16, 65, base_addr_b);
    FUN_0601afd6(24, 67, base_addr_b);
    FUN_0601afd6(32, 84, base_addr_b);
    FUN_0601afd6(40, 80, base_addr_b);
    FUN_0601afd6(48, 76, base_addr_b);
    FUN_0601afd6(56, 61, base_addr_b);

    work_ram = G_0601AC50;

    local_buf = (u32 *)(work_ram + 20);
    ptr_field1 = (u32 *)(work_ram + 12);
    ptr_field2 = (u32 *)(work_ram + 28);
    ptr_field3 = (u32 *)(work_ram + 24);
    ptr_field4 = (u32 *)(work_ram + 20);
    ptr_field5 = (u32 *)(work_ram + 16);
    ptr_field6 = (u32 *)(work_ram + 4);

    *ptr_field1 = work_ram;
    byte_val = *(u8 *)(work_ram + 17);
    FUN_0601b10c((u32)local_buf, 10, byte_val);

    FUN_0601afd6(64, *ptr_field2, base_addr_b);
    FUN_0601afd6(72, *ptr_field3, base_addr_b);
    FUN_0601afd6(80, *ptr_field4, base_addr_b);
    FUN_0601afd6(96, 69, base_addr_b);
    FUN_0601afd6(104, 78, base_addr_b);
    FUN_0601afd6(112, 61, base_addr_b);

    ptr_field5 = (u32 *)(work_ram + 40);
    *ptr_field6 = (u32)ptr_field5;
    byte_val = *(u8 *)(ptr_field5 + 17);
    FUN_0601b10c((u32)ptr_field4, 10, byte_val);

    FUN_0601afd6(120, *ptr_field2, base_addr_b);
    FUN_0601afd6(G_0601AC3C, *ptr_field3, base_addr_b);
    FUN_0601afd6(G_0601AC3E, *ptr_field4, base_addr_b);
    FUN_0601afd6(74 + 78, 78, base_addr_b);
    FUN_0601afd6(80 + 80, 80, base_addr_b);
    FUN_0601afd6(107 + 61, 61, base_addr_b);

    ptr_field5 = (u32 *)(work_ram + 60);
    *ptr_field5 = (u32)ptr_field5;
    byte_val = *(u8 *)(ptr_field5 + 17);
    FUN_0601b10c((u32)ptr_field4, 10, byte_val);

    FUN_0601afd6(G_0601AC40, *ptr_field2, base_addr_b);
    FUN_0601afd6(G_0601AC42, *ptr_field3, base_addr_b);
    FUN_0601afd6(*ptr_field4, *ptr_field4, base_addr_b);
    FUN_0601afd6(G_0601AC44, 77, base_addr_a);
    FUN_0601afd6(80, 80, base_addr_b);
    FUN_0601afd6(G_0601AC46, 61, base_addr_a);

    ptr_field5 = (u32 *)(work_ram + 80);
    *ptr_field5 = (u32)ptr_field5;
    byte_val = *(u8 *)(ptr_field5 + 17);
    FUN_0601b10c((u32)ptr_field4, 10, byte_val);

    FUN_0601afd6(G_0601AC48, *ptr_field2, base_addr_b);
    FUN_0601afd6(G_0601AC4A, *ptr_field3, base_addr_b);
    FUN_0601afd6(G_0601AC4C, *ptr_field4, base_addr_b);
    FUN_0601afd6(G_0601AC4E, 66, base_addr_b);
    FUN_0601afd6(G_0601ADB2, 71, base_addr_b);
    FUN_0601afd6(G_0601ADB4, 61, base_addr_b);

    ptr_field5 = (u32 *)(work_ram + 100);
    *ptr_field5 = (u32)ptr_field5;
    byte_val = *(u8 *)(ptr_field5 + 17);
    FUN_0601b10c((u32)ptr_field4, 10, byte_val);

    FUN_0601afd6(G_0601ADB6, *ptr_field2, base_addr_b);
    FUN_0601afd6(G_0601ADB8, *ptr_field3, base_addr_b);
    FUN_0601afd6(G_0601ADBA, *ptr_field4, base_addr_b);

    base_addr_b = G_0601ADBC;

    FUN_0601afd6(40, 80, base_addr_b);
    FUN_0601afd6(48, 76, base_addr_b);
    FUN_0601afd6(56, 61, base_addr_b);

    byte_val = *(u8 *)(*ptr_field1 + 18);
    FUN_0601b10c((u32)ptr_field4, 10, byte_val);

    FUN_0601afd6(64, *ptr_field2, base_addr_b);
    FUN_0601afd6(72, *ptr_field3, base_addr_b);
    FUN_0601afd6(80, *ptr_field4, base_addr_b);
    FUN_0601afd6(96, 69, base_addr_b);
    FUN_0601afd6(104, 78, base_addr_b);
    FUN_0601afd6(112, 61, base_addr_b);

    byte_val = *(u8 *)(*ptr_field6 + 18);
    FUN_0601b10c((u32)ptr_field4, 10, byte_val);

    FUN_0601afd6(120, *ptr_field2, base_addr_b);
    FUN_0601afd6(G_0601ADBE, *ptr_field3, base_addr_b);
    FUN_0601afd6(G_0601ADC0, *ptr_field4, base_addr_b);
    FUN_0601afd6(74 + 78, 78, base_addr_b);
    FUN_0601afd6(80 + 80, 80, base_addr_b);
    FUN_0601afd6(107 + 61, 61, base_addr_b);

    byte_val = *(u8 *)(*ptr_field5 + 18);
    FUN_0601b10c((u32)ptr_field4, 10, byte_val);

    FUN_0601afd6(G_0601ADC2, *ptr_field2, base_addr_b);
    FUN_0601afd6(G_0601ADC4, *ptr_field3, base_addr_b);
    FUN_0601afd6(*ptr_field4, *ptr_field4, base_addr_b);
    FUN_0601afd6(G_0601ADC6, 77, base_addr_a);
    FUN_0601afd6(80, 80, base_addr_b);
    FUN_0601afd6(G_0601ADC8, 61, base_addr_a);

    byte_val = *(u8 *)(*ptr_field5 + 18);
    FUN_0601b10c((u32)ptr_field4, 10, byte_val);

    FUN_0601afd6(G_0601ADCA, *ptr_field2, base_addr_b);
    FUN_0601afd6(G_0601ADCC, *ptr_field3, base_addr_b);
    FUN_0601afd6(G_0601ADCE, *ptr_field4, base_addr_b);
    FUN_0601afd6(G_0601ADD0, 66, base_addr_b);
    FUN_0601afd6(G_0601ADB2, 71, base_addr_b);
    FUN_0601afd6(G_0601ADB4, 61, base_addr_b);

    byte_val = *(u8 *)(*ptr_field5 + 18);
    FUN_0601b10c((u32)ptr_field4, 10, byte_val);
}

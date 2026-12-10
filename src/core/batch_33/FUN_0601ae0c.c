/* ROM 0x0601AE0C */
// @func 0x0601AE0C DECOMPILED
#include "sh2.h"

#define G_0601AF72 (*(u16 *)0x0601AF72)
#define G_0601AF74 (*(u16 *)0x0601AF74)
#define G_0601AF76 (*(u16 *)0x0601AF76)
#define G_0601AF78 (*(u16 *)0x0601AF78)
#define G_0601AF7A (*(u16 *)0x0601AF7A)
#define G_0601AF7C (*(u16 *)0x0601AF7C)
#define G_0601AF7E (*(u16 *)0x0601AF7E)
#define G_0601AF80 (*(u16 *)0x0601AF80)
#define G_0601AF82 (*(u16 *)0x0601AF82)
#define G_0601AF84 (*(u16 *)0x0601AF84)
#define G_0601AF86 (*(u16 *)0x0601AF86)
#define G_0601AF88 (*(u32 *)0x0601AF88)
#define G_0601AF8C (*(u32 *)0x0601AF8C)
#define G_0601AFEC (*(u16 *)0x0601AFEC)
#define G_0601AFEE (*(u16 *)0x0601AFEE)
#define G_0601AFF0 (*(u16 *)0x0601AFF0)
#define G_0601AFF2 (*(u16 *)0x0601AFF2)

extern void FUN_0601afd6(u32 dest, u32 src, u32 value);
extern void FUN_0601b10c(u32 dest, u32 src, u32 value);
extern void FUN_060afa6a(u32 *dest);

void FUN_0601ae0c(void)
{
    u32 local_buf[13];
    u32 base_addr;
    u32 *ptr16;
    u32 *ptr12;
    u32 *ptr8;
    u32 *ptr4;
    u32 *ptr0;
    u32 *ptr1;
    u32 *ptr2;
    u32 *ptr3;
    u32 *ptr5;
    u32 temp;
    u32 result;

    base_addr = G_0601AF72;

    FUN_0601afd6(base_addr, 0, 68);
    FUN_0601afd6(base_addr, 16, 83);
    FUN_0601afd6(base_addr, 24, 80);
    FUN_0601afd6(base_addr, 32, 83);
    FUN_0601afd6(base_addr, 40, 80);
    FUN_0601afd6(base_addr, 48, 61);

    ptr0 = (u32 *)G_0601AF88;
    ptr1 = &local_buf[1];
    ptr2 = &local_buf[3];
    ptr3 = &local_buf[2];
    ptr4 = &local_buf[1];
    ptr5 = &local_buf[0];

    temp = (u32)(u16)*ptr0;
    FUN_0601b10c((u32)ptr1, temp, 10);

    FUN_0601afd6(base_addr, 64, *ptr2);
    FUN_0601afd6(base_addr, 72, *ptr3);
    FUN_0601afd6(base_addr, 80, *ptr4);
    FUN_0601afd6(base_addr, 88, *ptr5);
    FUN_0601afd6(base_addr, 96, 67);
    FUN_0601afd6(base_addr, 112, 69);
    FUN_0601afd6(base_addr, 120, 76);
    FUN_0601afd6(base_addr, 52, 76);
    FUN_0601afd6(base_addr, 60, 76);
    FUN_0601afd6(base_addr, 86, 58);
    FUN_0601afd6(base_addr, 75, 77);
    FUN_0601afd6(base_addr, 95, 65);
    FUN_0601afd6(base_addr, 80, 88);
    FUN_0601afd6(base_addr, 115, 61);

    FUN_060afa6a(&local_buf[1]);

    temp = (u32)(u16)local_buf[4];
    local_buf[0] = temp;
    FUN_0601b10c((u32)ptr5, temp, 10);

    FUN_0601afd6(base_addr, G_0601AF74, *ptr2);
    FUN_0601afd6(base_addr, G_0601AF76, *ptr3);
    FUN_0601afd6(base_addr, G_0601AF78, *ptr4);
    FUN_0601afd6(base_addr, G_0601AF7A, *ptr5);
    FUN_0601afd6(base_addr, G_0601AF7C, 47);
    FUN_0601afd6(base_addr, G_0601AF7E, 82);
    FUN_0601afd6(base_addr, G_0601AF80, 69);
    FUN_0601afd6(base_addr, G_0601AF82, 83);
    FUN_0601afd6(base_addr, G_0601AF84, 84);
    FUN_0601afd6(base_addr, G_0601AF86, 61);

    FUN_060afa6a(&local_buf[1]);

    temp = (u32)(u16)local_buf[4];
    local_buf[0] = temp;

    FUN_0601b10c((u32)ptr5, temp, 10);

    FUN_0601afd6(base_addr, G_0601AFEC, *ptr2);
    FUN_0601afd6(base_addr, G_0601AFEE, *ptr3);
    FUN_0601afd6(base_addr, G_0601AFF0, *ptr4);
    FUN_0601afd6(base_addr, G_0601AFF2, *ptr5);
}

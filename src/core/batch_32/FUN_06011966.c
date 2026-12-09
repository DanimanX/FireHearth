/* ROM 0x06011966 */
// @func 0x06011966 DECOMPILED
#include "sh2.h"

extern u32 FUN_0600fd0a(u32 a1, u32 a2, u32 a3, u32 a4);
extern u32 FUN_0600f9f4(u32 a1, u32 a2);
extern void FUN_0600f9ba(u32 a1);

#define HIGH_WORK_RAM (*(u8 *)0x0605A6E4)

void FUN_06011966(void)
{
    u32 loop_count;
    u8 *work_ptr;
    u32 result;
    u32 sentinel;
    u32 arg3;
    u32 arg2;
    u32 arg1;

    loop_count = 0;
    work_ptr = (u8 *)0x0605A6E4;

    do {
        arg1 = (u32)(s8)work_ptr[2];
        arg2 = 0xFFFFFFE1;
        arg3 = 0xFFFFFFE1;
        sentinel = 0xFFFFFFE1;
        result = FUN_0600fd0a(arg1, arg2, arg3, sentinel);

        work_ptr += 6;

        arg1 = (u32)(s8)work_ptr[2];
        arg2 = 0xFFFFFFE1;
        arg3 = 0xFFFFFFE1;
        sentinel = 0xFFFFFFE1;
        result = FUN_0600fd0a(arg1, arg2, arg3, sentinel);

        work_ptr += 6;

        arg1 = (u32)(s8)work_ptr[2];
        arg2 = 0xFFFFFFE1;
        arg3 = 0xFFFFFFE1;
        sentinel = 0xFFFFFFE1;
        result = FUN_0600fd0a(arg1, arg2, arg3, sentinel);

        work_ptr += 6;
        loop_count += 3;
    } while ((s32)loop_count < 3);

    FUN_0600f9f4(1, 2);
    FUN_0600f9ba(57);

    arg1 = 57;
    arg2 = 0xFFFFFFE1;
    arg3 = 0xFFFFFFE1;
    FUN_0600fd0a(arg1, arg2, arg3, 57);
}

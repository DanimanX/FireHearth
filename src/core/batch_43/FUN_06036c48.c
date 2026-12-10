/* ROM 0x06036C48 */
// @func 0x06036C48 DECOMPILED
#include "sh2.h"

extern u32 FUN_06036e8c(const void *name, s32 mode);
extern u32 FUN_06036a86(u32 handle, u32 vram_off);
extern u32 FUN_06036aae(u32 handle, s32 pal_off);
extern u32 FUN_06036b54(u32 handle, u32 vram_off, s32 pal_off, s32 count);
extern void FUN_06006706(u32 handle);

void FUN_06036c48(void)
{
    u32 handle;
    u32 size;
    u32 addr;

    handle = FUN_06036e8c((const void *)0x060A8EAC, 0);
    FUN_06036a86(handle, 0x00020000U);
    FUN_06036aae(handle, 0x0200);
    FUN_06036b54(handle, 0x00020000U, 0x0200, 16);
    FUN_06006706(handle);

    handle = FUN_06036e8c((const void *)0x060A8EB4, 0);
    size = FUN_06036a86(handle, 0x00038000U);
    FUN_06036aae(handle, 0x0400);
    FUN_06036b54(handle, 0x00038000U, 0x0400, 1);
    FUN_06006706(handle);

    handle = FUN_06036e8c((const void *)0x060A8EC0, 0);
    addr = 0x00038000U + size;
    FUN_06036a86(handle, addr);
    FUN_06036aae(handle, 0x0600);
    FUN_06036b54(handle, addr, 0x0600, 3);
    FUN_06006706(handle);

    handle = FUN_06036e8c((const void *)0x060A8ECC, 0);
    size = FUN_06036a86(handle, 0x00050000U);
    *(u32 *)0x060A4B38 = FUN_06036aae(handle, 0x0401);
    *(u32 *)0x060A4B88 = FUN_06036b54(handle, 0x00050000U, 0x0401, 16);
    FUN_06006706(handle);

    handle = FUN_06036e8c((const void *)0x060A8ED8, 0);
    addr = 0x00050000U + size;
    FUN_06036a86(handle, addr);
    *(u32 *)0x060A4B3C = FUN_06036aae(handle, 0x0601);
    *(u32 *)0x060A4B8C = FUN_06036b54(handle, addr, 0x0601, 18);
    FUN_06006706(handle);

    handle = FUN_06036e8c((const void *)0x060A8EE4, 0);
    size = FUN_06036a86(handle, 0x00068000U);
    *(u32 *)0x060A4B40 = FUN_06036aae(handle, 0x0401);
    *(u32 *)0x060A4B90 = FUN_06036b54(handle, 0x00068000U, 0x0401, 1);
    FUN_06006706(handle);

    handle = FUN_06036e8c((const void *)0x060A8EF0, 0);
    addr = 0x00068000U + size;
    FUN_06036a86(handle, addr);
    *(u32 *)0x060A4B44 = FUN_06036aae(handle, 0x0601);
    *(u32 *)0x060A4B94 = FUN_06036b54(handle, addr, 0x0601, 3);
    FUN_06006706(handle);

    *(u32 *)0x060A4B98 = FUN_06036e8c((const void *)0x060A8EFC, 0);
    *(u32 *)0x060A4B9C = FUN_06036e8c((const void *)0x060A8F08, 0);
    *(u32 *)0x060A4BA0 = FUN_06036e8c((const void *)0x060A8F14, 0);
    *(u32 *)0x060A4BA4 = FUN_06036e8c((const void *)0x060A8F20, 0);
    *(u32 *)0x060A4BA8 = FUN_06036e8c((const void *)0x060A8F2C, 0);
    *(u32 *)0x060A4BAC = FUN_06036e8c((const void *)0x060A8F38, 0);
    *(u32 *)0x060A4BB0 = FUN_06036e8c((const void *)0x060A8F44, 0);
    *(u32 *)0x060A4BB4 = FUN_06036e8c((const void *)0x060A8F50, 0);
    *(u32 *)0x060A4BB8 = FUN_06036e8c((const void *)0x060A8F5C, 0);
    *(u32 *)0x060A4BBC = FUN_06036e8c((const void *)0x060A8F68, 0);
    *(u32 *)0x060A4BC0 = FUN_06036e8c((const void *)0x060A8F74, 0);
    *(u32 *)0x060A4BC4 = FUN_06036e8c((const void *)0x060A8F80, 0);
    *(u32 *)0x060A4BC8 = FUN_06036e8c((const void *)0x060A8F8C, 0);
    *(u32 *)0x060A4BCC = FUN_06036e8c((const void *)0x060A8F98, 0);
    *(u32 *)0x060A4BD0 = FUN_06036e8c((const void *)0x060A8FA4, 0);
    *(u32 *)0x060A4BD4 = FUN_06036e8c((const void *)0x060A8FB0, 1);
}

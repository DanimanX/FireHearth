/* Translation unit tu_06036c48 (0x06036C48..0x06036FFC, 948 bytes) */
#include "sh2.h"

extern u32 FUN_06036a86(u32 handle, u32 vram_off);
extern u32 FUN_06036aae(u32 handle, s32 pal_off);
extern u32 FUN_06036b54(u32 handle, u32 vram_off, s32 pal_off, s32 count);
extern void mkr_free(u32 handle);
extern u32 gfs_name_to_id(const void *a);
extern u32 gfs_open(u32 a);
extern void FUN_060b4ae8(u32 a, u32 *p0, u32 *p1, u32 *p2);
extern void gfs_close(u32 a);
extern u32 mkr_malloc(u32 size, s32 bucket);
extern void FUN_06042e00(const void *msg);
extern void FUN_06042e04(void);
extern void gfs_load(u32 a, u32 b, u32 c, u32 d);

u32 FUN_06036e8c(const void *a, s32 b);

/* @func 0x06036C48 DECOMPILED */
void FUN_06036c48(void)
{
    u32 handle;
    u32 size;
    u32 addr;

    handle = FUN_06036e8c((const void *)0x060A8EAC, 0);
    FUN_06036a86(handle, 0x00020000U);
    FUN_06036aae(handle, 0x0200);
    FUN_06036b54(handle, 0x00020000U, 0x0200, 16);
    mkr_free(handle);

    handle = FUN_06036e8c((const void *)0x060A8EB4, 0);
    size = FUN_06036a86(handle, 0x00038000U);
    FUN_06036aae(handle, 0x0400);
    FUN_06036b54(handle, 0x00038000U, 0x0400, 1);
    mkr_free(handle);

    handle = FUN_06036e8c((const void *)0x060A8EC0, 0);
    addr = 0x00038000U + size;
    FUN_06036a86(handle, addr);
    FUN_06036aae(handle, 0x0600);
    FUN_06036b54(handle, addr, 0x0600, 3);
    mkr_free(handle);

    handle = FUN_06036e8c((const void *)0x060A8ECC, 0);
    size = FUN_06036a86(handle, 0x00050000U);
    *(u32 *)0x060A4B38 = FUN_06036aae(handle, 0x0401);
    *(u32 *)0x060A4B88 = FUN_06036b54(handle, 0x00050000U, 0x0401, 16);
    mkr_free(handle);

    handle = FUN_06036e8c((const void *)0x060A8ED8, 0);
    addr = 0x00050000U + size;
    FUN_06036a86(handle, addr);
    *(u32 *)0x060A4B3C = FUN_06036aae(handle, 0x0601);
    *(u32 *)0x060A4B8C = FUN_06036b54(handle, addr, 0x0601, 18);
    mkr_free(handle);

    handle = FUN_06036e8c((const void *)0x060A8EE4, 0);
    size = FUN_06036a86(handle, 0x00068000U);
    *(u32 *)0x060A4B40 = FUN_06036aae(handle, 0x0401);
    *(u32 *)0x060A4B90 = FUN_06036b54(handle, 0x00068000U, 0x0401, 1);
    mkr_free(handle);

    handle = FUN_06036e8c((const void *)0x060A8EF0, 0);
    addr = 0x00068000U + size;
    FUN_06036a86(handle, addr);
    *(u32 *)0x060A4B44 = FUN_06036aae(handle, 0x0601);
    *(u32 *)0x060A4B94 = FUN_06036b54(handle, addr, 0x0601, 3);
    mkr_free(handle);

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

/* @func 0x06036E8C DECOMPILED */
u32 FUN_06036e8c(const void *a, s32 b)
{
    u32 r13;
    u32 r14;
    u32 l0;
    u32 l4;
    u32 l8;
    u32 size;

    r13 = gfs_name_to_id(a);
    r14 = gfs_open(r13);

    FUN_060b4ae8(r14, &l0, &l4, &l8);

    size = (u32)(l0 * (u32)(l4 - 1u)) + l8;

    gfs_close(r14);

    r14 = mkr_malloc(size, b);
    if (r14 == 0u) {
        FUN_06042e00((const void *)0x060A8FBC);
        FUN_06042e04();
    }

    gfs_load(r13, 0, r14, 0xFFFFFFFFu);
    return r14;
}

typedef void (*fn_06036f2a)(void);
#define JT_06074650 ((fn_06036f2a *)0x06074650u)

/* @func 0x06036F2A DECOMPILED */
void FUN_06036f2a(void)
{
    (*(u16 *)0x060A4BDC)--;
    JT_06074650[*(u32 *)0x060A4B30]();
}

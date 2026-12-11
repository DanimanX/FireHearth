/* Translation unit tu_0600ebb8 (0x0600EBB8..0x0600F802) */
#include "sh2.h"

#define G_0609AAFC (*(u8 *)0x0609AAFC)
#define G_0609AAFD (*(u8 *)0x0609AAFD)
#define G_0609AAFE (*(u8 *)0x0609AAFE)
#define G_0609AAFF (*(u8 *)0x0609AAFF)
#define G_0609AB00 (*(u8 *)0x0609AB00)
#define G_0609AB01 (*(u8 *)0x0609AB01)
#define G_0609AB02 (*(u8 *)0x0609AB02)
#define G_0609AB03 (*(u8 *)0x0609AB03)
#define G_0609AB04 (*(u8 *)0x0609AB04)
#define G_0609AB05 (*(u8 *)0x0609AB05)
#define G_0609AB06 (*(u8 *)0x0609AB06)
#define G_0609AB07 (*(u8 *)0x0609AB07)
#define G_0609AB08 (*(u8 *)0x0609AB08)
#define G_0609AB09 (*(u8 *)0x0609AB09)
#define G_0609AB0A (*(u8 *)0x0609AB0A)
#define G_0609AB0B (*(u8 *)0x0609AB0B)
#define G_0609AB0C (*(u8 *)0x0609AB0C)
#define G_0609AB98 (*(u8 *)0x0609AB98)
#define G_0609AB0E (*(u16 *)0x0609AB0E)
#define G_0609AB10 (*(u16 *)0x0609AB10)

extern void FUN_06055fbc(void *dst, u32 val, u32 count);
extern void FUN_0600b424(void *dst, void *src);

/* @func 0x0600EBB8 DECOMPILED */
void FUN_0600ebb8(void)
{
    u8 *base = (u8 *)0x0609AB14;

    G_0609AAFC = 0;
    G_0609AAFD = 0;
    G_0609AAFE = 0;
    G_0609AAFF = 0;
    G_0609AB00 = 0;
    G_0609AB01 = 0;
    G_0609AB02 = 0;
    G_0609AB03 = 0;
    G_0609AB04 = 0;
    G_0609AB05 = 0;
    G_0609AB06 = 0;
    G_0609AB07 = 0;
    G_0609AB08 = 0;
    G_0609AB09 = 0;
    G_0609AB0A = 0;
    G_0609AB0B = 0;
    G_0609AB0C = 0;
    G_0609AB98 = 0;
    G_0609AB0E = 0;
    G_0609AB10 = 0;

    FUN_06055fbc(base, 0, 36);
    FUN_06055fbc(base + 36, 0, 36);
    FUN_06055fbc(base + 72, 0, 36);
}

/* @func 0x0600EC38 DECOMPILED */
void FUN_0600ec38(void)
{
    u32 *slot0;
    u32 *slot1;
    u32 *slot2;
    u8 *dst0;
    u8 *dst1;
    u8 *dst2;

    if (*(u16 *)0x060BFBCC) {
        FUN_06055fbc((u8 *)0x060A4840, 0, 20);
        FUN_06055fbc((u8 *)0x060A4854, 0, 6);
    }

    *(u32 *)0x060A485C = 0;
    *(u8 *)0x060A4860 = 0;
    *(u8 *)0x060A4861 = 0;
    *(u8 *)0x060A4862 = 0;
    *(u8 *)0x060A4863 = 0;
    *(u8 *)0x060A4864 = 0;
    *(u8 *)0x060A4865 = 0;
    *(u8 *)0x060A4866 = 0;
    *(u8 *)0x060A48C0 = 0;

    slot0 = (u32 *)0x060A481C;
    slot1 = slot0 + 1;
    slot2 = slot0 + 2;
    dst0 = (u8 *)0x060A486C;
    dst1 = dst0 + 28;
    dst2 = dst0 + 56;

    FUN_0600b424(dst0, (u8 *)(*slot0) + 28);
    FUN_0600b424(dst1, (u8 *)(*slot1) + 28);
    FUN_0600b424(dst2, (u8 *)(*slot2) + 28);

    dst0[24] = ((u8 *)(*slot0))[25];
    dst1[24] = ((u8 *)(*slot1))[25];
    dst2[24] = ((u8 *)(*slot2))[25];

    G_0609AB00 = 0;
    G_0609AB01 = 0;
    G_0609AB02 = 0;
    G_0609AB03 = 0;
    G_0609AB06 = 0;
    G_0609AB07 = 0;
    G_0609AB08 = 0;

    if (!G_0609AB98) {
        G_0609AB09 = 0;
        G_0609AB0A = 0;
    }

    G_0609AB0E = 0;
    G_0609AB10 = 0;
}

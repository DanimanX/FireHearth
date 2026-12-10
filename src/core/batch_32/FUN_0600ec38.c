/* ROM 0x0600EC38 */
// @func 0x0600EC38 DECOMPILED
#include "sh2.h"

#define G_060BFBCC (*(u16 *)0x060BFBCC)
#define G_060A4840 ((u8 *)0x060A4840)
#define G_060A4854 ((u8 *)0x060A4854)
#define G_060A485C ((u32 *)0x060A485C)
#define G_060A4860 ((u8 *)0x060A4860)
#define G_060A4861 ((u8 *)0x060A4861)
#define G_060A4862 ((u8 *)0x060A4862)
#define G_060A4863 ((u8 *)0x060A4863)
#define G_060A4864 ((u8 *)0x060A4864)
#define G_060A4865 ((u8 *)0x060A4865)
#define G_060A4866 ((u8 *)0x060A4866)
#define G_060A48C0 ((u8 *)0x060A48C0)
#define G_060A481C ((u32 *)0x060A481C)
#define G_060A486C ((u32 *)0x060A486C)
#define G_0609AB00 ((u8 *)0x0609AB00)
#define G_0609AB01 ((u8 *)0x0609AB01)
#define G_0609AB02 ((u8 *)0x0609AB02)
#define G_0609AB03 ((u8 *)0x0609AB03)
#define G_0609AB06 ((u8 *)0x0609AB06)
#define G_0609AB07 ((u8 *)0x0609AB07)
#define G_0609AB08 ((u8 *)0x0609AB08)
#define G_0609AB09 ((u8 *)0x0609AB09)
#define G_0609AB0A ((u8 *)0x0609AB0A)
#define G_0609AB98 (*(u8 *)0x0609AB98)
#define G_0609AB0E ((u16 *)0x0609AB0E)
#define G_0609AB10 ((u16 *)0x0609AB10)

extern void FUN_06055fbc(u8 *dst, u32 val, u32 count);
extern void FUN_0600b424(u8 *dst, u8 *src, u32 count);

void FUN_0600ec38(void)
{
    u32 *slot0;
    u32 *slot1;
    u32 *slot2;
    u32 *dest_base;
    u32 *src_base;
    u32 *src_ptr;
    u8 byte_val;

    if (G_060BFBCC) {
        FUN_06055fbc(G_060A4840, 0, 20);
        FUN_06055fbc(G_060A4854, 0, 6);
    }

    *G_060A485C = 0;
    *G_060A4860 = 0;
    *G_060A4861 = 0;
    *G_060A4862 = 0;
    *G_060A4863 = 0;
    *G_060A4864 = 0;
    *G_060A4865 = 0;
    *G_060A4866 = 0;
    *G_060A48C0 = 0;

    slot0 = G_060A481C;
    slot1 = slot0 + 1;
    slot2 = slot0 + 2;
    dest_base = G_060A486C;
    src_base = dest_base + 20;

    FUN_0600b424((u8 *)dest_base, (u8 *)*slot0, 28);
    FUN_0600b424((u8 *)(dest_base + 4), (u8 *)*slot1, 28);
    FUN_0600b424((u8 *)(dest_base + 8), (u8 *)*slot2, 28);

    byte_val = src_base[25];
    dest_base[24] = byte_val;

    byte_val = src_base[25];
    dest_base[28] = byte_val;

    byte_val = src_base[25];
    dest_base[32] = byte_val;

    *G_0609AB00 = 0;
    *G_0609AB01 = 0;
    *G_0609AB02 = 0;
    *G_0609AB03 = 0;
    *G_0609AB06 = 0;
    *G_0609AB07 = 0;
    *G_0609AB08 = 0;

    if (!G_0609AB98) {
        *G_0609AB09 = 0;
        *G_0609AB0A = 0;
    }

    *G_0609AB0E = 0;
    *G_0609AB10 = 0;
}

/* Translation unit tu_0603992c (0x0603992C..0x06039C08, 732 bytes) */
#include "sh2.h"

extern void FUN_060af756(s16 slot, s16 mode, u16 attr, s16 w, s16 h, u8 *data);

#define G_SLOT_CUR    (*(u16 *)0x060A1432)
#define G_060A4CC8    (*(u16 *)0x060A4CC8)
#define G_060A4CCA    (*(u16 *)0x060A4CCA)
#define G_060A4CCC    (*(u16 *)0x060A4CCC)
#define G_060A4CCE    (*(u16 *)0x060A4CCE)
#define G_060A4CD4    (*(u8 **)0x060A4CD4)
#define G_060A4CD8    (*(u8 **)0x060A4CD8)
#define G_060A4CDC    (*(u8 **)0x060A4CDC)
#define G_060A4CE0    (*(u8 **)0x060A4CE0)

#define TBL_060747CC  ((s8 *)0x060747CC)
#define TBL_060747DA  ((s8 *)0x060747DA)
#define TBL_0607480C  ((s8 *)0x0607480C)
#define TBL_06074810  ((s8 *)0x06074810)

/* @func 0x0603992C DECOMPILED */
void FUN_0603992c(void)
{
    u16 i;
    u8 *base;
    u8 *entry;
    u8 *data;

    G_060A4CC8 = G_SLOT_CUR;
    i = 0;
    while (TBL_060747CC[i] != -1) {
        base = G_060A4CD8;
        entry = base + ((*(u32 *)(base + (u32)i * 4) >> 2) << 2);
        data = entry + 16;
        data += (u32)(*(u16 *)(entry + 2)) * 2;
        FUN_060af756((s16)(G_060A4CC8 + i),
                     0,
                     (u16)((((TBL_060747CC[i] & 0x3F) << 4) & 0x03F0) | 0x5000),
                     *(s16 *)(entry + 4),
                     *(s16 *)(entry + 6),
                     data);
        i++;
        G_SLOT_CUR++;
    }
    G_060A4CCC = i;
}

/* @func 0x060399B8 DECOMPILED */
void FUN_060399b8(void)
{
    u16 i;
    u8 *base;
    u8 *entry;
    u8 *data;

    G_060A4CCA = G_SLOT_CUR;
    i = 0;
    while (TBL_060747DA[i] != -1) {
        base = G_060A4CD4;
        entry = base + ((*(u32 *)(base + (u32)i * 4) >> 2) << 2);
        data = entry + 16;
        data += (u32)(*(u16 *)(entry + 2)) * 2;
        FUN_060af756((s16)(G_060A4CCA + i),
                     0,
                     (u16)((((TBL_060747DA[i] & 0x3F) << 4) & 0x03F0) | 0x5000),
                     *(s16 *)(entry + 4),
                     *(s16 *)(entry + 6),
                     data);
        i++;
        G_SLOT_CUR++;
    }
    G_060A4CCE = i;
}

/* @func 0x06039A44 DECOMPILED */
void FUN_06039a44(void)
{
    u16 i;
    u16 start;
    u8 *base;
    u8 *entry;
    u8 *data;

    i = 0;
    start = G_SLOT_CUR;
    goto check;
loop:
    base = G_060A4CE0;
    entry = base + ((*(u32 *)(base + (u32)i * 4) >> 2) << 2);
    data = entry + 16;
    data += (u32)(*(u16 *)(entry + 2)) * 2;
    FUN_060af756((s16)(start + i),
                 32,
                 (u16)((((TBL_0607480C[i] & 0x3F) << 4) & 0x03F0) | 0x5000),
                 *(s16 *)(entry + 4),
                 *(s16 *)(entry + 6),
                 data);
    i++;
    G_SLOT_CUR++;
check:
    if (TBL_0607480C[i] != -1) {
        goto loop;
    }
    G_060A4CCE += i;
}

/* @func 0x06039B08 DECOMPILED */
void FUN_06039b08(void)
{
    u16 i;
    u8 *base;
    u8 *entry;
    u8 *data;

    G_060A4CCA = G_SLOT_CUR;
    for (i = 0; i < 14; i++) {
        base = G_060A4CDC;
        entry = base + ((*(u32 *)(base + (u32)i * 4) >> 2) << 2);
        data = entry + 16;
        data += (u32)(*(u16 *)(entry + 2)) * 2;
        FUN_060af756((s16)(G_060A4CCA + i),
                     0,
                     (u16)((((TBL_06074810[i] & 0x3F) << 4) & 0x03F0) | 0x5000),
                     *(s16 *)(entry + 4),
                     *(s16 *)(entry + 6),
                     data);
        G_SLOT_CUR++;
    }
    G_060A4CCE = i;
}

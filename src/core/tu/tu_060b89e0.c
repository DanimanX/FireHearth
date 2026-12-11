/* Translation unit tu_060b89e0 (0x060B89E0..0x060B8BE4) */
#include "sh2.h"

extern s32 FUN_060b7c68(u32 error_code);
extern s32 FUN_060b818c(u32 *arg);
extern s32 FUN_060b8664(u32 *arg);

#define G_060B8A20 (*(u16 *)0x060B8A20)
#define G_060B8A22 (*(u16 *)0x060B8A22)
#define G_060B8AA4 (*(u16 *)0x060B8AA4)
#define G_060B8AA6 (*(u16 *)0x060B8AA6)
#define G_060B8B16 (*(u16 *)0x060B8B16)
#define G_060B8B18 (*(u16 *)0x060B8B18)
#define G_060B8B1A (*(u16 *)0x060B8B1A)
#define G_060B8B1C (*(u16 *)0x060B8B1C)
#define G_060B8B1E (*(u16 *)0x060B8B1E)
#define G_060B8B20 (*(u16 *)0x060B8B20)
#define G_060B8B22 (*(u16 *)0x060B8B22)
#define G_060B8B24 (*(u32 *)0x060B8B24)

#define G_TBL_FLAGS ((volatile u32 *)0x060C567C)
#define G_FLAG_MASK (*(volatile u32 *)0x060C556C)
#define G_TBL_RECS  ((volatile u32 *)0x060C4758)

/* ROM 0x060B89E0 */
// @func 0x060B89E0 DECOMPILED
s32 FUN_060b89e0(u32 *param5, u32 **param4)
{
    u32 *source_struct;
    u32 *dest_struct;
    u32 *dest_sub;
    u32 *source_sub;
    u32 *source_data;
    u32 *dest_data;
    u32 *high_work_ram;
    s32 (*error_handler)(u32);
    s32 result;

    error_handler = (s32 (*)(u32))0x060B7C68;

    source_struct = *param4;
    source_data = (u32 *)*(u32 *)((u32)source_struct + G_060B8A20);
    source_sub = source_struct + 52;

    dest_struct = (u32 *)*param5;
    dest_data = (u32 *)*(u32 *)((u32)dest_struct + G_060B8A20);
    dest_sub = dest_struct + 52;

    if (*(u32 *)((u32)dest_sub + 4) == 0) {
        error_handler(G_060B8A22);
        return -1;
    }

    dest_sub = dest_sub + 104;

    FUN_060b818c(param5);
    FUN_060b8664(param5);

    if (*(u32 *)((u32)dest_sub + 108) != 0) {
        return -1;
    }

    if (*(u32 *)((u32)source_sub + 28) != *(u32 *)((u32)dest_sub + 28)) {
        error_handler(G_060B8AA4);
        return -1;
    }

    if (*(u32 *)((u32)source_sub + 32) != *(u32 *)((u32)dest_sub + 32)) {
        error_handler(G_060B8AA4);
        return -1;
    }

    if (*(u32 *)((u32)source_sub + 36) != *(u32 *)((u32)dest_sub + 36)) {
        error_handler(G_060B8AA4);
        return -1;
    }

    if (*(u8 *)((u32)source_data + 37) != *(u8 *)((u32)dest_data + 37)) {
        error_handler(G_060B8AA4);
        return -1;
    }

    if (*(u8 *)((u32)source_data + 38) != *(u8 *)((u32)dest_data + 38)) {
        error_handler(G_060B8AA4);
        return -1;
    }

    if (*(u32 *)((u32)source_sub + 124) != *(u32 *)((u32)dest_sub + 124)) {
        error_handler(G_060B8AA4);
        return -1;
    }

    if (*(u32 *)((u32)source_data + 56) != *(u32 *)((u32)dest_data + 56)) {
        error_handler(G_060B8AA6);
        return -1;
    }

    *(u32 *)((u32)dest_sub + 40) = *(u32 *)((u32)source_sub + 40);
    *(u32 *)((u32)dest_sub + 44) = *(u32 *)((u32)source_sub + 44);
    *(u32 *)((u32)dest_sub + 120) = *(u32 *)((u32)source_sub + 120);
    *(u32 *)((u32)dest_sub + G_060B8B16) = *(u32 *)((u32)source_sub + G_060B8B16);
    *(u32 *)((u32)dest_sub + G_060B8B18) = *(u32 *)((u32)source_sub + G_060B8B18);
    *(u32 *)((u32)dest_sub + G_060B8B1A) = *(u32 *)((u32)dest_sub + G_060B8B16);

    high_work_ram = (u32 *)G_060B8B24;
    *(u32 *)((u32)dest_sub + G_060B8B1C) = *high_work_ram;

    *(u32 *)((u32)dest_sub + G_060B8B1E) = *(u32 *)((u32)source_sub + G_060B8B1E);
    *(u32 *)((u32)dest_sub + G_060B8B20) = *(u32 *)((u32)source_sub + G_060B8B20);
    *(u32 *)((u32)dest_sub + G_060B8B22) = *(u32 *)((u32)source_sub + G_060B8B22);
    *(u32 *)((u32)dest_sub + 4) = 4;

    return 0;
}

/* ROM 0x060B8BAE */
// @func 0x060B8BAE DECOMPILED
/* Per-entry flag table (0x060C567C) tested against one mask word
 * (0x060C556C); when the flag is set the routine returns the address of
 * record `a` of the table at 0x060C4758, otherwise NULL.
 *   and r1,r3 ; tst r3,r3 ; bt -> mov #0,r0
 * Pool: 0x060B8BD8 -> 0x060C567C, 0x060B8BDC -> 0x060C556C,
 *       0x060B8BE0 -> 0x060C4758. */
u32 FUN_060b8bae(u32 a)
{
    u32 flags = G_TBL_FLAGS[a] & G_FLAG_MASK;

    if (flags == 0)
        return 0;
    return (u32)&G_TBL_RECS[a];
}

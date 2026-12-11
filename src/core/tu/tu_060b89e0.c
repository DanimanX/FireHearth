/* Translation unit tu_060b89e0 (0x060B89E0..0x060B8BE4) */
#include "sh2.h"

extern s32 FUN_060b7c68(u32 error_code);
extern s32 FUN_060b818c(u32 *arg);
extern s32 FUN_060b8664(u32 *arg);

#define G_060C4754 (*(u32 *)0x060C4754)

#define G_TBL_FLAGS ((u32 *)0x060C567C)
#define G_FLAG_MASK (*(u32 *)0x060C556C)
#define G_TBL_RECS  ((u32 *)0x060C4758)

typedef struct {
    u8 pad0[0x25];
    u8 f25;
    u8 f26;
    u8 pad27[0x11];
    u32 f38;
} SData_060b89e0;

typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x64];
    u32 f6c;
    u8 pad70[0x08];
    u32 f78;
    u32 f7c;
    u32 f80;
    u32 f84;
    u32 f88;
    u32 f8c;
    u32 f90;
    u32 f94;
    u32 f98;
    u8 pad9c[0x44];
    u32 fe0;
} SSub_060b89e0;

typedef struct {
    u8 pad0[0x1c];
    u32 f1c;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2c;
    u32 f30;
    SSub_060b89e0 sub;
    u8 pad118[0x28];
    SData_060b89e0 *data;
} SOuter_060b89e0;

/* ROM 0x060B89E0 */
// @func 0x060B89E0 DECOMPILED
s32 FUN_060b89e0(SOuter_060b89e0 **arg1, SOuter_060b89e0 **arg2)
{
    SOuter_060b89e0 *source_struct;
    SOuter_060b89e0 *dest_struct;
    SSub_060b89e0 *dest_sub;
    SSub_060b89e0 *source_sub;
    SData_060b89e0 *source_data;
    SData_060b89e0 *dest_data;
    s32 (*error_handler)(u32);

    error_handler = FUN_060b7c68;

    source_struct = *arg1;
    source_data = source_struct->data;
    source_sub = &source_struct->sub;

    dest_struct = *arg2;
    dest_data = dest_struct->data;
    dest_sub = &dest_struct->sub;

    if (dest_sub->f04 != 0) {
        error_handler(0x0601);
        return -1;
    }

    FUN_060b818c((u32 *)arg2);
    if (FUN_060b8664((u32 *)arg2) != 0) {
        return -1;
    }

    if (dest_sub->f6c == 0) {
        return -1;
    }

    if (source_struct->f1c != dest_struct->f1c ||
        source_struct->f20 != dest_struct->f20 ||
        source_struct->f24 != dest_struct->f24 ||
        (u32)source_data->f25 != (u32)dest_data->f25 ||
        (u32)source_data->f26 != (u32)dest_data->f26 ||
        source_sub->f7c != dest_sub->f7c) {
        error_handler(0x0602);
        return -1;
    }

    if (source_data->f38 != dest_data->f38) {
        error_handler(0x0603);
        return -1;
    }

    dest_struct->f28 = source_struct->f28;
    dest_struct->f2c = source_struct->f2c;
    dest_sub->f78 = source_sub->f78;
    dest_sub->f88 = source_sub->f88;
    dest_sub->f90 = source_sub->f90;
    dest_sub->f8c = dest_sub->f88;
    dest_sub->fe0 = G_060C4754;
    dest_sub->f80 = source_sub->f80;
    dest_sub->f94 = source_sub->f94;
    dest_sub->f98 = source_sub->f98;
    dest_sub->f04 = 4;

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
    if ((G_TBL_FLAGS[a] & G_FLAG_MASK) != 0)
        return (u32)&G_TBL_RECS[a];
    return 0;
}

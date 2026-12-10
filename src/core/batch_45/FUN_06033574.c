/* ROM 0x06033574 */
// @func 0x06033574 DECOMPILED
#include "sh2.h"

extern s32 FUN_06006810(const char *, u32);
extern void FUN_06042e00(const char *);
extern void FUN_06042e04(void);
extern void FUN_06007ac8(s32, s32, u32);
extern void FUN_060af756(s32, s32, s32, s32, s32, u32);

typedef void (*sys_chg_imask_fn)(s32, u32);

void FUN_06033574(void)
{
    volatile u16 *step_ptr;
    volatile u32 *log_buf;
    volatile u8 *log_idx;
    const s8 *tbl;
    u32 base;
    u16 i;
    u16 sel;
    u32 off;
    u8 *entry;
    u8 *pal_ptr;
    u32 data_ptr;
    s32 pal_code;

    base = 0x00290000U;
    step_ptr = (volatile u16 *)0x06074430;
    log_buf = (volatile u32 *)0x060A6CE8;
    log_idx = (volatile u8 *)0x0607AF8C;

    *step_ptr = 0x042D;
    log_buf[(*log_idx)++] = 0x0002042DU;

    *step_ptr = 0x042E;
    log_buf[(*log_idx)++] = 0x0002042EU;

    *step_ptr = 0x042F;
    log_buf[(*log_idx)++] = 0x0002042FU;

    *step_ptr = 0x0430;
    log_buf[(*log_idx)++] = 0x00020430U;

    log_buf[(*log_idx)++] = 0x00020431U;

    (*(sys_chg_imask_fn *)0x06000344)(-1, 0x0103U);
    if (FUN_06006810((const char *)0x060A8B9C, base) < 1) {
        log_buf[(*log_idx)++] = 0x00020435U;
        FUN_06042e00((const char *)0x060A8B64);
        FUN_06042e04();
    }
    (*(sys_chg_imask_fn *)0x06000344)(-260, 0U);

    log_buf[(*log_idx)++] = 0x0002043CU;

    tbl = (const s8 *)0x060743C8;
    i = 0;
    while (tbl[i] != -1) {
        off = (*(u32 *)(base + ((u32)i << 2))) & ~3U;
        entry = (u8 *)(base + off);
        pal_ptr = entry + 16;

        if (i == 0) {
            FUN_06007ac8(0, 0x0100, (u32)pal_ptr);
        } else if (i == 1) {
            FUN_06007ac8(0x0100, 0x0100, (u32)pal_ptr);
        } else if (i == 9) {
            FUN_06007ac8(0x0300, 0x0100, (u32)pal_ptr);
        }

        data_ptr = (u32)pal_ptr + ((u32)(*(u16 *)(entry + 2)) << 1);
        pal_code = ((((s32)tbl[i] & 0x3F) << 4) & 0x03F0) | 0x5000;
        FUN_060af756((s32)i,
                     32,
                     pal_code,
                     (s32)(*(s16 *)(entry + 4)),
                     (s32)(*(s16 *)(entry + 6)),
                     data_ptr);

        (*(volatile u16 *)0x060A1432)++;
        i++;
    }

    log_buf[(*log_idx)++] = 0x00020453U;

    (*(sys_chg_imask_fn *)0x06000344)(-1, 0x0103U);
    if (FUN_06006810((const char *)0x060A8BA8, base) < 1) {
        log_buf[(*log_idx)++] = 0x00020456U;
        FUN_06042e00((const char *)0x060A8B64);
        FUN_06042e04();
    }
    (*(sys_chg_imask_fn *)0x06000344)(-260, 0U);

    log_buf[(*log_idx)++] = 0x0002045DU;

    sel = (u16)(*(volatile u16 *)0x060A1418 & 15);
    if (sel > 15) {
        sel = 0;
    }

    off = (*(u32 *)(base + ((u32)sel << 2))) & ~3U;
    entry = (u8 *)(base + off);
    pal_ptr = entry + 16;
    data_ptr = (u32)pal_ptr + ((u32)(*(u16 *)(entry + 2)) << 1);

    FUN_060af756((s32)i,
                 32,
                 0x5200,
                 (s32)(*(s16 *)(entry + 4)),
                 (s32)(*(s16 *)(entry + 6)),
                 data_ptr);
    FUN_06007ac8(0x0200, 0x0100, (u32)pal_ptr);

    if (*(volatile s8 *)0x060A49C7 > 0) {
        *(volatile u16 *)0x060A49CC = 0;
    } else {
        *(volatile u16 *)0x060A49CC = 1;
    }

    log_buf[(*log_idx)++] = 0x0002046FU;

    *step_ptr = 0x0470;
    log_buf[(*log_idx)++] = 0x00020470U;

    *step_ptr = 0x0471;
    log_buf[(*log_idx)++] = 0x00020471U;

    *step_ptr = 0x0472;
    log_buf[(*log_idx)++] = 0x00020472U;

    *step_ptr = 0x0473;
    log_buf[(*log_idx)++] = 0x00020473U;
}

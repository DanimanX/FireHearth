/* ROM 0x060338A8 */
// @func 0x060338A8 DECOMPILED
#include "sh2.h"

extern void FUN_060af91c(s32);
extern s32 FUN_06006810(const char *, u32);
extern void FUN_06042e00(const char *);
extern void FUN_06042e04(void);
extern void FUN_060af756(s32, s32, s32, s32, s32, u32);
extern void FUN_06007ac8(s32, s32, u32);

typedef void (*sys_chg_imask_fn)(s32, u32);

void FUN_060338a8(void)
{
    volatile u16 *step_ptr;
    volatile u32 *log_buf;
    volatile u8 *log_idx;
    volatile u16 *tex_cnt;
    const s8 *tbl;
    u16 i;
    u32 base;
    u32 off;
    u8 *entry;
    u8 *pal_ptr;
    u32 data_ptr;
    s32 pal_code;

    base = 0x00290000U;
    step_ptr = (volatile u16 *)0x06074430;
    log_buf = (volatile u32 *)0x060A6CE8;
    log_idx = (volatile u8 *)0x0607AF8C;

    *step_ptr = 0x0484;
    log_buf[(*log_idx)++] = 0x00020484U;

    *step_ptr = 0x0485;
    log_buf[(*log_idx)++] = 0x00020485U;

    *step_ptr = 0x0486;
    log_buf[(*log_idx)++] = 0x00020486U;

    *step_ptr = 0x0487;
    log_buf[(*log_idx)++] = 0x00020487U;

    log_buf[(*log_idx)++] = 0x00020488U;
    FUN_060af91c(13);

    (*(sys_chg_imask_fn *)0x06000344)(-1, 0x0103U);
    if (FUN_06006810((const char *)0x060A8BB8, base) < 1) {
        FUN_06042e00((const char *)0x060A8B64);
        FUN_06042e04();
    }
    (*(sys_chg_imask_fn *)0x06000344)(-260, 0U);

    tbl = (const s8 *)0x060743FB;
    tex_cnt = (volatile u16 *)0x060A1432;
    *(volatile u16 *)0x060A49C0 = *tex_cnt;

    i = 0;
    while (tbl[i] != -1) {
        off = (*(u32 *)(base + ((u32)i << 2))) & ~3U;
        entry = (u8 *)(base + off);
        pal_ptr = entry + 16;
        data_ptr = (u32)pal_ptr + ((u32)(*(u16 *)(entry + 2)) << 1);
        pal_code = ((((s32)tbl[i] & 0x3F) << 4) & 0x03F0) | 0x5000;

        FUN_060af756((s32)(*(volatile s16 *)0x060A49C0) + (s32)i,
                     32,
                     pal_code,
                     (s32)(*(s16 *)(entry + 4)),
                     (s32)(*(s16 *)(entry + 6)),
                     data_ptr);

        if (i == 0) {
            FUN_06007ac8(0x0300, 0x0100, (u32)pal_ptr);
        }

        (*tex_cnt)++;
        i++;
    }

    *(volatile u16 *)0x060A49EC = 0;
    log_buf[(*log_idx)++] = 0x000204A7U;

    *step_ptr = 0x04A8;
    log_buf[(*log_idx)++] = 0x000204A8U;

    *step_ptr = 0x04A9;
    log_buf[(*log_idx)++] = 0x000204A9U;

    *step_ptr = 0x04AA;
    log_buf[(*log_idx)++] = 0x000204AAU;

    *step_ptr = 0x04AB;
    log_buf[(*log_idx)++] = 0x000204ABU;
}

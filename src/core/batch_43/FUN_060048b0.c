/* ROM 0x060048B0 */
// @func 0x060048B0 DECOMPILED
#include "sh2.h"

extern u32 get_sr(void);
extern void set_sr(u32 sr);

typedef void (*scu_mask_fn)(s32 and_mask, s32 or_mask);
typedef void (*scu_set_int_fn)(s32 vec, u32 handler);

static void trace_log(u32 code)
{
    u32 *trace_buf;
    u8 *trace_idx;
    u8 idx;

    trace_buf = (u32 *)0x060A6CE8;
    trace_idx = (u8 *)0x0607AF8C;
    idx = *trace_idx;
    *trace_idx = (u8)(idx + 1);
    trace_buf[idx] = code;
}

void FUN_060048b0(void)
{
    s32 *depth_ptr;
    s32 depth;
    u32 *entry;
    scu_mask_fn chg_scu_im;
    scu_set_int_fn set_scu_int;

    trace_log(0x00010170U);
    set_sr((get_sr() & 0xFFFFFF0FU) | 0x000000F0U);
    trace_log(0x00010172U);

    chg_scu_im = *(scu_mask_fn *)0x06000344;
    chg_scu_im(-1, 0x0103);

    trace_log(0x00010174U);
    trace_log(0x00010176U);

    depth_ptr = (s32 *)0x06056A4C;
    depth = *depth_ptr - 1;
    *depth_ptr = depth;
    entry = (u32 *)(0x06083ED4U + ((u32)depth << 3));

    trace_log(0x00010178U);

    if (entry[0] != 0) {
        trace_log(0x0001017BU);
        set_scu_int = *(scu_set_int_fn *)0x06000300;
        set_scu_int(64, entry[0]);
        trace_log(0x0001017DU);
    }

    if (entry[1] != 0) {
        trace_log(0x00010181U);
        set_scu_int = *(scu_set_int_fn *)0x06000300;
        set_scu_int(65, entry[1]);
        trace_log(0x00010183U);
    }

    trace_log(0x00010186U);
    chg_scu_im = *(scu_mask_fn *)0x06000344;
    chg_scu_im(-260, 0);

    trace_log(0x00010188U);
    set_sr(get_sr() & 0xFFFFFF0FU);
    trace_log(0x0001018AU);
}

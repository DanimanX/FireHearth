/* ROM 0x060048B0 */
// @func 0x060048B0 DECOMPILED
#include "sh2.h"

extern void set_imask(int mask);

typedef void (*sys_chg_scuim_fn)(u32 and_mask, u32 or_mask);
typedef void (*sys_set_uint_fn)(u32 vec, u32 handler);

typedef struct {
    u32 vin;
    u32 vout;
} vblank_pair_t;

#define TRACE_LOG(val) (trace_buf[(*trace_idx)++] = (val))

/* Pop saved V-blank-IN (0x40) and V-blank-OUT (0x41) SCU interrupt
 * handlers from the handler stack at 0x06083ED4 (depth at 0x06056A4C),
 * restore any non-null handlers, and re-enable SCU and SH-2 interrupts. */
void sys_pop_vblank_handlers(void)
{
    u32 *trace_buf;
    u8 *trace_idx;
    vblank_pair_t *saved;

    trace_buf = (u32 *)0x060A6CE8;
    trace_idx = (u8 *)0x0607AF8C;

    TRACE_LOG(0x00010170UL);
    set_imask(15);

    TRACE_LOG(0x00010172UL);
    (*(sys_chg_scuim_fn *)0x06000344)(0xFFFFFFFFUL, 0x00000103UL);

    TRACE_LOG(0x00010174UL);
    TRACE_LOG(0x00010176UL);
    saved = &((vblank_pair_t *)0x06083ED4)[--(*(s32 *)0x06056A4C)];

    TRACE_LOG(0x00010178UL);

    if (saved->vin != 0) {
        TRACE_LOG(0x0001017BUL);
        (*(sys_set_uint_fn *)0x06000300)(0x40, saved->vin);
        TRACE_LOG(0x0001017DUL);
    }

    if (saved->vout != 0) {
        TRACE_LOG(0x00010181UL);
        (*(sys_set_uint_fn *)0x06000300)(0x41, saved->vout);
        TRACE_LOG(0x00010183UL);
    }

    TRACE_LOG(0x00010186UL);
    (*(sys_chg_scuim_fn *)0x06000344)(0xFFFFFEFCUL, 0);

    TRACE_LOG(0x00010188UL);
    set_imask(0);

    TRACE_LOG(0x0001018AUL);
}

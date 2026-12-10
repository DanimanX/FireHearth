/* ROM 0x06004708 */
// @func 0x06004708 DECOMPILED
#include "sh2.h"

extern void set_imask(int mask);

typedef void (*sys_chg_scuim_fn)(u32 and_mask, u32 or_mask);
typedef u32  (*sys_get_uint_fn)(u32 vec);
typedef void (*sys_set_uint_fn)(u32 vec, void *handler);

typedef struct {
    u32 vin;
    u32 vout;
} vblank_pair_t;

#define TRACE_LOG(val) (trace_buf[(*trace_idx)++] = (val))

/* Push current V-blank-IN (0x40) and V-blank-OUT (0x41) SCU interrupt
 * handlers onto the handler stack at 0x06083ED4 (depth at 0x06056A4C),
 * optionally install replacement handlers param1 / param2, and restore
 * SCU and SH-2 interrupt masks. */
void sys_push_vblank_handlers(void *param1, void *param2)
{
    u32 *trace_buf;
    u8 *trace_idx;
    vblank_pair_t *saved;

    trace_buf = (u32 *)0x060A6CE8;
    trace_idx = (u8 *)0x0607AF8C;

    TRACE_LOG(0x0001014DUL);
    set_imask(15);

    TRACE_LOG(0x0001014FUL);
    (*(sys_chg_scuim_fn *)0x06000344)(0xFFFFFFFFUL, 0x00000103UL);

    TRACE_LOG(0x00010151UL);
    saved = &((vblank_pair_t *)0x06083ED4)[(*(u32 *)0x06056A4C)++];

    TRACE_LOG(0x00010155UL);
    saved->vin = (*(sys_get_uint_fn *)0x06000304)(0x40);

    TRACE_LOG(0x00010157UL);
    saved->vout = (*(sys_get_uint_fn *)0x06000304)(0x41);

    TRACE_LOG(0x00010159UL);

    if (param1 != 0) {
        TRACE_LOG(0x0001015CUL);
        (*(sys_set_uint_fn *)0x06000300)(0x40, param1);
        TRACE_LOG(0x0001015EUL);
    }

    if (param2 != 0) {
        TRACE_LOG(0x00010161UL);
        (*(sys_set_uint_fn *)0x06000300)(0x41, param2);
        TRACE_LOG(0x00010163UL);
    }

    TRACE_LOG(0x00010166UL);
    (*(sys_chg_scuim_fn *)0x06000344)(0xFFFFFEFCUL, 0);

    TRACE_LOG(0x00010168UL);
    set_imask(0);

    TRACE_LOG(0x0001016AUL);
}

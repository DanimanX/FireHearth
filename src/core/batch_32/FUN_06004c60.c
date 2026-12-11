/* ROM 0x06004C60 */
// @func 0x06004C60 DECOMPILED
#include "sh2.h"

typedef void (*sys_chg_scuim_fn)(u32 and_mask, u32 or_mask);
typedef void (*sys_set_uint_fn)(u32 vec, void *handler);

extern void FUN_060a9d64(u8 mode, u16 arg1, u8 arg2, u32 arg3, u8 arg4);
extern u8 *FUN_06055fbc(u8 *p, u8 c, u32 n);
extern void FUN_06006654(void *base, u32 nbytes, u32 arena);
extern void FUN_060067cc(void);
extern void FUN_0602bc70(void);
extern void mkr_rand_seed(u32 value);
extern u32 smpc_bup_init(void);

#define VBLANK_READY_FLAG (*(volatile u32 *)0x06083F24)
#define TRACE_LOG(val)    (trace_buf[(*trace_idx)++] = (val))

static void sys_vblank_ready_handler(void)
{
    VBLANK_READY_FLAG = 1;
}

/* Early-boot system initialization: wait for first V-blank-OUT via temporary
 * handler (retail 0x06004E60) if not yet ready, initialize the three memory
 * arenas (low WRAM 0x0023E000 / 0x0020E000 and high WRAM 0x060E8000), seed
 * the RNG, and run core subsystem initializers. */
void sys_init_hardware(void)
{
    u32 *trace_buf;
    u8 *trace_idx;

    trace_buf = (u32 *)0x060A6CE8;
    trace_idx = (u8 *)0x0607AF8C;

    TRACE_LOG(0x00010246UL);

    if (VBLANK_READY_FLAG == 0) {
        TRACE_LOG(0x0001024AUL);
        (*(sys_chg_scuim_fn *)0x06000344)(0xFFFFFFFFUL, 2);

        TRACE_LOG(0x0001024CUL);
        (*(sys_set_uint_fn *)0x06000300)(0x41, (void *)sys_vblank_ready_handler);

        TRACE_LOG(0x0001024EUL);
        (*(sys_chg_scuim_fn *)0x06000344)(0xFFFFFFFDUL, 0);

        TRACE_LOG(0x00010250UL);
        while (VBLANK_READY_FLAG == 0) {
            TRACE_LOG(0x00010253UL);
        }

        TRACE_LOG(0x00010256UL);
        FUN_060a9d64(2, 3, 2, 0x060A13D8UL, 0);

        TRACE_LOG(0x00010258UL);
    }

    TRACE_LOG(0x0001026CUL);
    FUN_06055fbc((u8 *)0x0023E000, 0, 0x00025800UL);

    TRACE_LOG(0x0001026EUL);
    FUN_06006654((void *)0x0023E000, 0x00025800UL, 2);

    TRACE_LOG(0x00010270UL);
    TRACE_LOG(0x00010272UL);
    FUN_06055fbc((u8 *)0x0020E000, 0, 0x00030000UL);

    TRACE_LOG(0x00010274UL);
    FUN_06006654((void *)0x0020E000, 0x00030000UL, 0);

    TRACE_LOG(0x00010276UL);
    TRACE_LOG(0x00010279UL);
    FUN_06055fbc((u8 *)0x060E8000, 0, 0x00018000UL);

    TRACE_LOG(0x0001027BUL);
    FUN_06006654((void *)0x060E8000, 0x00018000UL, 1);

    TRACE_LOG(0x0001027DUL);
    TRACE_LOG(0x00010281UL);
    FUN_060067cc();

    TRACE_LOG(0x00010283UL);
    FUN_0602bc70();

    TRACE_LOG(0x00010287UL);
    mkr_rand_seed(0xAA55AA55UL);

    TRACE_LOG(0x0001028BUL);
    smpc_bup_init();

    TRACE_LOG(0x0001028EUL);
}

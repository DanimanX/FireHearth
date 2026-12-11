/* ROM 0x06004F08 */
// @func 0x06004F08 DECOMPILED
#include "sh2.h"

typedef void (*sys_chg_scuim_fn)(u32 and_mask, u32 or_mask);
typedef void (*sys_set_uint_fn)(u32 vec, void *handler);

extern void thunk_thunk_FUN_060af2b8(u32 mode, u32 index, s32 enable);
extern void FUN_060ac10c(void);
extern void FUN_060aabdc(u8 interlace, u8 vres, u8 hres);
extern void FUN_060acce8(u32 channel_mask, u32 color_value);
extern void FUN_060aeb68(void);
extern void FUN_0600ad6c(void);
extern void FUN_06007a80(s32 start, s32 end, u16 val);
extern void FUN_060046ae(void);
extern void FUN_0600643e(void);
extern void FUN_060aebb0(void);
extern void FUN_06007bbc(void);
extern void FUN_060aec94(void);
extern s32 FUN_060a9efe(u32 *out_per, u32 *out_sys);
extern u32 FUN_06004ba8(u16 bits);
extern void sys_push_vblank_handlers(void *param1, void *param2);

#define TRACE_LOG(val) (trace_buf[(*trace_idx)++] = (val))

/* Main V-Blank IN handler (retail 0x06004A20). */
void FUN_06004a20(void)
{
    u32 *trace_buf = (u32 *)0x060A6CE8;
    u8 *trace_idx = (u8 *)0x0607AF8C;

    TRACE_LOG(0x00010190UL);
    FUN_060aebb0();
    FUN_06007bbc();
    (*(volatile u16 *)0x060A1418)++;
    TRACE_LOG(0x0001019DUL);
}

/* Main V-Blank OUT handler (retail 0x06004A64). */
void FUN_06004a64(void)
{
    u32 *trace_buf = (u32 *)0x060A6CE8;
    u8 *trace_idx = (u8 *)0x0607AF8C;
    u8 *per_ptr = (u8 *)0;
    u32 sys_ptr = 0;

    TRACE_LOG(0x000101ADUL);
    FUN_060aec94();
    FUN_060a9efe((u32 *)&per_ptr, &sys_ptr);
    if (per_ptr != (u8 *)0 && per_ptr[0] == 0 && per_ptr[1] == 2) {
        u16 raw = (u16)(((u16)per_ptr[2] << 8) | (u16)per_ptr[3]);
        u16 mapped = (u16)FUN_06004ba8((u16)(~raw));
        u16 prev = *(volatile u16 *)0x060A13D0;
        *(volatile u16 *)0x060A13D2 = (u16)(mapped & (u16)(~prev));
        *(volatile u16 *)0x060A13D0 = mapped;
    } else {
        *(volatile u16 *)0x060A13D0 = 0;
        *(volatile u16 *)0x060A13D2 = 0;
    }
    TRACE_LOG(0x000101DFUL);
}

/* Early-boot hardware and graphics subsystem initialization: configures VDP,
 * sound/state blocks, palette range, V-blank handlers (0x06004A20 / 0x06004A64),
 * and optionally registers SCU interrupt vector 0x4D (0x0600643E). */
void FUN_06004f08(void)
{
    u32 *trace_buf;
    u8 *trace_idx;

    trace_buf = (u32 *)0x060A6CE8;
    trace_idx = (u8 *)0x0607AF8C;

    TRACE_LOG(0x00010299UL);
    thunk_thunk_FUN_060af2b8(0, 0, 0);

    TRACE_LOG(0x000102A0UL);
    FUN_060ac10c();

    TRACE_LOG(0x000102A4UL);
    FUN_060aabdc(0, 0, 0);

    TRACE_LOG(0x000102ABUL);
    FUN_060acce8(0x0000FFBFUL, 0);

    TRACE_LOG(0x000102B3UL);
    FUN_060aeb68();

    TRACE_LOG(0x000102B6UL);
    FUN_0600ad6c();

    FUN_06007a80(0, 64, 0);

    TRACE_LOG(0x000102BDUL);
    FUN_060046ae();

    TRACE_LOG(0x000102BFUL);
    sys_push_vblank_handlers((void *)FUN_06004a20, (void *)FUN_06004a64);

    if ((*(u8 *)0x060BFBB8 & *(u8 *)0x060BFBB9) != 0) {
        (*(sys_chg_scuim_fn *)0x06000344)(0xFFFFFFFFUL, 0x00002000UL);
        (*(sys_set_uint_fn *)0x06000300)(0x4D, (void *)FUN_0600643e);
        (*(sys_chg_scuim_fn *)0x06000344)(0xFFFFDFFFUL, 0);
    }

    TRACE_LOG(0x000102CBUL);
}

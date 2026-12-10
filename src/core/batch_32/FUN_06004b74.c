/* ROM 0x06004B74 */
// @func 0x06004b74 DECOMPILED
#include "sh2.h"

#define VDP2_TVMD        (*(volatile u16 *)0x25F80000)
#define VDP2_TVMD_MIRROR (*(u16 *)0x060C262C)

#define TRACE_LOG(val) (trace_buf[(*trace_idx)++] = (val))

/* Disable VDP2 display output by clearing TVMD bit 15 (DISP) and mirroring
 * the updated value to high work RAM, flanked by trace log entries. */
void vdp2_disable_display(void)
{
    u32 *trace_buf;
    u8 *trace_idx;
    u16 tvmd;

    trace_buf = (u32 *)0x060A6CE8;
    trace_idx = (u8 *)0x0607AF8C;

    TRACE_LOG(0x000101F9UL);

    tvmd = VDP2_TVMD & 0x7FFFU;
    VDP2_TVMD = tvmd;
    VDP2_TVMD_MIRROR = tvmd;

    TRACE_LOG(0x000101FDUL);
}

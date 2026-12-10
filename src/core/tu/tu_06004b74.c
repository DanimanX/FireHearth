/* Translation unit tu_06004b74 (0x06004B74..0x06004C60, 236 bytes) */
#include "sh2.h"

#define VDP2_TVMD        (*(volatile u16 *)0x25F80000)
#define VDP2_TVMD_MIRROR (*(u16 *)0x060C262C)

#define TRACE_LOG(val) (trace_buf[(*trace_idx)++] = (val))

/* @func 0x06004B74 DECOMPILED */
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

/* @func 0x06004BA8 DECOMPILED */
u32 FUN_06004ba8(u16 bits)
{
    u32 result = 0;

    if (bits & 0x8000) result |= 0x0004;
    if (bits & 0x4000) result |= 0x0008;
    if (bits & 0x2000) result |= 0x0002;
    if (bits & 0x1000) result |= 0x0001;
    if (bits & 0x0800) result |= 0x0080;
    if (bits & 0x0400) result |= 0x0040;
    if (bits & 0x0200) result |= 0x0020;
    if (bits & 0x0100) result |= 0x0010;
    if (bits & 0x0010) result |= 0x0100;
    if (bits & 0x0020) result |= 0x0200;
    if (bits & 0x0040) result |= 0x0400;
    if (bits & 0x0080) result |= 0x0800;
    if (bits & 0x0008) result |= 0x1000;

    return result;
}

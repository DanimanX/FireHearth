/* ROM 0x060ACCE8 */
// @func 0x060ACCE8 DECOMPILED
#include "sh2.h"

typedef struct {
    u32 pad0  : 1;
    u32 bit30 : 1;
    u32 bit29 : 1;
    u32 pad1  : 29;
} Reg060C3568;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
} Reg060C3538;

typedef struct {
    u16 f0;
    u16 f2;
} Reg060C3540;

#define G_060C3568 ((volatile Reg060C3568 *)0x060C3568)
#define G_060C3538 ((volatile Reg060C3538 *)0x060C3538)
#define G_060C3540 ((volatile Reg060C3540 *)0x060C3540)

void FUN_060acce8(u32 channel_mask, u8 color_value)
{
    volatile Reg060C3568 *reg = G_060C3568;
    volatile Reg060C3538 *p38 = G_060C3538;
    volatile Reg060C3540 *p40 = G_060C3540;

    if (channel_mask & 0x0100) {
        reg->bit30 = 1;
        p38->f0 = (u16)((p38->f0 & 0xFFF0) | color_value);
    }

    if (channel_mask & 0x0200) {
        reg->bit30 = 1;
        p38->f0 = (u16)((p38->f0 & 0xF0FF) | ((u16)color_value << 8));
    }

    if (channel_mask & 0x0400) {
        reg->bit30 = 1;
        p38->f2 = (u16)((p38->f2 & 0xFFF0) | color_value);
    }

    if (channel_mask & 0x0800) {
        reg->bit30 = 1;
        p38->f2 = (u16)((p38->f2 & 0xF0FF) | ((u16)color_value << 8));
    }

    if (channel_mask & 0x1000) {
        reg->bit30 = 1;
        p38->f4 = (u16)((p38->f4 & 0xFFF0) | color_value);
    }

    if (channel_mask & 0x2000) {
        reg->bit30 = 1;
        p38->f4 = (u16)((p38->f4 & 0xF0FF) | ((u16)color_value << 8));
    }

    if (channel_mask & 0x4000) {
        reg->bit30 = 1;
        p38->f6 = (u16)((p38->f6 & 0xFFF0) | color_value);
    }

    if (channel_mask & 0x8000) {
        reg->bit30 = 1;
        p38->f6 = (u16)((p38->f6 & 0xF0FF) | ((u16)color_value << 8));
    }

    if (channel_mask & 0x0004) {
        reg->bit29 = 1;
        p40->f0 = (u16)((p40->f0 & 0xFF00) | color_value);
    }

    if (channel_mask & 0x0002) {
        reg->bit29 = 1;
        p40->f0 = (u16)((p40->f0 & 0xFF00) | color_value);
    }

    if (channel_mask & 0x0008) {
        reg->bit29 = 1;
        p40->f0 = (u16)((p40->f0 & 0x00FF) | ((u16)color_value << 8));
    }

    if (channel_mask & 0x0080) {
        reg->bit29 = 1;
        p40->f0 = (u16)((p40->f0 & 0x00FF) | ((u16)color_value << 8));
    }

    if (channel_mask & 0x0010) {
        reg->bit29 = 1;
        p40->f2 = (u16)((p40->f2 & 0xFF00) | color_value);
    }

    if (channel_mask & 0x0020) {
        reg->bit29 = 1;
        p40->f2 = (u16)((p40->f2 & 0x00FF) | ((u16)color_value << 8));
    }
}

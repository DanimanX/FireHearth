/* ROM 0x060ACCE8 */
// @func 0x060ACCE8 DECOMPILED
#include "sh2.h"

#define G_060ACDDC (*(u16 *)0x060ACDDC)
#define G_060ACDDE (*(u16 *)0x060ACDDE)
#define G_060ACDE0 (*(u16 *)0x060ACDE0)
#define G_060ACDE2 (*(u16 *)0x060ACDE2)
#define G_060ACDE4 (*(u16 *)0x060ACDE4)
#define G_060ACDE6 (*(u16 *)0x060ACDE6)
#define G_060ACDE8 (*(u16 *)0x060ACDE8)
#define G_060ACDEA (*(u16 *)0x060ACDEA)
#define G_060ACDEC (*(u32 *)0x060ACDEC)
#define G_060ACDF0 (*(u32 *)0x060ACDF0)
#define G_060ACDF4 (*(u32 *)0x060ACDF4)
#define G_060ACDF8 (*(u32 *)0x060ACDF8)
#define G_060ACDFC (*(u32 *)0x060ACDFC)
#define G_060ACE00 (*(u32 *)0x060ACE00)
#define G_060ACE04 (*(u32 *)0x060ACE04)
#define G_060ACF2E (*(u16 *)0x060ACF2E)
#define G_060ACF30 (*(u16 *)0x060ACF30)
#define G_060ACF32 (*(u16 *)0x060ACF32)
#define G_060ACF34 (*(u16 *)0x060ACF34)
#define G_060ACF38 (*(u32 *)0x060ACF38)
#define G_060ACF3C (*(u32 *)0x060ACF3C)

extern u32 FUN_060563cc(u32, u32, u32);

void FUN_060acce8(u32 channel_mask, u32 color_value)
{
    u32 mask_00ff00 = G_060ACDEC;
    u32 mask_0000ff = G_060ACDDC;
    u32 mask_00f0ff = G_060ACDF0;
    u32 mask_00fff0 = G_060ACDF4;
    u32 dest_a = G_060ACDF8;
    u32 dest_b = G_060ACDFC;
    u32 palette_ptr = G_060ACE00;
    u32 color_byte = color_value & 0xFF;

    if (channel_mask & G_060ACDDE) {
        FUN_060563cc(1, G_060ACDE0, dest_b);
        {
            u32 pixel = *(u16 *)palette_ptr;
            pixel = (pixel & mask_00fff0) | color_byte;
            *(u16 *)palette_ptr = (u16)pixel;
        }
    }

    if (channel_mask & G_060ACDE2) {
        FUN_060563cc(1, G_060ACDE0, dest_b);
        {
            u32 pixel = *(u16 *)palette_ptr;
            pixel = (pixel & mask_00f0ff) | (color_byte << 8);
            *(u16 *)palette_ptr = (u16)pixel;
        }
    }

    if (channel_mask & G_060ACDE4) {
        FUN_060563cc(1, G_060ACDE0, dest_b);
        {
            u32 pixel = *(u16 *)(palette_ptr + 2);
            pixel = (pixel & mask_00fff0) | color_byte;
            *(u16 *)(palette_ptr + 2) = (u16)pixel;
        }
    }

    if (channel_mask & G_060ACDE6) {
        FUN_060563cc(1, G_060ACDE0, dest_b);
        {
            u32 pixel = *(u16 *)(palette_ptr + 2);
            pixel = (pixel & mask_00f0ff) | (color_byte << 8);
            *(u16 *)(palette_ptr + 2) = (u16)pixel;
        }
    }

    if (channel_mask & G_060ACDE8) {
        FUN_060563cc(1, G_060ACDE0, dest_b);
        {
            u32 pixel = *(u16 *)(palette_ptr + 4);
            pixel = (pixel & mask_00fff0) | color_byte;
            *(u16 *)(palette_ptr + 4) = (u16)pixel;
        }
    }

    if (channel_mask & G_060ACDEA) {
        FUN_060563cc(1, G_060ACDE0, dest_b);
        {
            u32 pixel = *(u16 *)(palette_ptr + 4);
            pixel = (pixel & mask_00f0ff) | (color_byte << 8);
            *(u16 *)(palette_ptr + 4) = (u16)pixel;
        }
    }

    if (channel_mask & G_060ACF2E) {
        FUN_060563cc(1, G_060ACF30, dest_b);
        {
            u32 pixel = *(u16 *)(palette_ptr + 6);
            pixel = (pixel & mask_00fff0) | color_byte;
            *(u16 *)(palette_ptr + 6) = (u16)pixel;
        }
    }

    if (channel_mask & G_060ACF3C) {
        FUN_060563cc(1, G_060ACF30, dest_b);
        {
            u32 pixel = *(u16 *)(palette_ptr + 6);
            pixel = (pixel & mask_00f0ff) | (color_byte << 8);
            *(u16 *)(palette_ptr + 6) = (u16)pixel;
        }
    }

    if (channel_mask & 4) {
        FUN_060563cc(1, G_060ACF32, dest_b);
        {
            u32 pixel = *(u16 *)dest_a;
            pixel = (pixel & mask_00ff00) | color_byte;
            *(u16 *)dest_a = (u16)pixel;
        }
    }

    if (channel_mask & 2) {
        FUN_060563cc(1, G_060ACF32, dest_b);
        {
            u32 pixel = *(u16 *)dest_a;
            pixel = (pixel & mask_00ff00) | color_byte;
            *(u16 *)dest_a = (u16)pixel;
        }
    }

    if (channel_mask & 8) {
        FUN_060563cc(1, G_060ACF32, dest_b);
        {
            u32 pixel = *(u16 *)dest_a;
            pixel = (pixel & mask_0000ff) | (color_byte << 8);
            *(u16 *)dest_a = (u16)pixel;
        }
    }

    if (channel_mask & G_060ACF34) {
        FUN_060563cc(1, G_060ACF32, dest_b);
        {
            u32 pixel = *(u16 *)dest_a;
            pixel = (pixel & mask_0000ff) | (color_byte << 8);
            *(u16 *)dest_a = (u16)pixel;
        }
    }

    if (channel_mask & 16) {
        FUN_060563cc(1, G_060ACF32, dest_b);
        {
            u32 pixel = *(u16 *)(dest_a + 2);
            pixel = (pixel & mask_00ff00) | color_byte;
            *(u16 *)(dest_a + 2) = (u16)pixel;
        }
    }

    if (channel_mask & 32) {
        FUN_060563cc(1, G_060ACF32, dest_b);
        {
            u32 pixel = *(u16 *)(dest_a + 2);
            pixel = (pixel & mask_0000ff) | (color_byte << 8);
            *(u16 *)(dest_a + 2) = (u16)pixel;
        }
    }
}

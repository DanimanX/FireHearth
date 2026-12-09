/* ROM 0x060ACF68 */
// @func 0x060ACF68 DECOMPILED
#include "sh2.h"

#define G_060AD00E (*(u16 *)0x060AD00E)
#define G_060AD010 (*(u32 *)0x060AD010)
#define G_060AD014 (*(u32 *)0x060AD014)
#define G_060AD0C2 (*(u16 *)0x060AD0C2)
#define G_060AD0C4 (*(u16 *)0x060AD0C4)
#define G_060AD0C6 (*(u16 *)0x060AD0C6)
#define G_060AD0C8 (*(u16 *)0x060AD0C8)
#define G_060AD0CA (*(u16 *)0x060AD0CA)
#define G_060AD0CC (*(u16 *)0x060AD0CC)
#define G_060AD0CE (*(u16 *)0x060AD0CE)
#define G_060AD0D0 (*(u16 *)0x060AD0D0)

u32 FUN_060acf68(u32 channel)
{
    u32 *base_a;
    u32 *base_b;
    u32 low_mask;
    u32 high_mask;
    u32 val;

    base_a = (u32 *)G_060AD010;
    base_b = (u32 *)G_060AD014;
    low_mask = 7;
    high_mask = G_060AD00E;

    if (channel == 1) {
        val = base_b[0];
        return (val & low_mask);
    }
    if (channel == 2 || channel == 4) {
        val = base_a[0];
        return (val & low_mask);
    }
    if (channel == 8) {
        val = base_a[0];
        return (val & high_mask) >> 8;
    }
    if (channel == 16) {
        val = base_b[1];
        return (val & low_mask);
    }
    if (channel == 32) {
        val = base_b[1];
        return (val & high_mask) >> 8;
    }

    if (channel == G_060AD0C2) {
        val = base_a[0];
        return (val & high_mask) >> 8;
    }

    if (channel == G_060AD0C4) {
        val = base_b[0];
        return (val & low_mask);
    }

    if (channel == G_060AD0C6) {
        val = base_b[0];
        return (val & high_mask) >> 8;
    }

    if (channel == G_060AD0C8) {
        val = base_b[2];
        return (val & low_mask);
    }

    if (channel == G_060AD0CA) {
        val = base_b[2];
        return (val & high_mask) >> 8;
    }

    if (channel == G_060AD0CC) {
        val = base_b[4];
        return (val & low_mask);
    }

    if (channel == G_060AD0CE) {
        val = base_b[4];
        return (val & high_mask) >> 8;
    }

    if (channel == G_060AD0D0) {
        val = base_b[6];
        return (val & low_mask);
    }

    val = base_b[6];
    return (val & high_mask) >> 8;
}

/* ROM 0x06004AF6 */
// @func 0x06004AF6 DECOMPILED
#include "sh2.h"

/* Enables VDP2 display output (TVMD DISP bit 15 at 0x25F80000), mirrors the
 * updated TVMD value to 0x060C262C, and logs entry/exit trace tags into the
 * 256-entry u32 ring buffer at 0x060A6CE8 indexed by the u8 cursor at
 * 0x0607AF8C. */
#define G_0607AF8C (*(u8  *)0x0607AF8C)
#define G_060A6CE8 ((u32  *)0x060A6CE8)
#define G_25F80000 (*(volatile u16 *)0x25F80000)
#define G_060C262C (*(u16 *)0x060C262C)

void vdp2_enable_display(void)
{
    G_060A6CE8[G_0607AF8C++] = 0x000101EE;
    G_060C262C = (G_25F80000 |= 0x8000);
    G_060A6CE8[G_0607AF8C++] = 0x000101F2;
}

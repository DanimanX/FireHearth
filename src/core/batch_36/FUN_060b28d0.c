/* ROM 0x060B28D0 */
// @func 0x060B28D0 DECOMPILED
#include "sh2.h"

/* Initializes the Saturn SCSP sound system (Sega SBL SND_Init). Issues SMPC
 * SNDOFF, configures SCSP 4Mbit RAM mode, clears sound RAM, uploads the 68000
 * sound driver and sound area map from init_dt, initializes host interface
 * pointers in High Work RAM (0x060C4698..0x060C46C0), and issues SMPC SNDON. */
extern void FUN_060a9b10(void);
extern void FUN_060b3842(void *dst, u32 size);
extern void FUN_060b3904(void *dst, void *src, u32 size);

#define SMPC_SF     (*(volatile u8 *)0x20100063)
#define SMPC_COMREG (*(volatile u8 *)0x2010001F)
#define SCSP_MEM4MB (*(volatile u16 *)0x25B00400)
#define SCSP_RAM    0x25A00000U

#define G_060C4698  (*(volatile u32 *)0x060C4698)
#define G_060C46A0  (*(volatile u32 *)0x060C46A0)
#define G_060C46A4  (*(volatile u32 *)0x060C46A4)
#define G_060C46A8  (*(volatile u32 *)0x060C46A8)
#define G_060C46AC  (*(volatile u32 *)0x060C46AC)
#define G_060C46B0  (*(volatile u32 *)0x060C46B0)
#define G_060C46B4  (*(volatile u32 *)0x060C46B4)
#define G_060C46B8  (*(volatile u32 *)0x060C46B8)
#define G_060C46BC  (*(volatile u32 *)0x060C46BC)
#define G_060C46C0  (*(volatile u32 *)0x060C46C0)

void FUN_060b28d0(u8 *init_dt)
{
    u32 hi;
    u32 lo;
    u32 map_bytes;
    u32 map_dst;

    FUN_060a9b10();

    while ((SMPC_SF & 1U) == 1U) {
    }
    SMPC_SF = 1U;
    SMPC_COMREG = 7U;
    while ((SMPC_SF & 1U) != 0U) {
    }

    SCSP_MEM4MB = 0x0200U;
    FUN_060b3842((void *)SCSP_RAM, 0x0000B000U);
    FUN_060b3904((void *)SCSP_RAM, *(void **)(init_dt + 0),
                 (u32)(*(u16 *)(init_dt + 4)));

    G_060C46A0 = *(volatile u32 *)0x25A00400 + SCSP_RAM;
    G_060C46A4 = *(volatile u32 *)0x25A00404 + SCSP_RAM;

    hi = (u32)(*(volatile u16 *)0x25A00412) << 16;
    lo = (u32)(*(volatile u16 *)0x25A00414);
    G_060C4698 = (hi | lo) + SCSP_RAM;

    G_060C46C0 = G_060C46A4;
    G_060C46A8 = *(volatile u32 *)0x25A00408 + SCSP_RAM;
    G_060C46AC = G_060C46A4 + 0x0080U;
    G_060C46B8 = G_060C46A4 + 0x00A0U;
    G_060C46BC = G_060C46A4 + 0x00B0U;
    G_060C46B0 = G_060C46A4 + 0x0090U;
    G_060C46B4 = G_060C46A4 + 0x0094U;

    map_bytes = (u32)(*(u16 *)(init_dt + 12)) * 2U;
    map_bytes = map_bytes - (u32)((s32)map_bytes % 4) + 4U;

    map_dst = *(volatile u32 *)(G_060C46A0 + 8U) + SCSP_RAM;
    FUN_060b3904((void *)map_dst, *(void **)(init_dt + 8), map_bytes);

    while ((SMPC_SF & 1U) == 1U) {
    }
    SMPC_SF = 1U;
    SMPC_COMREG = 6U;
    while ((SMPC_SF & 1U) != 0U) {
    }
}

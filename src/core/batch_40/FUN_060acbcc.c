/* ROM 0x060ACBCC */
// @func 0x060ACBCC DECOMPILED
#include "sh2.h"

extern void FUN_060acba8(u32 id);
extern u32 FUN_060ad176(void);
extern void FUN_060b5f5c(u32 id, u32 slot, u8 arg2);

#define G_060C3570 ((volatile u32 *)0x060C3570)
#define G_060C3590 (*(volatile u32 *)0x060C3590)

/* Allocates a VDP2 Color RAM bank (0x25F00000) for palette ID id with count
 * entries according to the current color RAM mode (FUN_060ad176). Returns the
 * uncached CRAM address on success or 0 on failure. */
u32 FUN_060acbcc(u32 id, u32 count, u8 arg2)
{
    u32 mode;
    u8 max_slots;
    u32 slot_size;
    u32 i;

    FUN_060acba8(id);
    if (G_060C3590 != 0UL) {
        return 0UL;
    }

    max_slots = 0;
    slot_size = 0UL;
    mode = FUN_060ad176();
    switch (mode) {
    case 0UL:
        if (count > 1024UL) {
            return 0UL;
        }
        max_slots = 4;
        slot_size = 512UL;
        break;
    case 1UL:
        if (count > 2048UL) {
            return 0UL;
        }
        max_slots = 8;
        slot_size = 512UL;
        break;
    case 2UL:
        if (count > 1024UL) {
            return 0UL;
        }
        max_slots = 4;
        slot_size = 1024UL;
        break;
    default:
        break;
    }

    if (count <= 256UL) {
        for (i = 0UL; i < (u32)max_slots; i++) {
            if (G_060C3570[i] == 0UL) {
                G_060C3570[i] = id;
                FUN_060b5f5c(id, i, arg2);
                return 0x25F00000UL + (slot_size * i);
            }
        }
        return 0UL;
    }

    for (i = 0UL; i < (u32)max_slots; i++) {
        if (G_060C3570[i] != 0UL) {
            return 0UL;
        }
    }

    G_060C3590 = id;
    FUN_060b5f5c(id, 0UL, arg2);
    return 0x25F00000UL;
}

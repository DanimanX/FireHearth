/* Translation unit tu_060acba8 (0x060ACBA8..0x060ACCE8, 320 bytes)
 *
 * VDP2 Color RAM bank allocation and release helpers.
 */
#include "sh2.h"

extern void FUN_060ad176(void);
extern void FUN_060b5f5c(void);

#define G_060C3570 ((volatile u32 *)0x060C3570)
#define G_060C3590 (*(volatile u32 *)0x060C3590)

#define CALL_060AD176 ((u32 (*)(void))(void *)FUN_060ad176)
#define CALL_060B5F5C ((void (*)(u32, u32, u8))(void *)FUN_060b5f5c)

/* ROM 0x060ACBA8 */
// @func 0x060ACBA8 DECOMPILED
void FUN_060acba8(u32 mask)
{
    u8 i = 0;

    do {
        G_060C3570[i] &= ~mask;
        i++;
    } while (i < 8);
    G_060C3590 &= ~mask;
}

/* ROM 0x060ACBCC */
// @func 0x060ACBCC DECOMPILED
u32 FUN_060acbcc(u32 id, u32 count, u8 arg2)
{
    u8 max_slots;
    u32 slot_size;
    u32 i;

    FUN_060acba8(id);
    if (G_060C3590 != 0UL) {
        return 0UL;
    }

    switch (CALL_060AD176()) {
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
        max_slots = 0;
        slot_size = 0UL;
        break;
    }

    if (count <= 256UL) {
        for (i = 0UL; i < (u32)max_slots; i++) {
            if (G_060C3570[i] == 0UL) {
                G_060C3570[i] = id;
                CALL_060B5F5C(id, i, arg2);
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
    CALL_060B5F5C(id, 0UL, arg2);
    return 0x25F00000UL;
}

/* ROM 0x060BCA64 */
// @func 0x060BCA64 DECOMPILED
#include "sh2.h"

extern void FUN_060bd676(u32 *stack_frame);

#define G_060BCAF4 (*(u32 *)0x060BCAF4)
#define G_060BCAF0 (*(u16 *)0x060BCAF0)
#define G_060BCAF2 (*(u16 *)0x060BCAF2)
#define G_060BCB82 (*(u16 *)0x060BCB82)
#define G_060BCB84 (*(u16 *)0x060BCB84)
#define G_060BCB86 (*(u16 *)0x060BCB86)

/* Validates and stores a 3D vertex (x, y, z) into a work buffer.
   Returns 0 on success, negative on failure. */
s32 FUN_060bca64(s32 vertex_x, s32 vertex_y, s32 vertex_z)
{
    u32 *work_base;
    u16 table_offset;
    s32 param_c;
    s32 param_d;
    s32 param_e;
    s32 param_f;
    s32 computed_index;
    u32 *dest;
    u32 *counter_ptr;

    work_base = (u32 *)*(u32 *)G_060BCAF4;
    table_offset = G_060BCAF0;
    param_c = (s16)G_060BCAF2;

    /* Validate vertex_x: must be -2 (special), or in range [0, 23] */
    if (vertex_x != param_c && vertex_x != -2) {
        if (vertex_x < 0 || vertex_x >= 24) {
            return -6;
        }
    }

    /* Validate vertex_y: must be in range [0, 23] */
    if (vertex_y < 0 || vertex_y >= 24) {
        return -6;
    }

    /* Validate vertex_z: must be -2 (special), or in range [0, 23] */
    if (vertex_z != param_c && vertex_z != -2) {
        if (vertex_z < 0 || vertex_z >= 24) {
            return -6;
        }
    }

    /* Check vertex_x against work table flag */
    if (vertex_x != param_c && vertex_x != -2) {
        if (work_base[6 + vertex_x] != 1) {
            return -7;
        }
    }

    /* Check vertex_z against work table flag */
    if (vertex_z != param_c && vertex_z != -2) {
        if (work_base[6 + vertex_z] != 1) {
            return -7;
        }
    }

    /* Check vertex_y against work table flag */
    if (work_base[vertex_y] != 1) {
        if (vertex_y >= 24) {
            return -8;
        }
    }

    /* Ensure entry is initialized */
    counter_ptr = (u32 *)((u8 *)work_base + G_060BCB82);
    if (*counter_ptr == 0) {
        *counter_ptr = 1;
    }

    /* Compute scaled index: vertex_y * 24 */
    computed_index = (s32)(s16)vertex_y;
    computed_index = computed_index * 4;
    computed_index = computed_index * 4;
    computed_index = computed_index + (computed_index * 2);
    computed_index = (s32)(s16)computed_index;

    /* Store vertex coordinates into work buffer */
    dest = (u32 *)((u8 *)work_base + G_060BCB84);
    dest = dest + computed_index;
    dest[0] = (u32)vertex_x;
    dest[1] = (u32)vertex_y;
    dest[2] = (u32)vertex_z;

    /* Increment entry counter */
    counter_ptr = (u32 *)((u8 *)work_base + G_060BCB86);
    *counter_ptr = *counter_ptr + 1;

    FUN_060bd676((u32 *)0);

    return 0;
}

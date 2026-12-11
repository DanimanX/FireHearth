/* Translation unit tu_060bca64 (0x060BCA64..0x060BCC5C, 504 bytes) */
#include "sh2.h"

#define G_060BCAF4 (*(u32 *)0x060BCAF4)
#define G_060BCAF0 (*(u16 *)0x060BCAF0)
#define G_060BCAF2 (*(u16 *)0x060BCAF2)
#define G_060BCB82 (*(u16 *)0x060BCB82)
#define G_060BCB84 (*(u16 *)0x060BCB84)
#define G_060BCB86 (*(u16 *)0x060BCB86)

extern void FUN_060bd676(u32 *stack_frame);
extern s32 FUN_060b2284(u32 *pOut, u32 *pOut2);
extern s32 FUN_060b223c(u32 value);
extern s32 FUN_060bd810(u16 value);
extern s32 FUN_060b22e6(u32 value);

/* @func 0x060BCA64 DECOMPILED */
/* Validates and stores a 3D vertex (x, y, z) into a work buffer.
   Returns 0 on success, negative on failure. */
s32 FUN_060bca64(s32 vertex_x, s32 vertex_y, s32 vertex_z)
{
    u32 *work_base;
    u16 table_offset;
    s32 param_c;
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

/* @func 0x060BCB5C DECOMPILED */
s32 FUN_060bcb5c(u32 param_r4, u32 param_r5)
{
    u32 local_0;
    u32 local_4;
    u32 local_8;
    u32 local_12;
    u32 result;
    u16 table_base;
    s32 status;

    local_0 = param_r4;
    local_4 = 0;
    table_base = *(u16 *)0x060BCB88;
    local_12 = param_r5;

    status = FUN_060b2284(&local_8, &local_12);
    if (status != 0) {
        return -11;
    }

    if (local_0 >= local_8 && local_0 <= local_8 + local_4 - 1) {
        status = FUN_060b223c(23);
        if (status != 0) {
            return -11;
        }
        do {
            status = FUN_060bd810(table_base);
            if (status == 0) {
                break;
            }
        } while (1);

        status = FUN_060b2284(&local_8, &local_12);
        if (status == 0 && local_0 >= local_8 && local_0 <= local_8 + local_4 - 1) {
            status = FUN_060b22e6(local_0);
            if (status != 0) {
                return -11;
            }
            result = local_8;
            if (result != 0) {
                if (local_0 == local_8 + local_4 - 1) {
                    /* final iteration */
                }
            }
            return result;
        }
        return -11;
    }

    return -11;
}

/* @func 0x060BCC2A DECOMPILED */
/* Reads a 12-byte frame of three words through FUN_060bdbbc:
 *   r4 = sp+4, r5 = sp+8, r6 = sp+0   (`mov r15,rX` + `add #4/#8`)
 *   if (FUN_060bdbbc(&a, &b, &c) != 0) return -10;
 *   FUN_060bd8ba();
 *   return c;                          (`mov.l @r15,r0`, i.e. sp+0 = the
 *                                        *third* argument's slot)
 * Ghidra's local_10 is the same sp+0 word. -10 is the error code reported
 * when the sub-status query fails; its meaning is not confirmed. */
s32 FUN_060bcc2a(void)
{
    s32 a;
    s32 b;
    s32 c;

    if (((s32 (*)(s32 *, s32 *, s32 *))0x060bdbbc)(&a, &b, &c) != 0)
        return -10;
    ((void (*)(void))0x060bd8ba)();
    return c;
}

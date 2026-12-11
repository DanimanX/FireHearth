/* Translation unit tu_060bca64 (0x060BCA64..0x060BCC5C, 504 bytes) */
#include "sh2.h"

#define G_060C47F8 (*(u8 **)0x060C47F8)

extern s32 FUN_060bd676(s32 *p_output);
extern s32 FUN_060b2284(u32 *p0, u32 *p1, u32 *p2);
extern s32 FUN_060b223c(u32 a, u32 b);
extern s32 FUN_060bd810(u16 value);
extern s32 FUN_060b22e6(u32 a, u32 b);
extern s32 FUN_060bdbbc(s32 *out1, s32 *out2, s32 *out3);
extern void FUN_060bd8ba(void);

/* @func 0x060BCA64 DECOMPILED */
/* Validates and stores a 3D vertex (x, y, z) into a work buffer.
   Returns 0 on success, negative on failure. */
s32 FUN_060bca64(s32 vertex_x, s32 vertex_y, s32 vertex_z)
{
    s32 local_var;
    s32 index;
    s32 *dest;

    index = *(s32 *)(G_060C47F8 + 0x1DC);

    /* Validate vertex_x: must be 255 or -2 (special), or in range [0, 23] */
    if (vertex_x != 255 && vertex_x != -2) {
        if (vertex_x < 0 || vertex_x >= 24) {
            return -6;
        }
    }

    /* Validate vertex_y: must be in range [0, 23] */
    if (vertex_y < 0 || vertex_y >= 24) {
        return -6;
    }

    /* Validate vertex_z: must be 255 or -2 (special), or in range [0, 23] */
    if (vertex_z != 255 && vertex_z != -2) {
        if (vertex_z < 0 || vertex_z >= 24) {
            return -6;
        }
    }

    /* Check vertex_x, vertex_z, vertex_y against work table flags */
    if ((vertex_x != 255 && vertex_x != -2 && ((s8 *)G_060C47F8)[24 + vertex_x] != 1) ||
        (vertex_z != 255 && vertex_z != -2 && ((s8 *)G_060C47F8)[24 + vertex_z] != 1) ||
        ((s8 *)G_060C47F8)[vertex_y] != 1) {
        return -7;
    }

    if (index >= 24) {
        return -8;
    }

    /* Ensure entry is initialized */
    if (*(s32 *)(G_060C47F8 + 0x1E0) == 0) {
        *(s32 *)(G_060C47F8 + 0x1E0) = 1;
    }

    /* Store vertex coordinates into work buffer (12 bytes per entry) */
    dest = (s32 *)(G_060C47F8 + 0x1E4 + (s16)((s16)index * 12));
    dest[0] = vertex_x;
    dest[1] = vertex_y;
    dest[2] = vertex_z;

    /* Increment entry counter */
    *(s32 *)(G_060C47F8 + 0x1DC) += 1;

    FUN_060bd676(&local_var);

    return 0;
}

/* @func 0x060BCB5C DECOMPILED */
s32 FUN_060bcb5c(s32 param_r4, u32 param_r5)
{
    s32 local_0;
    s32 local_4;
    u32 local_8;
    s32 status;

    status = FUN_060b2284((u32 *)&local_0, (u32 *)&local_4, &local_8);
    if (status != 0) {
        return -11;
    }

    if (param_r4 < local_0 || param_r4 >= local_0 + local_4) {
        status = FUN_060b223c(23, param_r4);
        if (status != 0) {
            return -11;
        }
        while (FUN_060bd810(0x0200) == 0) {
        }

        status = FUN_060b2284((u32 *)&local_0, (u32 *)&local_4, &local_8);
        if (status != 0 || param_r4 < local_0 || param_r4 >= local_0 + local_4) {
            return -11;
        }
    }

    status = FUN_060b22e6(param_r4, param_r5);
    if (status != 0) {
        return -11;
    }

    if (local_8 != 0 && param_r4 == local_0 + local_4 - 1) {
        ((u8 *)param_r5)[11] |= 1;
    }

    FUN_060bd8ba();

    return 0;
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
    s32 status;

    status = FUN_060bdbbc(&a, &b, &c);
    if (status != 0)
        return -10;
    FUN_060bd8ba();
    return c;
}

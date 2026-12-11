/* Translation unit tu_0600d01c (0x0600D01C..0x0600D1FC, 480 bytes)
 *
 * 8-way direction vector helpers, direction bit-packer, lookup tables,
 * and opposite-direction mapping.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_0600d01c    (240B): DECOMPILED (93%; retail emitted external call
 *                             relocation for 0x060B1BA8 and used r1 vs r9)
 *   - FUN_0600d10c     (48B): MATCHING
 *   - FUN_0600d13c     (18B): MATCHING
 *   - FUN_0600d14e     (48B): MATCHING
 *   - FUN_0600d17e     (22B): MATCHING
 *   - FUN_0600d194     (10B): MATCHING
 *   - mkr_opposite_dir (72B): MATCHING
 */
#include "sh2.h"

extern void FUN_060b1ba8(void);

#define CALL_060B1BA8 ((s32 (*)(s32, s32))(void *)FUN_060b1ba8)
#define TBL_06058168  ((const s16 *)0x06058168)
#define TBL_06058178  ((const s8 *)0x06058178)

s8 FUN_0600d14e(s32 x, s32 y);
s8 FUN_0600d194(u16 idx);

/* ROM 0x0600D01C */
// @func 0x0600D01C DECOMPILED
void FUN_0600d01c(s32 *px, s32 *py, s8 dir, s8 diag_flag, s8 invert_flag)
{
    s32 (*volatile div_slot)(s32, s32) = CALL_060B1BA8;
    s32 (*div_fn)(s32, s32) = div_slot;
    s32 x = *px;

    switch (dir) {
    case 0:
        *px = 0;
        *py = -(*py);
        break;
    case 1:
        *px = 0;
        break;
    case 2:
        *py = 0;
        break;
    case 3:
        *px = -x;
        *py = 0;
        break;
    case 4:
        if (diag_flag) {
            *px = -div_fn(x, 0x16A09);
            *py = -div_fn(*py, 0x16A09);
        } else {
            *px = -x;
            *py = -(*py);
        }
        break;
    case 5:
        if (diag_flag) {
            *px = -div_fn(x, 0x16A09);
            *py = div_fn(*py, 0x16A09);
        } else {
            *px = -x;
        }
        break;
    case 6:
        if (diag_flag) {
            *px = div_fn(x, 0x16A09);
            *py = -div_fn(*py, 0x16A09);
        } else {
            *px = +x;
            *py = -(*py);
        }
        break;
    case 7:
        if (diag_flag) {
            *px = div_fn(x, 0x16A09);
            *py = div_fn(*py, 0x16A09);
        } else {
            *px = +x;
        }
        break;
    default:
        *px = 0;
        *py = 0;
        break;
    }

    if (invert_flag) {
        *px = -(*px);
        *py = -(*py);
    }
}

/* ROM 0x0600D10C */
// @func 0x0600D10C MATCHING
s32 FUN_0600d10c(s32 x, s32 y)
{
    s8 v = FUN_0600d14e(x, y);

    if (v == 4 || v == 5 || v == 6 || v == 7)
        return 1;
    return 0;
}

/* ROM 0x0600D13C */
// @func 0x0600D13C MATCHING
s8 FUN_0600d13c(s32 x, s32 y)
{
    return FUN_0600d14e(x & (s32)0xFFFF0000, y & (s32)0xFFFF0000);
}

/* ROM 0x0600D14E */
// @func 0x0600D14E MATCHING
s8 FUN_0600d14e(s32 x, s32 y)
{
    s32 idx = 0;

    if (y < 0)
        idx = 1;
    else if (y > 0)
        idx = 2;
    if (x < 0)
        idx |= 8;
    else if (x > 0)
        idx |= 4;
    return FUN_0600d194((u16)idx);
}

/* ROM 0x0600D17E */
// @func 0x0600D17E MATCHING
s16 FUN_0600d17e(s8 dir)
{
    if (dir < 0)
        return 0;
    return TBL_06058168[dir];
}

/* ROM 0x0600D194 */
// @func 0x0600D194 MATCHING
s8 FUN_0600d194(u16 idx)
{
    return TBL_06058178[idx & 15];
}

/* ROM 0x0600D19E */
// @func 0x0600D19E MATCHING
s32 mkr_opposite_dir(s8 dir)
{
    switch (dir) {
    case 0: return 1;
    case 1: return 0;
    case 3: return 2;
    case 2: return 3;
    case 4: return 7;
    case 5: return 6;
    case 6: return 5;
    case 7: return 4;
    }
}

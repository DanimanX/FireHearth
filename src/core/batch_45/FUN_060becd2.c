/* ROM 0x060BECD2 */
// @func 0x060BECD2 DECOMPILED
#include "sh2.h"

void FUN_060becd2(u8 *dst, u32 stride, u32 width, u32 height,
                  const s8 *src, const u32 *const *cb_v4,
                  const u32 *const *cb_v1, s32 has_flags)
{
    u8 *row0;
    u8 *row1;
    u8 *row2;
    u8 *row3;
    u32 row_skip;
    u32 cols;
    u32 rows;
    u32 x;
    u32 y;
    u32 flags;
    s32 bits_left;
    const u32 *p;
    u32 v;

    row0 = dst;
    row1 = row0 + stride;
    row2 = row1 + stride;
    row3 = row2 + stride;

    row_skip = (stride - width) << 2;
    cols = width >> 2;
    rows = height >> 2;

    if (has_flags != 0) {
        bits_left = 0;
        flags = 0;
    } else {
        bits_left = 0x7FFFFFFF;
        flags = 0;
    }

    for (y = rows; y > 0; y--) {
        for (x = cols; x > 0; x--) {
            if (bits_left == 0) {
                flags = ((u32)(u8)src[0] << 24)
                      | ((u32)(u8)src[1] << 16)
                      | ((u32)(u8)src[2] << 8)
                      | (u32)(u8)src[3];
                src += 4;
                bits_left = 32;
            }

            if ((s32)flags < 0) {
                p = cb_v4[*src++];
                ((u32 *)row0)[0] = p[0];
                ((u32 *)row0)[1] = p[1];
                ((u32 *)row1)[0] = p[2];
                ((u32 *)row1)[1] = p[3];

                p = cb_v4[*src++];
                ((u32 *)row0)[2] = p[0];
                ((u32 *)row0)[3] = p[1];
                ((u32 *)row1)[2] = p[2];
                ((u32 *)row1)[3] = p[3];

                p = cb_v4[*src++];
                ((u32 *)row2)[0] = p[0];
                ((u32 *)row2)[1] = p[1];
                ((u32 *)row3)[0] = p[2];
                ((u32 *)row3)[1] = p[3];

                p = cb_v4[*src++];
                ((u32 *)row2)[2] = p[0];
                ((u32 *)row2)[3] = p[1];
                ((u32 *)row3)[2] = p[2];
                ((u32 *)row3)[3] = p[3];
            } else {
                p = cb_v1[*src++];
                v = p[0];
                ((u32 *)row0)[0] = v;
                ((u32 *)row0)[1] = v;
                ((u32 *)row1)[0] = v;
                ((u32 *)row1)[1] = v;

                v = p[1];
                ((u32 *)row0)[2] = v;
                ((u32 *)row0)[3] = v;
                ((u32 *)row1)[2] = v;
                ((u32 *)row1)[3] = v;

                v = p[2];
                ((u32 *)row2)[0] = v;
                ((u32 *)row2)[1] = v;
                ((u32 *)row3)[0] = v;
                ((u32 *)row3)[1] = v;

                v = p[3];
                ((u32 *)row2)[2] = v;
                ((u32 *)row2)[3] = v;
                ((u32 *)row3)[2] = v;
                ((u32 *)row3)[3] = v;
            }

            row0 += 16;
            row1 += 16;
            row2 += 16;
            row3 += 16;

            flags <<= 1;
            bits_left--;
        }

        row0 += row_skip;
        row1 += row_skip;
        row2 += row_skip;
        row3 += row_skip;
    }
}

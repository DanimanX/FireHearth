/* ROM 0x060B9B12 */
// @func 0x060B9B12 DECOMPILED
#include "sh2.h"

/* Computes Cinepak movie playback time and raw tick/sample count from the
 * handle's playback state (offset 52 in the work struct, film header pointer
 * at offset 0x140).  In VBL-synchronized mode (status+48 != 0), derives the
 * VBL frequency from VDP2 TVSTAT (0x25F80004, PAL/NTSC and HRESO bits) and
 * scales elapsed VBLs by the film timescale using overflow-safe div/mod
 * decomposition.  In audio-synchronized mode, scales elapsed audio samples by
 * the film timescale divided by the audio sample rate (status+124). */

extern s32 FUN_060b9a62(u8 **hn);

#define VDP2_TVSTAT_UNCACHED (*(volatile u16 *)0x25F80004)
#define VBL_COUNTER          (*(volatile s32 *)0x060C4754)

#define GET_VBL_DENOM(tvstat) \
    (((((tvstat) & 1) ? (((tvstat) & 0x00C0) ? 0x00320000L : 0x0031EB8BL) \
                      : (((tvstat) & 0x00C0) ? 0x003BF0A3L : 0x003BD374L)) \
      >> 9) + 1) >> 1

void FUN_060b9b12(u8 **hn, s32 *out_time, s32 *out_count)
{
    u8 *work;
    u8 *status;
    u8 *header;
    s32 state;
    s32 diff;
    s32 a_s;
    u32 a_u;
    u32 b_u;
    s32 d_s;
    u32 d_u;
    u32 time_val;
    u16 tvstat;

    work = *hn;
    status = work + 52;
    header = *(u8 **)(work + 0x140);
    state = *(s32 *)(status + 4);

    switch (state) {
    case -1:
    case 0:
        *out_count = -1;
        *out_time = -1;
        break;

    case 1:
        if (*(s32 *)(status + 48) != 0) {
            diff = *(s32 *)(status + 0xE4) - *(s32 *)(status + 0xE0);
            *out_count = diff;
            a_s = diff << 1;
            tvstat = VDP2_TVSTAT_UNCACHED;
            d_s = GET_VBL_DENOM(tvstat);
            d_u = (u32)d_s;
            b_u = (*(u32 *)(header + 56)) << 5;

            time_val = (u32)(a_s / d_s) * b_u;
            time_val += (u32)((s32)(b_u / (u32)(GET_VBL_DENOM(tvstat))) *
                              (a_s % (GET_VBL_DENOM(tvstat))));
            time_val += ((b_u % (u32)(GET_VBL_DENOM(tvstat))) *
                         (u32)(a_s % (GET_VBL_DENOM(tvstat)))) /
                        (u32)(GET_VBL_DENOM(tvstat));
            *out_time = (s32)time_val;
        } else {
            diff = *(s32 *)(status + 0x90) - *(s32 *)(status + 0x8C);
            *out_count = diff;
            a_u = (u32)diff;
            d_u = *(u32 *)(status + 124);
            b_u = *(u32 *)(header + 56);

            time_val = (a_u / d_u) * b_u;
            time_val += (a_u % d_u) * (b_u / d_u);
            time_val += ((a_u % d_u) * (b_u % d_u)) / d_u;
            *out_time = (s32)time_val;
        }
        break;

    case 2:
    case 3:
        *out_count = 0;
        *out_time = 0;
        break;

    case 4:
    case 5:
        if (*(s32 *)(status + 48) != 0) {
            diff = VBL_COUNTER - *(s32 *)(status + 0xE0);
            *out_count = diff;
            a_s = diff << 1;
            tvstat = VDP2_TVSTAT_UNCACHED;
            d_s = GET_VBL_DENOM(tvstat);
            d_u = (u32)d_s;
            b_u = (*(u32 *)(header + 56)) << 5;

            time_val = (u32)(a_s / d_s) * b_u;
            time_val += (u32)((s32)(b_u / (u32)(GET_VBL_DENOM(tvstat))) *
                              (a_s % (GET_VBL_DENOM(tvstat))));
            time_val += ((b_u % (u32)(GET_VBL_DENOM(tvstat))) *
                         (u32)(a_s % (GET_VBL_DENOM(tvstat)))) /
                        (u32)(GET_VBL_DENOM(tvstat));
            *out_time = (s32)time_val;
        } else {
            diff = FUN_060b9a62(hn) + *(s32 *)(status + 0x90) -
                   *(s32 *)(status + 0x8C);
            *out_count = diff;
            a_u = (u32)diff;
            d_u = *(u32 *)(status + 124);
            b_u = *(u32 *)(header + 56);

            time_val = (a_u / d_u) * b_u;
            time_val += (a_u % d_u) * (b_u / d_u);
            time_val += ((a_u % d_u) * (b_u % d_u)) / d_u;
            *out_time = (s32)time_val;
        }
        break;

    default:
        break;
    }
}

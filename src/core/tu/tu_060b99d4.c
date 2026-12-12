/* Translation unit tu_060b99d4 (0x060B99D4..0x060BA1FC, 2088 bytes) */
#include "sh2.h"

#ifdef __HITACHI__
#include <machine.h>
#else
extern int  get_imask(void);
extern void set_imask(int mask);
#endif

extern u32 FUN_060b998c(void);

#define VDP2_TVSTAT_UNCACHED (*(volatile u16 *)0x25F80004)
#define VBL_COUNTER          (*(volatile s32 *)0x060C4754)

#define GET_VBL_DENOM(tvstat) \
    (((((tvstat) & 1) ? (((tvstat) & 0x00C0) ? 0x00320000L : 0x0031EB8BL) \
                      : (((tvstat) & 0x00C0) ? 0x003BF0A3L : 0x003BD374L)) \
      >> 9) + 1) >> 1

/* @func 0x060B99D4 DECOMPILED */
/* Loads the object pointer from the argument, switches the status register to
   the stack area selected by bits 4-7 = 0xF, calls FUN_060b998c, stores the
   returned value at offset 52 + 0x94 of that object (pool word 0x060B9A76 =
   0x0094; FUN_060b9a18 reads the same slot), then restores the previous
   interrupt mask.  Not +0x90: that is the sample base FUN_060bf980 uses to
   compute the free space in the SCSP PCM ring. */
void FUN_060b99d4(u8 **hn)
{
    u8 *status = *hn + 52;
    int imask = get_imask();
    set_imask(15);
    *(u32 *)(status + 0x94) = FUN_060b998c();
    set_imask(imask);
}

/* @func 0x060B9A18 DECOMPILED */
s32 FUN_060b9a18(u8 **hn)
{
    u8 *status = *hn + 52;
    int imask = get_imask();
    s32 diff;
    set_imask(15);
    diff = (s32)FUN_060b998c() - *(s32 *)(status + 0x94);
    set_imask(imask);
    return diff;
}

/* @func 0x060B9A62 DECOMPILED */
u32 FUN_060b9a62(u8 **hn)
{
    u8 *status = *hn + 52;
    s32 state = *(s32 *)(status + 4);
    s32 delta;
    s32 d;
    u32 m;
    u32 res;

    switch (state) {
    case -1:
    case 0:
        return (u32)-1;
    case 1:
        delta = 0;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        delta = FUN_060b9a18(hn);
        break;
    default:
        delta = 0;
        break;
    }

    res = *(u32 *)(status + 128) << 12;
    d = *(s32 *)(status + 152);
    m = *(u32 *)(status + 124);
    res += (u32)(delta / d) * m;
    res += (u32)(delta % d) * (m / (u32)d);
    res += ((u32)(delta % d) * (m % (u32)d)) / (u32)d;
    return res & (u32)-4;
}

/* @func 0x060B9B12 DECOMPILED */
/* Computes Cinepak movie playback time and raw tick/sample count from the
 * handle's playback state (offset 52 in the work struct, film header pointer
 * at offset 0x140).  In VBL-synchronized mode (status+48 != 0), derives the
 * VBL frequency from VDP2 TVSTAT (0x25F80004, PAL/NTSC and HRESO bits) and
 * scales elapsed VBLs by the film timescale using overflow-safe div/mod
 * decomposition.  In audio-synchronized mode, scales elapsed audio samples by
 * the film timescale divided by the audio sample rate (status+124). */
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
            b_u = (u32)((*(s32 *)(header + 56)) << 5);

            time_val = (u32)(a_s / (s32)(GET_VBL_DENOM(tvstat))) * b_u;
            time_val += (u32)((s32)(b_u / (u32)(GET_VBL_DENOM(tvstat))) *
                              (a_s % (s32)(GET_VBL_DENOM(tvstat))));
            time_val += (((s32)b_u % (s32)(GET_VBL_DENOM(tvstat))) *
                         (a_s % (s32)(GET_VBL_DENOM(tvstat)))) /
                        (u32)(GET_VBL_DENOM(tvstat));
            *out_time = (s32)time_val;
        } else {
            *out_count = *(s32 *)(status + 0x90) - *(s32 *)(status + 0x8C);
            d_u = *(u32 *)(status + 124);
            b_u = *(u32 *)(header + 56);

            time_val = ((u32)*out_count / d_u) * b_u;
            time_val += (b_u / d_u) * ((u32)*out_count % d_u);
            time_val += (((u32)*out_count % d_u) * (b_u % d_u)) / d_u;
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
            b_u = (u32)((*(s32 *)(header + 56)) << 5);

            time_val = (u32)(a_s / (s32)(GET_VBL_DENOM(tvstat))) * b_u;
            time_val += (u32)((s32)(b_u / (u32)(GET_VBL_DENOM(tvstat))) *
                              (a_s % (s32)(GET_VBL_DENOM(tvstat))));
            time_val += (((s32)b_u % (s32)(GET_VBL_DENOM(tvstat))) *
                         (a_s % (s32)(GET_VBL_DENOM(tvstat)))) /
                        (u32)(GET_VBL_DENOM(tvstat));
            *out_time = (s32)time_val;
        } else {
            *out_count = (s32)FUN_060b9a62(hn) + *(s32 *)(status + 0x90) -
                         *(s32 *)(status + 0x8C);
            d_u = *(u32 *)(status + 124);
            b_u = *(u32 *)(header + 56);

            time_val = ((u32)*out_count / d_u) * b_u;
            time_val += (b_u / d_u) * ((u32)*out_count % d_u);
            time_val += (((u32)*out_count % d_u) * (b_u % d_u)) / d_u;
            *out_time = (s32)time_val;
        }
        break;

    default:
        break;
    }
}

/* @func 0x060BA0DA DECOMPILED */
void FUN_060ba0da(u8 **handle_ptr, s32 *out_time, s32 *out_frame)
{
    u8 *obj;
    u8 *sub;
    u8 *info;
    s32 state;
    u32 f;
    u32 d;
    u32 m;
    u32 rem_f;
    u32 rem_m;
    u32 t;

    obj = *handle_ptr;
    sub = obj + 52;
    info = *(u8 **)(obj + 320);
    state = *(s32 *)(sub + 4);

    switch (state) {
    case -1:
    case 0:
        *out_frame = -1;
        *out_time = -1;
        break;
    case 1:
        if (*(s32 *)(sub + 48) != 0) {
            *out_frame = -1;
            *out_time = -1;
            break;
        }
        *out_frame = *(s32 *)(sub + 144);
        d = *(u32 *)(sub + 124);
        m = *(u32 *)(info + 56);
        t = ((u32)*out_frame / d) * m;
        t += (m / d) * ((u32)*out_frame % d);
        t += (((u32)*out_frame % d) * (m % d)) / d;
        *out_time = (s32)t;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        if (*(s32 *)(sub + 48) != 0) {
            *out_frame = -1;
            *out_time = -1;
            break;
        }
        *out_frame = (s32)(FUN_060b9a62(handle_ptr) + *(u32 *)(sub + 144));
        d = *(u32 *)(sub + 124);
        m = *(u32 *)(info + 56);
        t = ((u32)*out_frame / d) * m;
        t += (m / d) * ((u32)*out_frame % d);
        t += (((u32)*out_frame % d) * (m % d)) / d;
        *out_time = (s32)t;
        break;
    default:
        break;
    }
}

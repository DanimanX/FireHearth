/* Translation unit tu_060b99d4 (0x060B99D4..0x060BA1FC, 2088 bytes) */
#include "sh2.h"

extern u32 FUN_060b998c(void);
extern u32 get_sr(void);
extern void set_sr(u32 status);

#define G_060B9A74 (*(u16 *)0x060B9A74)
#define G_060B9A76 (*(u16 *)0x060B9A76)
#define G_060B9B34 (*(u16 *)0x060B9B34)
#define G_060B9B36 (*(u16 *)0x060B9B36)
#define G_060B9B3C (*(u32 *)0x060B9B3C)
#define G_060B9B40 (*(u32 *)0x060B9B40)
#define G_060B9B44 (*(u32 *)0x060B9B44)
#define G_060B9B48 (*(u32 *)0x060B9B48)

#define VDP2_TVSTAT_UNCACHED (*(volatile u16 *)0x25F80004)
#define VBL_COUNTER          (*(volatile s32 *)0x060C4754)

#define MULHU32(a, b) ( \
    ((((((a) & 0xFFFFu) * ((b) & 0xFFFFu)) >> 16) + \
      ((((a) >> 16) * ((b) & 0xFFFFu)) & 0xFFFFu) + \
      ((((a) & 0xFFFFu) * ((b) >> 16)) & 0xFFFFu)) >> 16) + \
    ((((a) >> 16) * ((b) & 0xFFFFu)) >> 16) + \
    ((((a) & 0xFFFFu) * ((b) >> 16)) >> 16) + \
    (((a) >> 16) * ((b) >> 16)))

#define GET_VBL_DENOM(tvstat) \
    (((((tvstat) & 1) ? (((tvstat) & 0x00C0) ? 0x00320000L : 0x0031EB8BL) \
                      : (((tvstat) & 0x00C0) ? 0x003BF0A3L : 0x003BD374L)) \
      >> 9) + 1) >> 1

/* @func 0x060B99D4 DECOMPILED */
/* Loads the object pointer from the argument, switches the status register to
   the stack area selected by bits 4-7 = 0xF, calls FUN_060b998c, stores the
   returned value at offset 52 + G_060B9A76 of that object, then restores the
   previous stack-area selection. */
void FUN_060b99d4(u32 **object_slot)
{
    u32 object;
    u32 object_plus_52;
    u32 saved_stack_bits;
    u32 status;
    u32 result;

    object = (u32)*object_slot;
    object_plus_52 = object + 52;

    status = get_sr();
    saved_stack_bits = (status >> 4) & 15;
    set_sr((status & G_060B9A74) | 240);

    result = FUN_060b998c();

    *(u32 *)(object_plus_52 + G_060B9A76) = result;

    status = get_sr();
    set_sr((saved_stack_bits << 4) | (status & G_060B9A74));
}

/* @func 0x060B9A18 DECOMPILED */
u32 FUN_060b9a18(u32 *p_struct)
{
    u32 struct_base;
    u32 saved_stack_mask;
    u32 new_sr;
    u32 result;

    struct_base = *p_struct;
    struct_base += 52;

    saved_stack_mask = (G_060B9A74 >> 4) & 0xF;

    new_sr = (G_060B9A74 & 0xF0) | 0xF0;
    set_sr(new_sr);

    FUN_060b998c();

    result = struct_base - *(u32 *)(G_060B9A76 + struct_base);

    new_sr = (G_060B9A74 & 0xF0) | ((saved_stack_mask & 0xF) << 4);
    set_sr(new_sr);

    return result;
}

/* @func 0x060B9A62 DECOMPILED */
u32 FUN_060b9a62(u32 *p_descriptor)
{
    u32 *base;
    s32 command;
    s32 result;
    u32 offset_a;
    u32 offset_b;
    u32 stride;
    u32 product;
    u32 accumulator;
    u32 final_offset;

    base = (u32 *)(*p_descriptor + 52);
    command = *(s32 *)(base + 4);

    result = 0;

    if (command == -1 || command == 0) {
        result = -1;
    } else if (command == 1) {
        result = 0;
    } else if (command >= 2 && command <= 5) {
        FUN_060b9a18(p_descriptor);
        result = 0;
    } else {
        result = 0;
    }

    offset_a = (G_060B9B34 + *(u16 *)(base + 0)) << 12;
    offset_b = *(u32 *)(base + G_060B9B36);

    ((void (*)(u32, u32, u32, u32))G_060B9B3C)(offset_a, result, offset_b, offset_b);

    stride = *(u32 *)(base + 124);
    product = MULHU32(offset_b, stride);
    accumulator = product;
    offset_a = offset_a + accumulator;
    ((void (*)(u32, u32, u32, u32))G_060B9B40)(offset_a, offset_b, offset_b, offset_b);

    accumulator = offset_b;
    product = MULHU32(offset_b, accumulator);
    offset_a = offset_a + product;
    ((void (*)(u32, u32, u32, u32))G_060B9B48)(offset_a, offset_b, offset_b, offset_b);

    accumulator = offset_b;
    product = MULHU32(offset_b, accumulator);
    offset_a = offset_a + product;
    ((void (*)(u32, u32, u32, u32))G_060B9B44)(offset_a, offset_b, offset_b, offset_b);

    accumulator = offset_b;
    product = MULHU32(offset_b, accumulator);
    offset_a = offset_a + product;
    ((void (*)(u32, u32, u32, u32))G_060B9B40)(offset_a, product, offset_b, offset_b);

    final_offset = offset_a + offset_b;
    final_offset = final_offset & -4;
    return final_offset;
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
            diff = (s32)FUN_060b9a62((u32 *)hn) + *(s32 *)(status + 0x90) -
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
        f = *(u32 *)(sub + 144);
        *out_frame = (s32)f;
        d = *(u32 *)(sub + 124);
        m = *(u32 *)(info + 56);
        rem_f = f % d;
        rem_m = m % d;
        t = (f / d) * m + rem_f * (m / d) + (rem_f * rem_m) / d;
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
        f = FUN_060b9a62((u32 *)handle_ptr) + *(u32 *)(sub + 144);
        *out_frame = (s32)f;
        d = *(u32 *)(sub + 124);
        m = *(u32 *)(info + 56);
        rem_f = f % d;
        rem_m = m % d;
        t = (f / d) * m + rem_f * (m / d) + (rem_f * rem_m) / d;
        *out_time = (s32)t;
        break;
    default:
        break;
    }
}

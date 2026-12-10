/* ROM 0x060B8F1A */
// @func 0x060B8F1A DECOMPILED
#include "sh2.h"

/* Transfers one decoded PCM audio chunk (mono or stereo) from the source
 * ring buffer into the SCSP PCM playback buffer, either by queueing up to
 * four SCU/CPU DMA descriptors (when transfer mode == 1) or by copying
 * directly via FUN_060bf890 (with wrap-around handling). */

extern void FUN_060b811c(u8 **hn, s32 size);
extern void FUN_060b80c8(u8 **hn, u32 src, s32 size);
extern void FUN_060bf980(u8 **hn, u32 *dst_a, u32 *dst_b, u32 *contig, u32 *total);
extern void FUN_060bdadc(u32 dst, u32 src, u32 count);
extern void FUN_060bf890(u8 *work, u8 *st, u8 *info, u32 dst, u32 src, u32 size);
extern void FUN_060bfa18(u8 **hn, u32 size);

#define G_DMA_BUSY_1 (*(volatile s32 *)0x060C47DC)
#define G_DMA_BUSY_2 (*(volatile s32 *)0x060C47E0)

s32 FUN_060b8f1a(u8 **hn)
{
    u8  *st;
    u8  *work;
    u8  *info;
    u32 *entry;
    u32  ring_size;
    u32  pos;
    s32  diff;
    s32  off;
    u32  src;
    s32  sample_size;
    s32  tr_mode;
    s32  ch_size;
    u32  contig_len;
    u32  dst_a;
    u32  dst_b;
    u32  total_free;
    u32  rem;
    s32  rem_s;
    s32  idx;
    u32 *dma_entry;

    st = *hn;
    info = *(u8 **)(st + 0x140);
    work = st + 52;

    ring_size = *(u32 *)(work + 100);
    entry = (u32 *)(info + 64 + (*(s32 *)(work + 12) << 4));
    pos = *(u32 *)(work + 20) + entry[0];

    if (pos < ring_size) {
        src = *(u32 *)(work + 88) + (pos - *(u32 *)(work + 96));
    } else {
        diff = (s32)(pos - *(u32 *)(work + 96));
        if (diff >= 0) {
            off = (s32)((u32)diff % ring_size);
        } else {
            off = -(s32)((u32)(*(u32 *)(work + 96) - pos) % ring_size);
        }
        src = *(u32 *)(work + 88) + (u32)off;
    }

    sample_size = (s32)entry[1];
    if (pos + (u32)sample_size > *(u32 *)(work + 72)) {
        *(s32 *)(work + 0x100) += 1;
        return -1;
    }

    if (*(s32 *)(work + 108) == 0) {
        FUN_060b811c(hn, sample_size);
        return 0;
    }

    tr_mode = *(s32 *)(work + 0x9C);
    if ((tr_mode == 1 && G_DMA_BUSY_1 != 0) ||
        (tr_mode == 2 && G_DMA_BUSY_2 != 0)) {
        *(s32 *)(work + 0xFC) += 1;
        return -1;
    }

    ch_size = 0;
    if (info[37] == 1) {
        ch_size = sample_size;
    } else if (info[37] == 2) {
        ch_size = sample_size >> 1;
    }

    FUN_060bf980(hn, &dst_a, &dst_b, &contig_len, &total_free);
    if (total_free < (u32)ch_size) {
        *(s32 *)(work + 0xFC) += 1;
        return -1;
    }

    if (total_free > *(u32 *)(work + 112)) {
        *(s32 *)(work + 0xF4) += 1;
    }

    FUN_060b80c8(hn, src, sample_size);

    if (*(s32 *)(work + 0x9C) == 1) {
        if ((u32)ch_size <= contig_len) {
            if (info[37] == 1) {
                *(s32 *)(work + 0xAC) = 0;
                *(u32 *)(work + 0xB0) = dst_a;
                *(u32 *)(work + 0xB4) = src;
                *(s32 *)(work + 0xB8) = ch_size >> 2;
            } else {
                *(s32 *)(work + 0xAC) = 1;
                *(u32 *)(work + 0xBC) = dst_b;
                *(u32 *)(work + 0xC0) = src;
                *(s32 *)(work + 0xC4) = ch_size >> 2;
                src += (u32)ch_size;
                *(u32 *)(work + 0xB0) = dst_a;
                *(u32 *)(work + 0xB4) = src;
                *(s32 *)(work + 0xB8) = ch_size >> 2;
            }
        } else {
            if (info[37] == 1) {
                *(s32 *)(work + 0xAC) = 1;
                *(u32 *)(work + 0xBC) = dst_a;
                *(u32 *)(work + 0xC0) = src;
                *(u32 *)(work + 0xC4) = contig_len >> 2;
            } else {
                *(s32 *)(work + 0xAC) = 3;
                *(u32 *)(work + 0xD4) = dst_b;
                *(u32 *)(work + 0xD8) = src;
                *(u32 *)(work + 0xDC) = contig_len >> 2;
                *(u32 *)(work + 0xC8) = dst_a;
                *(u32 *)(work + 0xCC) = src + (u32)ch_size;
                *(u32 *)(work + 0xD0) = contig_len >> 2;
            }

            src += contig_len;
            rem_s = ch_size - (s32)contig_len;
            dst_a = *(u32 *)(st + 32);
            dst_b = dst_a + ((*(u32 *)(work + 112) >> 1) << 1);

            if (info[37] == 1) {
                *(u32 *)(work + 0xB0) = dst_a;
                *(u32 *)(work + 0xB4) = src;
                *(s32 *)(work + 0xB8) = rem_s >> 2;
            } else {
                *(u32 *)(work + 0xBC) = dst_b;
                *(u32 *)(work + 0xC0) = src;
                *(s32 *)(work + 0xC4) = rem_s >> 2;
                *(u32 *)(work + 0xB0) = dst_a;
                src += (u32)ch_size;
                *(u32 *)(work + 0xB4) = src;
                *(s32 *)(work + 0xB8) = rem_s >> 2;
            }
        }

        *(s32 *)(work + 0xA4) = ch_size;
        *(s32 *)(work + 0xA8) = sample_size;
        *(s32 *)(work + 0xA0) = 1;
        G_DMA_BUSY_1 = 1;

        idx = *(s32 *)(work + 0xAC);
        dma_entry = (u32 *)(work + 0xB0 + (s32)(s8)((s8)idx * 12));
        FUN_060bdadc(dma_entry[0], dma_entry[1], dma_entry[2]);
        return 0;
    }

    if ((u32)ch_size <= contig_len) {
        if (info[37] == 1) {
            FUN_060bf890(work, st, info, dst_a, src, (u32)ch_size);
        } else {
            FUN_060bf890(work, st, info, dst_b, src, (u32)ch_size);
            src += (u32)ch_size;
            FUN_060bf890(work, st, info, dst_a, src, (u32)ch_size);
        }
        FUN_060bfa18(hn, (u32)ch_size);
        FUN_060b811c(hn, sample_size);
        return 0;
    }

    if (info[37] == 1) {
        FUN_060bf890(work, st, info, dst_a, src, contig_len);
    } else {
        FUN_060bf890(work, st, info, dst_b, src, contig_len);
        FUN_060bf890(work, st, info, dst_a, src + (u32)ch_size, contig_len);
    }
    FUN_060bfa18(hn, contig_len);

    rem = (u32)ch_size - contig_len;
    src += contig_len;
    FUN_060bf980(hn, &dst_a, &dst_b, &contig_len, &total_free);

    if (info[37] == 1) {
        FUN_060bf890(work, st, info, dst_a, src, rem);
    } else {
        FUN_060bf890(work, st, info, dst_b, src, rem);
        FUN_060bf890(work, st, info, dst_a, src + (u32)ch_size, rem);
    }
    FUN_060bfa18(hn, rem);
    FUN_060b811c(hn, sample_size);
    return 0;
}

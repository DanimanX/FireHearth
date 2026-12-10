/* ROM 0x060BA40E */
// @func 0x060BA40E DECOMPILED
#include "sh2.h"

extern void FUN_060ba4b4(void *ctx, void *src);
extern s32  FUN_060ba708(void *ctx, void *rec);
extern s32  FUN_0605638c(void *a, void *b, s32 len);
extern void FUN_060baa2e(void *dst, void *rec);
extern void FUN_060567a4(void *dst, void *src, s32 len);

/* Reads up to max_count directory/table entries from src via FUN_060ba4b4 /
 * FUN_060ba708 into 24-byte output slots at dst, skipping duplicate 12-byte
 * trailing fields once more than 2 entries have been processed, marking the
 * last written entry's byte 11 with bit 0, and returning the entry count or
 * a non-zero error code from FUN_060ba708. */
s32 FUN_060ba40e(void *src, u8 *dst, s32 max_count)
{
    u8 rec[28];
    u8 ctx[20];
    s32 count;
    s32 err;

    FUN_060ba4b4(ctx, src);
    count = 0;

    while (max_count > 0) {
        err = FUN_060ba708(ctx, rec);
        if (err != 0) {
            return err;
        }
        if (rec[8] == 0) {
            break;
        }
        if (count <= 2 || FUN_0605638c(dst - 12, rec + 12, 12) != 0) {
            FUN_060baa2e(dst, rec);
            FUN_060567a4(dst + 12, rec + 12, 12);
        }
        dst += 24;
        count++;
        max_count--;
    }

    dst -= 24;
    dst[11] = (u8)(dst[11] | 1);
    return count;
}

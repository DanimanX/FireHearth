/* ROM 0x0600A590 */
// @func 0x0600A590 DECOMPILED
#include "sh2.h"

extern u32 FUN_06056308(void);

/* Builds cumulative weight ranges from a 6-entry s16 table at
 * 0x06057E64 + (u8)(key * 12), rolls a random byte via FUN_06056308, and
 * returns the matching bucket index (0..5) or -1 if none matches. */
s32 FUN_0600a590(const u8 *obj)
{
    s16 ranges[6][2];
    s8 key;
    const s16 *weights;
    s16 acc;
    s16 w;
    s16 roll;
    s32 i;

    key = (s8)obj[0x95];
    if (key == 0) {
        return -1;
    }

    weights = (const s16 *)(0x06057E64UL + (u32)(u8)((s32)key * 12));
    acc = 0;
    for (i = 0; i < 6; i++) {
        w = weights[i];
        if (w > 0) {
            ranges[i][0] = acc;
            ranges[i][1] = (s16)(acc + w);
            acc = ranges[i][1];
        } else {
            ranges[i][0] = 0;
            ranges[i][1] = 0;
        }
    }

    roll = (s16)(FUN_06056308() & 0x00FFUL);
    for (i = 0; i < 6; i++) {
        if (ranges[i][0] <= roll && roll < ranges[i][1]) {
            return i;
        }
    }

    return -1;
}

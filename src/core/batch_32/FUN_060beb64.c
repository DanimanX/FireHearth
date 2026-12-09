/* ROM 0x060BEB64 */
// @func 0x060BEB64 DECOMPILED
#include "sh2.h"

#define G_060BEBEC (*(u32 *)0x060BEBEC)
#define G_060BEBE6 (*(u16 *)0x060BEBE6)
#define G_060BEBE8 (*(u16 *)0x060BEBE8)

/* Processes an array of packed 16-bit values, computing weighted differences
   and clamping results. */
void FUN_060beb64(u32 packed_values, u32 threshold, u32 *output_array, u32 count)
{
    u32 mask = G_060BEBE6;
    u32 max_val = G_060BEBEC;
    u32 iterations = G_060BEBE8;
    u32 *ptr = output_array;
    u32 i;

    for (i = 0; i < iterations; i++)
    {
        u32 current = *ptr;
        u32 high_byte = (packed_values >> 16) & mask;
        u32 mid_byte = (packed_values >> 8) & mask;
        u32 low_byte = packed_values & mask;

        s32 diff_high = (s32)((s16)(current >> 16)) - (s32)high_byte;
        s32 diff_mid = (s32)mid_byte - (s32)((current >> 8) & mask);
        s32 diff_low = (s32)low_byte - (s32)(current & mask);

        s32 sum;

        if (diff_high >= 0)
            sum = diff_high;
        else
            sum = high_byte - (s32)((s16)(current >> 16));

        {
            s32 shifted = (s32)(current >> 8);
            s32 diff_shifted = shifted - (shifted >> 8);
            s32 diff_shifted_masked = diff_shifted & mask;
            s32 diff2 = (s32)mid_byte - (s32)diff_shifted_masked;

            if (diff2 >= 0)
                sum += diff2;
            else
                sum += mid_byte - (s32)mid_byte;
        }

        {
            s32 diff3 = (s32)low_byte - (s32)(current & mask);

            if (diff3 >= 0)
                sum += diff3;
            else
                sum += low_byte - (s32)low_byte;
        }

        if (sum <= (s32)threshold)
        {
            *ptr = current & max_val;
        }

        ptr++;
    }
}

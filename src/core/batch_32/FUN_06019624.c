/* ROM 0x06019624 */
// @func 0x06019624 DECOMPILED
#include "sh2.h"

#define G_0609AAA4 (*(u32 *)0x0609AAA4)
#define G_0605A6E6 (*(u8  *)0x0605A6E6)

extern u32 *FUN_06007ba2(u32 count);

/*
 * Reads 16-bit samples from a source buffer, applies a 5-tap FIR-like
 * filter using a coefficient table, and writes 16-bit results to a
 * destination buffer.  The number of output samples is determined by
 * a helper function call.
 */
void FUN_06019624(u32 source_index)
{
    u32 *output_ptr;
    u32 *source_base;
    u32 *coeff_base;
    u32 sample_count;
    u32 i;
    u32 sample;
    u32 a, b, c, d, e;
    u32 result;

    source_base = (u32 *)G_0609AAA4;
    coeff_base  = (u32 *)0x0605A6E6;

    /* Compute byte offset into source_base from the index */
    source_base = (u32 *)((u8 *)source_base +
                  (s8)((source_index * 4 + source_index) * 4));

    /* Look up the sample count from a table indexed by source_index */
    sample_count = ((u32 *)source_base)[source_index];

    /* Call helper to allocate or compute the output buffer */
    output_ptr = FUN_06007ba2(sample_count * 4);

    for (i = 0; i < 16; i++) {
        sample = *(u16 *)source_base;
        source_base++;

        /* Extract 5-tap coefficients from the 16-bit sample */
        a = sample & 0x1F;
        b = (sample >> 5) & 0x1F;
        c = (sample >> 10) & 0x1F;
        d = (sample >> 15) & 0x1F;
        e = (sample >> 20) & 0x1F;

        /* Weighted sum of the five taps */
        result = a
               + (b + c + d)
               + (e * 2)
               + (a * 4)
               + (b * 8);

        *(u16 *)output_ptr = (u16)result;
        output_ptr++;
    }
}

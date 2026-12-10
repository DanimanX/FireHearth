/* ROM 0x06007AE8 */
// @func 0x06007AE8 DECOMPILED
#include "sh2.h"

/* Copies count 16-bit palette entries from src into the shadow palette buffer
 * at 0x0608F0A8 starting at start_idx, skipping entries with bit 15 set.
 * When count == 256, start_idx is masked with 0x0300. If debug checking
 * (0x060908BC) is enabled, mismatches against existing non-0x7FFF entries are
 * logged via FUN_06042e00 + FUN_06042e04. Marks the palette dirty at
 * 0x0608F0A6 when done. */
extern void FUN_06042e00(u32 fmt, ...);
extern void FUN_06042e04(void);

#define G_0608F0A6 (*(volatile u16 *)0x0608F0A6)
#define G_0608F0A8 ((volatile u16 *)0x0608F0A8)
#define G_060908BC (*(volatile s8 *)0x060908BC)

void FUN_06007ae8(u32 start_idx, u32 count, u16 *src)
{
    volatile u16 *dst;
    u16 val;
    u16 cur;

    if (count == 0x0100U) {
        start_idx &= 0x0300U;
    }

    dst = G_0608F0A8 + start_idx;

    while (count-- != 0) {
        val = *src;
        if ((val & 0x8000U) == 0) {
            if (G_060908BC != 0) {
                cur = *dst;
                if (cur != 0x7FFFU && cur != val) {
                    FUN_06042e00(0x060A7528U);
                    FUN_06042e00(0x060A754CU, (u32)cur, (u32)val, start_idx);
                    FUN_06042e04();
                }
            }

            if (start_idx < 0x0200U) {
                *dst = (u16)((*dst & 0x8000U) | *src);
            } else {
                *dst = *src;
            }
        }

        dst++;
        src++;
        start_idx++;
    }

    G_0608F0A6 = 1;
}

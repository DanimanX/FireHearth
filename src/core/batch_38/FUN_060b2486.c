/* ROM 0x060B2486 */
// @func 0x060B2486 DECOMPILED
#include "sh2.h"

extern void FUN_060b7a24(u32 *out);
extern u32 get_sr(void);
extern void set_sr(u32 v);

/* Performs up to 100 atomic double-reads of an 8-byte state via FUN_060b7a24
 * with interrupts masked (IMASK = 15). Returns 0 once two consecutive reads
 * match, or -3 if all 100 attempts disagree. */
s32 FUN_060b2486(u32 *out)
{
    u32 tmp[2];
    s32 ret;
    s32 i;
    u32 saved;

    ret = -3;
    for (i = 0; i < 100; i++) {
        saved = (get_sr() >> 4) & 15;
        set_sr((get_sr() & 0xFF0F) | 0x00F0);

        FUN_060b7a24(out);
        FUN_060b7a24(tmp);

        set_sr((get_sr() & 0xFF0F) | ((saved & 15) << 4));

        if (out[0] == tmp[0] && out[1] == tmp[1]) {
            ret = 0;
            break;
        }
    }
    return ret;
}

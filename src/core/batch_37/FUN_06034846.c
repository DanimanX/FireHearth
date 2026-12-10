/* ROM 0x06034846 */
// @func 0x06034846 DECOMPILED
#include "sh2.h"

/* Steps the 16-bit cursor/index at 0x060A49EC in the range [0, 34] based on
 * input bits 3 (decrement, wrap to 34) and 2 (increment, wrap to 0) in
 * 0x060A13D2, recording debug trace tags at 0x06074430 and in the ring buffer
 * at 0x060A6CE8 indexed by 0x0607AF8C. */
void FUN_06034846(void)
{
    volatile u16 *trace_id;
    volatile u8 *log_idx;
    volatile u32 *log_buf;
    volatile u16 *input;
    volatile s16 *cursor;
    u8 idx;
    s16 val;

    trace_id = (volatile u16 *)0x06074430;
    log_idx = (volatile u8 *)0x0607AF8C;
    log_buf = (volatile u32 *)0x060A6CE8;
    input = (volatile u16 *)0x060A13D2;
    cursor = (volatile s16 *)0x060A49EC;

    *trace_id = 1643;
    idx = *log_idx;
    *log_idx = (u8)(idx + 1);
    log_buf[idx] = 0x0002066BUL;

    if ((*input & 8) != 0) {
        val = (s16)(*cursor - 1);
        *cursor = val;
        if (val < 0) {
            *cursor = 34;
            return;
        }
    }

    if ((*input & 4) != 0) {
        val = (s16)(*cursor + 1);
        *cursor = val;
        if (val > 34) {
            *cursor = 0;
            return;
        }
    }

    *trace_id = 1657;
    idx = *log_idx;
    *log_idx = (u8)(idx + 1);
    log_buf[idx] = 0x00020679UL;
}

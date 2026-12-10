/* ROM 0x06035490 */
// @func 0x06035490 DECOMPILED
#include "sh2.h"

extern void FUN_060311ac(s32 idx);
extern s32  FUN_06031502(u32 handle);
extern void FUN_0601db64(s32 id);
extern s32  FUN_060311a0(s32 idx);
extern s32  FUN_0601dbae(s32 id);

/* Polls input channels 0 (and 1 if active via FUN_060311a0) to trigger sound
 * or animation IDs 997 and 1118 when their handles at 0x0607443C and
 * 0x06074440 fire, returning 1 if both IDs report state 1 via FUN_0601dbae
 * (else 0). Records debug trace tags at 0x06074430 / 0x060A6CE8. */
s32 FUN_06035490(void)
{
    volatile u16 *trace_id;
    volatile u8 *log_idx;
    volatile u32 *log_buf;
    u8 idx;
    s16 done1;
    s16 done2;
    s32 ret;

    trace_id = (volatile u16 *)0x06074430;
    log_idx = (volatile u8 *)0x0607AF8C;
    log_buf = (volatile u32 *)0x060A6CE8;
    done1 = 0;
    done2 = 0;
    ret = 0;

    *trace_id = 2273;
    idx = *log_idx;
    *log_idx = (u8)(idx + 1);
    log_buf[idx] = 0x000208E1UL;

    FUN_060311ac(0);
    if (FUN_06031502(*(volatile u32 *)0x0607443C) != 0) {
        FUN_0601db64(997);
    }
    if (FUN_06031502(*(volatile u32 *)0x06074440) != 0) {
        FUN_0601db64(1118);
    }

    if (FUN_060311a0(1) > 0) {
        FUN_060311ac(1);
        if (FUN_06031502(*(volatile u32 *)0x0607443C) != 0) {
            FUN_0601db64(997);
        }
        if (FUN_06031502(*(volatile u32 *)0x06074440) != 0) {
            FUN_0601db64(1118);
        }
    }

    *trace_id = 2290;
    idx = *log_idx;
    *log_idx = (u8)(idx + 1);
    log_buf[idx] = 0x000208F2UL;

    if (FUN_0601dbae(997) == 1) {
        done1 = 1;
    }
    if (FUN_0601dbae(1118) == 1) {
        done2 = 1;
    }

    if (done1 == 1 && done2 == 1) {
        ret++;
    }

    return ret;
}

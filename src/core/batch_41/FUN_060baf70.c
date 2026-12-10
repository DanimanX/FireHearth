/* ROM 0x060BAF70 */
// @func 0x060BAF70 DECOMPILED
#include "sh2.h"

extern void FUN_060bda9e(u32 ch);
extern void FUN_060bd950(u32 *cfg);
extern void FUN_060bd998(u32 *prm, u32 ch);
extern void FUN_060bda8c(u32 ch);
extern void FUN_060b7c28(u32 dst, u32 size);

void FUN_060baf70(u32 ch, u32 dst, s32 dst_inc, u32 src, s32 src_inc, u32 size)
{
    u32 cfg[3];
    u32 prm[10];
    u32 words;
    u32 *state;

    FUN_060bda9e(ch);

    cfg[0] = 0;
    cfg[1] = 1;
    cfg[2] = 15;
    FUN_060bd950(cfg);

    words = size >> 2;
    prm[0] = src;
    prm[1] = dst;
    prm[2] = words;

    if (dst_inc > 0) {
        prm[3] = 1;
    } else if (dst_inc < 0) {
        prm[3] = 2;
    } else {
        prm[3] = 0;
    }

    if (src_inc > 0) {
        prm[4] = 1;
    } else if (src_inc < 0) {
        prm[4] = 2;
    } else {
        prm[4] = 0;
    }

    prm[5] = 0x0800;
    prm[6] = 0x0200;
    prm[7] = 0;
    prm[9] = 0x02FF;

    FUN_060bd998(prm, ch);
    FUN_060bda8c(ch);

    state = (u32 *)0x060C47EC;
    state[0] = size & 3;
    state[2] = dst + ((words * (u32)dst_inc) << 2);
    state[1] = src + ((words * (u32)src_inc) << 2);

    FUN_060b7c28(dst, size);
}

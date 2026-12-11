/* ROM 0x06036B54 */
// @func 0x06036B54 DECOMPILED
#include "sh2.h"

extern void *mkr_malloc(u32 nbytes, u32 arena);

u32 *FUN_06036b54(s32 *arg0, s32 arg1, u32 arg2, u32 arg3)
{
    u32 *dest;
    u32 *p;
    s16 *src;
    s32 offset;
    s32 i;
    s32 j;

    if (arg2 == 0x0401 || arg2 == 0x0601) {
        dest = (u32 *)mkr_malloc(0x8000, 0);
        arg2 &= 0xFF00;
    } else {
        switch (arg3 & 3) {
        case 0:
            dest = (u32 *)0x25E00000;
            break;
        case 1:
            dest = (u32 *)0x25E08000;
            break;
        case 2:
            dest = (u32 *)0x25E10000;
            break;
        case 3:
            dest = (u32 *)0x25E18000;
            break;
        }
    }

    offset = ((s32)arg2 << 11) + (arg1 >> 5);
    src = (s16 *)arg0 + (s16)((arg0[8] + 16) >> 1);
    p = dest;

    if (arg3 & 0x10) {
        i = 0x2000;
        while (i--) {
            *p++ = (s32)*src++ + offset;
        }
    } else {
        for (j = 0; j < 64; j++) {
            for (i = 0; i < 64; i++) {
                *p++ = (s32)*src++ + offset;
            }
        }
    }

    return dest;
}

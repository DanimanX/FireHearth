/* ROM 0x06014558 */
// @func 0x06014558 DECOMPILED
#include "sh2.h"

extern u32 mkr_rand_next(void);

void FUN_06014558(u8 *obj)
{
    s32 *cam;
    u8 *table;
    u8 idx;
    s32 off;
    s16 *entry;
    s16 mode;
    u32 r;

    cam = (s32 *)0x060A1458;
    table = (u8 *)0x0605D04E;
    idx = obj[4];
    off = (s8)((idx * 4 + idx) * 2);
    entry = (s16 *)(table + off);

    *(s32 *)(obj + 8) = ((s32)entry[1] << 16) + cam[0];
    *(s32 *)(obj + 12) = ((s32)entry[2] << 16) + cam[1];

    mode = entry[0];
    if (mode == 0) {
        r = mkr_rand_next() & 0xFFFF;
        *(s32 *)(obj + 8) += (s32)entry[3] * (s32)r;
    } else if (mode == 1) {
        r = mkr_rand_next() & 0xFFFF;
        *(s32 *)(obj + 12) += (s32)entry[4] * (s32)r;
    } else if (mode == 2) {
        if ((mkr_rand_next() & 1) != 0) {
            r = mkr_rand_next() & 0xFFFF;
            *(s32 *)(obj + 12) += (s32)entry[4] * (s32)r;
        } else {
            r = mkr_rand_next() & 0xFFFF;
            *(s32 *)(obj + 8) += (s32)entry[3] * (s32)r;
        }
    }
}

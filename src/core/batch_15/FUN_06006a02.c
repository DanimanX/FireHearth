/* ROM 0x06006A02 */
// @func 0x06006A02 DECOMPILED
#include "sh2.h"

/* Opens/loads a resource and caches the handle in the record:
 *   h = FUN_060b4c60(p[3], 4, p[2], 0x2000);   (r7 = pool word 0x06006A6E,
 *                                               r5 = `mov #4,r5`)
 *   p[1] = h;                                  (store runs in the `bf/s`
 *                                               delay slot, i.e. always)
 *   if (h == 0) { *(u16 *)(p + 0x10) = 1; return -1; }
 *   p[0] = p[2];
 *   return p[1];
 * p[3] is at +0x0C and p[2] at +0x08; the word at +0x10 (a flag/status) is
 * written only on failure. -1 is the failure code, 0x2000 a mode/flag word;
 * neither is confirmed. */
extern s32 FUN_060b4c60(s32 a, s32 b, s32 c, s32 d);

s32 FUN_06006a02(u8 *p)
{
    s32 h = FUN_060b4c60(*(volatile s32 *)(p + 0x0c), 4,
                         *(volatile s32 *)(p + 0x08), 0x2000);

    *(volatile s32 *)(p + 0x04) = h;
    if (h == 0) {
        *(volatile u16 *)(p + 0x10) = 1;
        return -1;
    }
    *(volatile s32 *)(p + 0x00) = *(volatile s32 *)(p + 0x08);
    return h;
}

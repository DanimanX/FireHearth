/* Translation unit tu_060bb378 (0x060BB378..0x060BB450, 216 bytes)
 *
 * Stream/buffer state helpers and status-code wrapper calling FUN_060bc0fc.
 * Also includes the two unlabeled retail functions at 0x060BB386 (14B) and
 * 0x060BB3A0 (12B) so that FUN_060bb394 keeps its 4-byte-aligned entry and
 * matches byte-for-byte under Hitachi SHC 5.0r32.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060bb378 (14B): DECOMPILED (86%; SHC 5.0 hoists `mov #0,r1`
 *     between the two loads instead of reusing r3 after `add`).
 *   - FUN_060bb394 (12B): MATCHING (byte-identical).
 *   - FUN_060bb3ac (142B): DECOMPILED (75%; identical logic, register
 *     frame, and switch cases; SHC 5.0 places the switch dispatch chain
 *     before the case epilogues rather than jumping over them).
 */
#include "sh2.h"

#define G_060C46C8 (*(u32 **)0x060C46C8)

extern s32 FUN_060bc0fc(void *ctx, void *arg);

/* ROM 0x060BB378 */
// @func 0x060BB378 DECOMPILED
void FUN_060bb378(u32 *dst, volatile u32 *src)
{
    dst[2] += src[2];
    src[4] = 0;
}

/* ROM 0x060BB386 (unlisted in config/symbols.txt; 14 bytes) */
void FUN_060bb386(u32 *p, u32 *a, u32 *b, u32 *c)
{
    *a = p[0];
    *b = p[1];
    *c = p[11];
}

/* ROM 0x060BB394 */
// @func 0x060BB394 MATCHING
void FUN_060bb394(u32 *p, u32 a, u32 b, u32 c)
{
    p[0] = a;
    p[1] = b;
    p[11] = c;
    p[2] = 0;
}

/* ROM 0x060BB3A0 (unlisted in config/symbols.txt; 12 bytes) */
void FUN_060bb3a0(u32 *p, u32 a, u32 b)
{
    u32 *q = p + 27;

    q[9] = b;
    q[10] = a;
    q[14] = 4;
}

/* ROM 0x060BB3AC */
// @func 0x060BB3AC DECOMPILED
s32 FUN_060bb3ac(void *arg)
{
    s32 ret;

    G_060C46C8[49] &= ~1u;
    ret = FUN_060bc0fc(&G_060C46C8[51], arg);
    if (ret == 0) {
        G_060C46C8[49] |= 1u;
    }

    switch (ret) {
    case 0:
        return 0;
    case -13:
        return -23;
    case -14:
        return -2;
    case -15:
        return -3;
    case -16:
        return -25;
    default:
        return -1;
    }
}

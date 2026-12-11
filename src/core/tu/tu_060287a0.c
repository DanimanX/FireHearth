/* Translation unit tu_060287a0 (0x060287A0..0x060288F8, 344 bytes)
 *
 * Cutscene/stage resource loader, shutdown helper, and 45-degree fixed-point
 * 2D point rotation helper.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060287a0 (166B): DECOMPILED (63%; SHC folds fixed-address array
 *                                      stores to 0x0609CCC0+i into individual
 *                                      pool literals and emits unrelocated
 *                                      __divls/__modls helpers)
 *   - FUN_06028846  (40B): DECOMPILED (85%; retail linker relaxed call to
 *                                      FUN_060292e0 into bsr)
 *   - FUN_0602886e  (82B): DECOMPILED (74%; exact 82B / 41-insn body, minor
 *                                      SHC 5.0r32 scheduling/regalloc diff)
 */
#include "sh2.h"

extern void FUN_06019a5a(void);
extern void FUN_06006938(void);
extern void FUN_06006830(void);
extern void FUN_060292e0(void);
extern void FUN_060b1b94(void);

#define CALL_06019A5A ((s16 (*)(void))(void *)FUN_06019a5a)
#define CALL_06006938 ((void (*)(s32))(void *)FUN_06006938)
#define CALL_06006830 ((s32 (*)(u8 *, s32))(void *)FUN_06006830)
#define CALL_060292E0 ((void (*)(s32))(void *)FUN_060292e0)
#define CALL_060B1B94 ((s32 (*)(s32, s32))(void *)FUN_060b1b94)

#define G_060A1744 (*(s32 *)0x060A1744)
#define G_060A1748 (*(s32 *)0x060A1748)
#define G_060BFBCC (*(s16 *)0x060BFBCC)
#define G_0609CCC0 ((u8 *)0x0609CCC0)
#define G_0609CCD0 (*(s16 *)0x0609CCD0)
#define G_0609BF70 (*(s32 *)0x0609BF70)
#define G_0609BF74 (*(s32 *)0x0609BF74)

typedef struct {
    s32 x;
    s32 y;
} Vec2L;

/* ROM 0x060287A0 */
// @func 0x060287A0 DECOMPILED
void FUN_060287a0(s16 id)
{
    if (id == -1) {
        id = CALL_06019A5A();
    }
    if (id == -1) {
        return;
    }
    if (G_060A1744 == id) {
        return;
    }
    if (G_060A1744 != -1) {
        CALL_06006938(G_060A1748);
    }

    G_060A1744 = id;

    G_0609CCC0[0] = 'S';
    G_0609CCC0[1] = (u8)(G_060BFBCC / 10 + '0');
    G_0609CCC0[2] = (u8)(G_060BFBCC % 10 + '0');
    G_0609CCC0[3] = '_';
    G_0609CCC0[4] = (u8)(id / 10 + '0');
    G_0609CCC0[5] = (u8)(id % 10 + '0');
    G_0609CCC0[6] = '.';
    G_0609CCC0[7] = 'C';
    G_0609CCC0[8] = 'U';
    G_0609CCC0[9] = 'T';
    G_0609CCC0[10] = '\0';

    G_0609BF70 = 0;
    G_0609BF74 = 0;
    G_060A1748 = CALL_06006830(G_0609CCC0, 0);
}

/* ROM 0x06028846 */
// @func 0x06028846 DECOMPILED
void FUN_06028846(void)
{
    if (G_0609CCD0 == 1) {
        CALL_060292E0(2);
    }
    if (G_060A1744 != -1) {
        CALL_06006938(G_060A1748);
    }
    G_060A1744 = -1;
}

/* ROM 0x0602886E */
// @func 0x0602886E DECOMPILED
void FUN_0602886e(s32 x0, s32 y0, s32 x1, s32 y1, Vec2L *out)
{
    Vec2L tmp;
    s32 dy;
    s32 dx;

    dy = y1 - y0;
    dx = x0 - x1;
    tmp.x = CALL_060B1B94(dx - dy, 0x0000B505) + x0;
    tmp.y = CALL_060B1B94(dx + dy, 0x0000B505) + y0;
    *out = tmp;
}

/* Translation unit tu_0603c188 (0x0603C188..0x0603C2A0, 280 bytes)
 *
 * UI/menu slide-in/out animation step handlers sharing the literal pool at
 * 0x0603C276..0x0603C2A0.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - Exact 280-byte TU layout and all 11 pool entries (2x s16 + 9x u32) in
 *     exact retail order.
 *   - FUN_0603c1e0 (28B): MATCHING (byte-identical).
 *   - FUN_0603c22c (34B): MATCHING (byte-identical).
 *   - FUN_0603c24e (40B): DECOMPILED (40B body is 100% byte-identical; only
 *     the 2-byte alignment pad at 0x0603C27A between s16 and u32 pool entries
 *     is 0x0000 in gas vs 0xFFFF in retail).
 *   - FUN_0603c188 (44B), FUN_0603c1b4 (44B), FUN_0603c1fc (48B): DECOMPILED
 *     (exact sizes; minor scheduling/register differences due to compile-time
 *     constant addresses vs extern linker symbols).
 */
#include "sh2.h"

extern void FUN_0602c84c(void);

#define G_060A4CF4 (*(s16 *)0x060A4CF4)
#define G_060A4CF6 (*(s16 *)0x060A4CF6)
#define G_060A4D08 (*(s16 *)0x060A4D08)
#define G_060A4D54 (*(s16 *)0x060A4D54)
#define G_060A4D56 (*(volatile s16 *)0x060A4D56)
#define G_060A4D5A (*(volatile s16 *)0x060A4D5A)
#define G_060A4D60 (*(s16 *)0x060A4D60)
#define G_060A4D64 (*(s16 *)0x060A4D64)

#define CALL_0602C84C ((void (*)(s32, s32, s32))(void *)FUN_0602c84c)

/* ROM 0x0603C188 */
// @func 0x0603C188 DECOMPILED
void FUN_0603c188(void)
{
    if (G_060A4D54 >= 8) {
        G_060A4CF4 = 19;
    } else {
        G_060A4D54 = G_060A4D54 + 16;
        G_060A4D56 = G_060A4D56 + 16;
        G_060A4D5A -= 16;
    }
}

/* ROM 0x0603C1B4 */
// @func 0x0603C1B4 DECOMPILED
void FUN_0603c1b4(void)
{
    if (G_060A4D54 <= -200) {
        G_060A4CF4 = 4;
    } else {
        G_060A4D54 = G_060A4D54 - 16;
        G_060A4D56 = G_060A4D56 - 16;
        G_060A4D5A += 16;
    }
}

/* ROM 0x0603C1E0 */
// @func 0x0603C1E0 MATCHING
void FUN_0603c1e0(void)
{
    if (G_060A4D60 >= 16) {
        G_060A4CF4 = 22;
    } else {
        G_060A4D60 += 16;
    }
}

/* ROM 0x0603C1FC */
// @func 0x0603C1FC DECOMPILED
void FUN_0603c1fc(void)
{
    if (G_060A4D60 <= -192) {
        s32 flag = G_060A4D08;
        if (flag == 0) {
            G_060A4CF4 = 26;
            G_060A4CF6 = 5;
        } else {
            G_060A4CF4 = 4;
        }
    } else {
        G_060A4D60 -= 16;
    }
}

/* ROM 0x0603C22C */
// @func 0x0603C22C MATCHING
void FUN_0603c22c(void)
{
    if (G_060A4D64 >= 8) {
        G_060A4CF4 = 25;
        CALL_0602C84C(0, 0, 0);
    } else {
        G_060A4D64 += 16;
    }
}

/* ROM 0x0603C24E */
// @func 0x0603C24E MATCHING
void FUN_0603c24e(void)
{
    if (G_060A4D64 <= -200) {
        G_060A4CF4 = 23;
        G_060A4CF6 = 4;
        CALL_0602C84C(0, 1, 0);
    } else {
        G_060A4D64 -= 16;
    }
}

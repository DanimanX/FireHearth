/* Translation unit tu_0603c064 (0x0603C064..0x0603C188, 292 bytes)
 *
 * UI/menu slide-in/out animation step handlers sharing the literal pool at
 * 0x0603C152..0x0603C188.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - Exact 292-byte TU layout and all 14 pool entries (1x s16 + 13x u32) in
 *     exact retail order.
 *   - FUN_0603c0a8 (28B): MATCHING (byte-identical).
 *   - FUN_0603c0fc (26B): MATCHING (byte-identical).
 *   - FUN_0603c064 (68B), FUN_0603c0c4 (56B), FUN_0603c116 (60B): DECOMPILED
 *     (exact sizes; minor scheduling/register differences due to compile-time
 *     constant addresses vs extern linker symbols).
 */
#include "sh2.h"

extern void FUN_0602c84c(void);

#define G_060A4CF4 (*(volatile s16 *)0x060A4CF4)
#define G_060A4CF6 (*(volatile s16 *)0x060A4CF6)
#define G_060A4D08 (*(s16 *)0x060A4D08)
#define G_060A4D20 (*(s32 *)0x060A4D20)
#define G_060A4D2C (*(volatile s16 *)0x060A4D2C)
#define G_060A4D30 (*(volatile s16 *)0x060A4D30)
#define G_060A4D32 (*(volatile s16 *)0x060A4D32)
#define G_060A4D36 (*(s16 *)0x060A4D36)
#define G_060A4D3A (*(volatile s16 *)0x060A4D3A)
#define G_060A4D3E (*(volatile s16 *)0x060A4D3E)
#define G_060A4D4A (*(s16 *)0x060A4D4A)
#define G_060A4D50 (*(s16 *)0x060A4D50)

#define CALL_0602C84C ((void (*)(s32, s32, s32))(void *)FUN_0602c84c)

/* ROM 0x0603C064 */
// @func 0x0603C064 DECOMPILED
void FUN_0603c064(void)
{
    if (G_060A4D36 <= 32) {
        G_060A4CF4 = 6;
    } else {
        G_060A4D2C += 16;
        G_060A4D30 = G_060A4D30 + 16;
        G_060A4D32 -= 16;
        G_060A4D36 = G_060A4D36 - 16;
        G_060A4D3A = G_060A4D3A - 16;
        G_060A4D3E += 16;
    }
}

/* ROM 0x0603C0A8 */
// @func 0x0603C0A8 MATCHING
void FUN_0603c0a8(void)
{
    if (G_060A4D4A >= 16) {
        G_060A4CF4 = 13;
    } else {
        G_060A4D4A += 16;
    }
}

/* ROM 0x0603C0C4 */
// @func 0x0603C0C4 DECOMPILED
void FUN_0603c0c4(void)
{
    if (G_060A4D4A <= -192) {
        s32 flag = G_060A4D08;
        if (flag == 0) {
            G_060A4CF4 = 17;
            G_060A4CF6 = 2;
            CALL_0602C84C(0, 0, 0);
        } else {
            G_060A4CF4 = 4;
        }
    } else {
        G_060A4D4A -= 16;
    }
}

/* ROM 0x0603C0FC */
// @func 0x0603C0FC MATCHING
void FUN_0603c0fc(void)
{
    if (G_060A4D50 >= 16) {
        G_060A4CF4 = 16;
    } else {
        G_060A4D50 = G_060A4D50 + 16;
    }
}

/* ROM 0x0603C116 */
// @func 0x0603C116 DECOMPILED
void FUN_0603c116(void)
{
    s16 v = G_060A4D50;
    if (v <= -192) {
        if (G_060A4D20 > 0) {
            G_060A4CF4 = 14;
            G_060A4CF6 = 1;
            CALL_0602C84C(0, 1, 0);
        } else {
            G_060A4CF4 = 4;
            G_060A4CF6 = 6;
        }
    } else {
        G_060A4D50 = v - 16;
    }
}

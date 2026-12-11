/* Translation unit tu_0603f050 (0x0603F050..0x0603F15C, 268 bytes)
 *
 * Screen/fade wait loops and low-WRAM offset table lookup sharing the literal
 * pool at 0x0603F128..0x0603F15C.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_0603f050 (66B): DECOMPILED (88%; retail calls external 0x0603F1F6
 *     and 0x0603F2D4 via linker-relaxed bsr rather than mov.l+jsr).
 *   - FUN_0603f092 (40B), FUN_0603f0ba (40B): DECOMPILED (85%; -speed
 *     duplicates the while-loop header instead of emitting bra+body+check).
 *   - FUN_0603f0e2 (70B): DECOMPILED (61%; calls __modls for a % 2 as in
 *     retail, but SHC 5.0r32 keeps the remainder in a register and uses
 *     post-increment @r6+ in the sum loop).
 */
#include "sh2.h"

extern void FUN_0603f1f6(void);
extern void FUN_0603f2d4(void);
extern void FUN_060043da(void);
extern void FUN_060aeb48(void);
extern void FUN_0600612c(void);
extern void FUN_0600613c(void);
extern void FUN_06006134(void);
extern void FUN_06006144(void);
extern void FUN_060a9a4a(void);

#define G_060A13D2 (*(u16 *)0x060A13D2)
#define G_002C3220 ((u32 *)0x002C3220)
#define G_06074888 (*(u32 *)0x06074888)

#define CALL_0603F1F6 ((void (*)(void))(void *)FUN_0603f1f6)
#define CALL_0603F2D4 ((void (*)(void))(void *)FUN_0603f2d4)
#define CALL_060043DA ((void (*)(void))(void *)FUN_060043da)
#define CALL_060AEB48 ((void (*)(void))(void *)FUN_060aeb48)
#define CALL_0600612C ((void (*)(void))(void *)FUN_0600612c)
#define CALL_0600613C ((s32 (*)(void))(void *)FUN_0600613c)
#define CALL_06006134 ((void (*)(void))(void *)FUN_06006134)
#define CALL_06006144 ((s32 (*)(void))(void *)FUN_06006144)
#define CALL_060A9A4A ((void (*)(u32, u32))(void *)FUN_060a9a4a)

void FUN_0603f092(void);

/* ROM 0x0603F050 */
// @func 0x0603F050 DECOMPILED
void FUN_0603f050(void)
{
    u16 v;

    CALL_0603F1F6();
    CALL_0603F2D4();
    FUN_0603f092();

    do {
        CALL_060AEB48();
        CALL_060043DA();
        v = G_060A13D2;
    } while ((v & 0x0080) == 0 && (v & 0x0010) == 0);
}

/* ROM 0x0603F092 */
// @func 0x0603F092 DECOMPILED
void FUN_0603f092(void)
{
    CALL_0600612C();
    while (CALL_0600613C() != 1)
        CALL_060AEB48();
}

/* ROM 0x0603F0BA */
// @func 0x0603F0BA DECOMPILED
void FUN_0603f0ba(void)
{
    CALL_06006134();
    while (CALL_06006144() != 1)
        CALL_060AEB48();
}

/* ROM 0x0603F0E2 */
// @func 0x0603F0E2 DECOMPILED
void FUN_0603f0e2(s16 a, s16 b)
{
    s32 n;
    s32 i;
    u32 sum = 0;

    {
        volatile s16 rem = a % 2;
        s16 r = rem;
        n = b + r;
        if (r != 0)
            n += 2;
    }

    for (i = 0; i < n; i++)
        sum += G_002C3220[i];

    CALL_060A9A4A(G_06074888, 0x002C3238u + sum);
}

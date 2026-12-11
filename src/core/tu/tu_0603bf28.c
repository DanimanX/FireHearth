/* Translation unit tu_0603bf28 (0x0603BF28..0x0603C064, 316 bytes)
 *
 * UI/menu slide-in/out animation step handlers sharing the literal pool at
 * 0x0603C040..0x0603C064.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_0603bf28 (106B), FUN_0603bf92 (68B), FUN_0603bfd6 (106B): DECOMPILED
 *     (retail FUN_0603bf28 and FUN_0603bfd6 emit `bsr 0x0603B098`, which requires
 *     linker relaxation or same-TU definition; standalone TU emits `jsr @rN`
 *     with an extra pool literal, and compile-time constant addresses cause
 *     minor register/scheduling differences vs extern linker symbols).
 */
#include "sh2.h"

extern void FUN_0603b098(void);

#define G_060A4CF4 (*(s16 *)0x060A4CF4)
#define G_060A4D2C (*(s16 *)0x060A4D2C)
#define G_060A4D30 (*(s16 *)0x060A4D30)
#define G_060A4D32 (*(s16 *)0x060A4D32)
#define G_060A4D36 (*(s16 *)0x060A4D36)
#define G_060A4D3A (*(s16 *)0x060A4D3A)
#define G_060A4D3E (*(s16 *)0x060A4D3E)

#define CALL_0603B098 ((void (*)(void))(void *)FUN_0603b098)

/* ROM 0x0603BF28 */
// @func 0x0603BF28 DECOMPILED
void FUN_0603bf28(void)
{
    if (G_060A4D36 >= 368) {
        CALL_0603B098();
        G_060A4D32 = G_060A4D32 - 672;
        G_060A4D36 = G_060A4D36 - 672;
        G_060A4D3A = G_060A4D3A - 672;
        G_060A4CF4 = 10;
    } else {
        G_060A4D2C = G_060A4D2C - 16;
        G_060A4D30 = G_060A4D30 - 16;
        G_060A4D32 = G_060A4D32 + 16;
        G_060A4D36 = G_060A4D36 + 16;
        G_060A4D3A = G_060A4D3A + 16;
        G_060A4D3E = G_060A4D3E - 16;
    }
}

/* ROM 0x0603BF92 */
// @func 0x0603BF92 DECOMPILED
void FUN_0603bf92(void)
{
    if (G_060A4D36 >= 32) {
        G_060A4CF4 = 6;
    } else {
        G_060A4D2C = G_060A4D2C + 16;
        G_060A4D30 = G_060A4D30 + 16;
        G_060A4D32 = G_060A4D32 + 16;
        G_060A4D36 = G_060A4D36 + 16;
        G_060A4D3A = G_060A4D3A + 16;
        G_060A4D3E = G_060A4D3E + 16;
    }
}

/* ROM 0x0603BFD6 */
// @func 0x0603BFD6 DECOMPILED
void FUN_0603bfd6(void)
{
    if (G_060A4D36 <= -304) {
        CALL_0603B098();
        G_060A4D32 = G_060A4D32 + 672;
        G_060A4D36 = G_060A4D36 + 672;
        G_060A4D3A = G_060A4D3A + 672;
        G_060A4CF4 = 12;
    } else {
        G_060A4D2C = G_060A4D2C - 16;
        G_060A4D30 = G_060A4D30 - 16;
        G_060A4D32 = G_060A4D32 - 16;
        G_060A4D36 = G_060A4D36 - 16;
        G_060A4D3A = G_060A4D3A - 16;
        G_060A4D3E = G_060A4D3E - 16;
    }
}

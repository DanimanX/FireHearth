/* ROM 0x0603C2A0 */
// @func 0x0603C2A0 DECOMPILED
#include "sh2.h"

#define G_060A4D2A (*(s16 *)0x060A4D2A)
#define G_060A4CF4 (*(s16 *)0x060A4CF4)
#define G_060A4D2E (*(s16 *)0x060A4D2E)
#define G_060A4D34 (*(s16 *)0x060A4D34)
#define G_060A4D38 (*(s16 *)0x060A4D38)
#define G_060A4D3A (*(s16 *)0x060A4D3A)
#define G_060A4D3E (*(s16 *)0x060A4D3E)
#define G_060A4D42 (*(s16 *)0x060A4D42)
#define G_060A4D48 (*(s16 *)0x060A4D48)

void FUN_0603c2a0(void)
{
    s16 delta = 16;
    s16 value;

    if (G_060A4D2A >= delta) {
        G_060A4CF4 = 6;
    } else {
        value = G_060A4D2A + delta;
        G_060A4D2A = value;
    }

    value = G_060A4D2E - delta;
    G_060A4D2E = value;

    value = G_060A4D34 + delta;
    G_060A4D34 = value;

    value = G_060A4D38 + delta;
    G_060A4D38 = value;

    value = G_060A4D3A - delta;
    G_060A4D3A = value;

    value = G_060A4D3E + delta;
    G_060A4D3E = value;

    value = G_060A4D42 - delta;
    G_060A4D42 = value;

    value = G_060A4D48 - delta;
    G_060A4D48 = value;
}

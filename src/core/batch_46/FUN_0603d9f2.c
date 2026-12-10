/* ROM 0x0603D9F2 */
// @func 0x0603D9F2 DECOMPILED
#include "sh2.h"

extern void FUN_0603bdbc(s32 x, s32 y, s32 icon);

#define G_060A4D52 (*(volatile s16 *)0x060A4D52)
#define G_060A4D54 (*(volatile s16 *)0x060A4D54)
#define G_060BFC34 ((volatile u8 *)0x060BFC34)

void FUN_0603d9f2(void)
{
    s32 i;
    s32 extra;
    s32 x;
    s32 y;

    for (i = 0; i < 14; i++) {
        if (G_060BFC34[i] == 0) {
            continue;
        }

        if (i < 7) {
            if (i >= 1 && i <= 3 && G_060BFC34[i] == 2) {
                extra = 13;
            } else {
                extra = 0;
            }
            x = (s32)G_060A4D52 + (i << 5) + 16;
            y = (s32)G_060A4D54 + 16;
        } else {
            if (i == 12 && G_060BFC34[i] == 2) {
                extra = 5;
            } else {
                extra = 0;
            }
            x = (s32)G_060A4D52 + ((i - 7) << 5) + 16;
            y = (s32)G_060A4D54 + 48;
        }

        FUN_0603bdbc(x, y, i + extra + 39);
    }
}

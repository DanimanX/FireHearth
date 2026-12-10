/* ROM 0x0601D280 */
// @func 0x0601D280 DECOMPILED
#include "sh2.h"

extern s32 FUN_0603f76e(void);
extern s32 FUN_0601d930(u8 *item);
extern s32 FUN_0601d9e4(u8 *item);
extern s32 FUN_0601da8e(u8 *item);
extern void FUN_0604162a(s32 id);
extern s32 FUN_0600613c(void);
extern void FUN_0600603e(void);
extern void FUN_06030e88(void);

void FUN_0601d280(void)
{
    u8 **active_ptr;
    s16 count;
    u8 *player;
    s8 pstate;
    u8 area;
    u8 **list;
    u8 *item;
    s32 a;
    s32 b;
    s32 c;

    if (*(s16 *)0x0607AF5E == -1) {
        return;
    }

    active_ptr = (u8 **)0x060A4928;
    count = *(s16 *)0x0609AD60;
    if (count != 0) {
        if (FUN_0603f76e() != 0) {
            return;
        }
        if (*(s16 *)0x060A48F0 != 0) {
            return;
        }

        player = *(u8 **)0x060A481C;
        pstate = *(s8 *)(player + 12);
        if (pstate == 8 || pstate == 10 || pstate == 14 || pstate == 11 || pstate == 12) {
            return;
        }

        if (*(s8 *)0x0609AB09 != 0) {
            area = *(u8 *)0x0609AB0A;
            if (area == 201 || area == 202 || area == 211 ||
                area == 212 || area == 220 || area == 221) {
                return;
            }
        }

        if (*active_ptr != 0) {
            return;
        }

        list = (u8 **)0x0609AC60;
        while (count-- != 0) {
            item = *list;
            a = FUN_0601d930(item);
            b = FUN_0601d9e4(item);
            c = FUN_0601da8e(item);

            if (*(s8 *)(item + 18) != -1 && a >= 1 && c == 1) {
                *(s8 *)0x060A4856 = 1;
            }
            if (a == 2) {
                a = 0;
            }

            if ((b * a) * c != 0) {
                if (a == 1) {
                    player = *(u8 **)0x060A481C;
                    FUN_0604162a((s32)*(s16 *)(item + 2) + (s32)*(s8 *)(player + 0xFB));
                    break;
                } else {
                    *active_ptr = item;
                    if (*(s16 *)(item + 2) >= 0) {
                        if (FUN_0600613c() == 0) {
                            FUN_0600603e();
                        }
                        break;
                    }
                }
            }
            list++;
        }
    }

    if (*active_ptr == 0 && *(s8 *)0x0609AD69 != 0) {
        FUN_06030e88();
        *(s8 *)0x0609AD69 = 0;
    }
}

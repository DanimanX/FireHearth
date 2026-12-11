/* Translation unit tu_0603bdbc (0x0603BDBC..0x0603BF28, 364 bytes)
 *
 * UI sprite/quad draw wrappers and scroll animation step handlers sharing the
 * literal pool at 0x0603BEEE..0x0603BF28.
 */
#include "sh2.h"

extern void FUN_060b0514(void);
extern void FUN_060b0940(void);

typedef struct {
    s16 x;
    s16 y;
} Point2D;

#define G_060A4CC8 (*(s16 *)0x060A4CC8)
#define G_060A4CF4 (*(s16 *)0x060A4CF4)
#define G_060A4CF6 (*(s16 *)0x060A4CF6)
#define G_060A4D2A (*(volatile s16 *)0x060A4D2A)
#define G_060A4D2E (*(volatile s16 *)0x060A4D2E)
#define G_060A4D34 (*(volatile s16 *)0x060A4D34)
#define G_060A4D38 (*(volatile s16 *)0x060A4D38)
#define G_060A4D3A (*(volatile s16 *)0x060A4D3A)
#define G_060A4D3E (*(volatile s16 *)0x060A4D3E)
#define G_060A4D42 (*(volatile s16 *)0x060A4D42)

#define CALL_060B0514 ((void (*)(s32, s32, s32, s32, s32, Point2D *, s32))(void *)FUN_060b0514)
#define CALL_060B0940 ((void (*)(s32, s32, s32, s32, s32, Point2D *, s32))(void *)FUN_060b0940)

/* ROM 0x0603BDBC */
// @func 0x0603BDBC DECOMPILED
void FUN_0603bdbc(s16 x, s16 y, s16 z)
{
    Point2D pt;

    pt.x = x;
    pt.y = y;
    CALL_060B0514(0x03BF, 0, 0x0080, 0xFFFF, G_060A4CC8 + z, &pt, 0xFFFF);
}

/* ROM 0x0603BDF4 */
// @func 0x0603BDF4 DECOMPILED
void FUN_0603bdf4(s16 x1, s16 x2, s16 y1, s16 y2, s16 z)
{
    Point2D rect[4];

    rect[0].x = x1;
    rect[0].y = y1;
    rect[1].x = x2;
    rect[1].y = y1;
    rect[2].x = x2;
    rect[2].y = y2;
    rect[3].x = x1;
    rect[3].y = y2;
    CALL_060B0940(0x03BF, 0, 0x0080, 0xFFFF, G_060A4CC8 + z, rect, 0xFFFF);
}

/* ROM 0x0603BE50 */
// @func 0x0603BE50 DECOMPILED
void FUN_0603be50(void)
{
    if (G_060A4D2A >= 16) {
        G_060A4CF4 = 6;
    } else {
        G_060A4D2A += 16;
        G_060A4D2E -= 16;
        G_060A4D34 += 16;
        G_060A4D38 += 16;
        G_060A4D3A -= 16;
        G_060A4D3E += 16;
        G_060A4D42 -= 16;
    }
}

/* ROM 0x0603BE9C */
// @func 0x0603BE9C DECOMPILED
void FUN_0603be9c(void)
{
    if (G_060A4D2A <= -192) {
        G_060A4CF4 = 5;
        G_060A4CF6 = 6;
    } else {
        G_060A4D2A -= 16;
        G_060A4D2E += 16;
        G_060A4D34 -= 16;
        G_060A4D38 -= 16;
        G_060A4D3A += 16;
        G_060A4D3E -= 16;
        G_060A4D42 += 16;
    }
}

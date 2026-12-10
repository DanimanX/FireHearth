/* Translation unit tu_06040044 (0x06040044..0x0604029C, 600 bytes)
 *
 * Text window lifecycle, scrolling, and cursor helpers (including unlisted
 * helpers at 0x0604025A and 0x0604026A) sharing the 8-word literal pool at
 * 0x0604027C..0x0604029C.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_06040044 (110B): DECOMPILED (72% of 55 insns; SHC 5.0 loop inversion)
 *   - FUN_060400b2  (88B): DECOMPILED (58% of 44 insns; SHC 5.0 loop inversion)
 *   - FUN_0604010a  (58B): DECOMPILED (68% of 28 insns; exact 58B size)
 *   - FUN_06040144 (188B): DECOMPILED (50% of 94 insns; SHC 5.0 loop inversion)
 *   - FUN_06040200  (10B): DECOMPILED (80% of 5 insns; exact 10B size)
 *   - FUN_0604020a  (46B): DECOMPILED (91% of 23 insns; exact 46B size)
 *   - FUN_06040238  (34B): DECOMPILED (94% of 17 insns; exact 34B size)
 */
#include "sh2.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Entry060a5e0c;

#define G_0607A87D (*(u8  *)0x0607A87D)
#define G_060A48F9 (*(s8  *)0x060A48F9)
#define G_060A5E0C ((Entry060a5e0c *)0x060A5E0C)
#define G_060A694C (*(s16 *)0x060A694C)
#define G_060A6958 (*(u8 **)0x060A6958)

extern void FUN_06005b24(void);
extern void FUN_0602c84c(s32 a1, s32 a2, s32 a3);
extern void FUN_0603f634(u8 *win);
extern void FUN_0603f664(u8 *rect, s32 step, s32 total);
extern void FUN_0603f720(u8 *win);
extern void FUN_06040fb4(void);
extern void FUN_0604029c(u8 *win, s16 ch, s16 w, s16 h);

void FUN_0604010a(u8 *win);
void FUN_06040144(u8 *win, s16 amount);
void FUN_0604020a(u8 *win);

/* ROM 0x06040044 */
// @func 0x06040044 DECOMPILED
void FUN_06040044(u8 *win)
{
    s16 i;

    FUN_0603f720(win);
    FUN_06040fb4();
    if ((s8)win[0] < 2) {
        if ((s8)win[0] == 1)
            FUN_0602c84c(0, 1, 1);
        for (i = 10; i > 0; i--) {
            FUN_0603f664(win + 4, i, 10);
            FUN_06005b24();
        }
    }
    FUN_0604010a(win);
    win[0] = 0xFF;
    G_060A694C--;
}

/* ROM 0x060400B2 */
// @func 0x060400B2 DECOMPILED
void FUN_060400b2(u8 *win, s16 count)
{
    s16 i = count;

    if (i < 0)
        i = -i;

    while (i != 0) {
        if (G_060A48F9 != 0)
            break;
        if (win[3] != 0)
            break;
        FUN_06005b24();
        FUN_0603f634(win);
        if (count > 0 && win[2] != 0)
            break;
        i--;
    }
}

/* ROM 0x0604010A */
// @func 0x0604010A DECOMPILED
void FUN_0604010a(u8 *win)
{
    s16 n = *(s16 *)(win + 28);
    u8 *src = win + 35;

    while (n != 0) {
        n--;
        *G_060A6958++ = *src++;
    }

    *(s16 *)(win + 28) = 0;
    *(s16 *)(win + 20) = 0;
    *(s16 *)(win + 22) = 0;

    if (win[34] == 0)
        FUN_06005b24();
}

/* ROM 0x06040144 */
// @func 0x06040144 DECOMPILED
void FUN_06040144(u8 *win, s16 amount)
{
    s16 val;
    s16 step;
    s16 rem;
    u8 *ptr;
    s16 id;

    val = *(s16 *)(win + 22) - amount;
    *(s16 *)(win + 22) = val;
    if (val < 0)
        *(s16 *)(win + 22) = 0;

    while (amount > 0) {
        if (G_060A48F9 != 0)
            break;
        if (win[3] != 0)
            break;

        step = (amount > 2) ? 2 : amount;
        ptr = win + 35;
        rem = *(s16 *)(win + 28);

        while (rem != 0) {
            id = *ptr++;
            G_060A5E0C[id].h -= step;
            rem--;

            if (G_060A5E0C[id].h < 0) {
                *G_060A6958++ = (u8)id;
                *(s16 *)(win + 28) -= 1;
                *(--ptr) = win[35 + *(s16 *)(win + 28)];
            } else {
                G_060A5E0C[id].y -= step;
            }
        }

        FUN_06005b24();
        FUN_0603f634(win);
        amount -= 2;
    }
}

/* ROM 0x06040200 */
// @func 0x06040200 DECOMPILED
void FUN_06040200(u8 *win)
{
    *(s16 *)(win + 20) = 0;
    G_0607A87D = 0;
}

/* ROM 0x0604020A */
// @func 0x0604020A DECOMPILED
void FUN_0604020a(u8 *win)
{
    Entry060a5e0c *r = (Entry060a5e0c *)(win + 4);
    s16 n = *(s16 *)(win + 22) + r->y + *(s16 *)(win + 30) - r->h - 1;

    if (n > 0)
        FUN_06040144(win, n);
}

/* ROM 0x06040238 */
// @func 0x06040238 DECOMPILED
void FUN_06040238(u8 *win)
{
    FUN_0604020a(win);
    *(s16 *)(win + 20) = 0;
    *(s16 *)(win + 22) += *(s16 *)(win + 30);
    G_0607A87D = 0;
}

/* ROM 0x0604025A (unlisted in symbols.txt) */
void FUN_0604025a(u8 *win, s16 x, s16 y)
{
    *(s16 *)(win + 20) = x;
    *(s16 *)(win + 22) = y;
    G_0607A87D = 0;
}

/* ROM 0x0604026A (unlisted in symbols.txt) */
void FUN_0604026a(u8 *win, s16 ch)
{
    FUN_0604029c(win, ch, *(s16 *)(win + 24), *(s16 *)(win + 26));
}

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

extern void FUN_06005b24(void);
extern void FUN_0602c84c(void);
extern void FUN_0603f634(void);
extern void FUN_0603f664(void);
extern void FUN_0603f720(void);
extern void FUN_06040fb4(void);
extern void FUN_0604029c(void);

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Entry060a5e0c;

typedef struct {
    s8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    Entry060a5e0c rect;
    u8 pad0c[8];
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1a;
    s16 f1c;
    s16 f1e;
    u8 pad20[2];
    u8 f22;
    u8 f23[1];
} Win06040044;

#define G_0607A87D (*(u8  *)0x0607A87D)
#define G_060A48F9 (*(s8  *)0x060A48F9)
#define G_060A5E0C ((Entry060a5e0c *)0x060A5E0C)
#define G_060A694C (*(s16 *)0x060A694C)
#define G_060A6958 (*(u8 **)0x060A6958)

#define CALL_06005B24 ((void (*)(void))(void *)FUN_06005b24)
#define CALL_0602C84C ((void (*)(s32, s32, s32))(void *)FUN_0602c84c)
#define CALL_0603F634 ((void (*)(Win06040044 *))(void *)FUN_0603f634)
#define CALL_0603F664 ((void (*)(Entry060a5e0c *, s16, s16))(void *)FUN_0603f664)
#define CALL_0603F720 ((void (*)(Win06040044 *))(void *)FUN_0603f720)
#define CALL_06040FB4 ((void (*)(void))(void *)FUN_06040fb4)
#define CALL_0604029C ((void (*)(Win06040044 *, s16, s16, s16))(void *)FUN_0604029c)

void FUN_0604010a(Win06040044 *win);
void FUN_06040144(Win06040044 *win, s16 amount);
void FUN_0604020a(Win06040044 *win);

/* ROM 0x06040044 */
// @func 0x06040044 DECOMPILED
void FUN_06040044(Win06040044 *win)
{
    s16 i;

    CALL_0603F720(win);
    CALL_06040FB4();
    if (win->f00 < 2) {
        if (win->f00 == 1)
            CALL_0602C84C(0, 1, 1);
        for (i = 10; i > 0; i--) {
            CALL_0603F664(&win->rect, i, 10);
            CALL_06005B24();
        }
    }
    FUN_0604010a(win);
    win->f00 = (s8)0xFF;
    G_060A694C--;
}

/* ROM 0x060400B2 */
// @func 0x060400B2 DECOMPILED
void FUN_060400b2(Win06040044 *win, s16 count)
{
    s16 i = count;

    if (i < 0)
        i = -i;

    while (i != 0) {
        if (G_060A48F9 != 0)
            break;
        if (win->f03 != 0)
            break;
        CALL_06005B24();
        CALL_0603F634(win);
        if (count > 0 && win->f02 != 0)
            break;
        i--;
    }
}

/* ROM 0x0604010A */
// @func 0x0604010A DECOMPILED
void FUN_0604010a(Win06040044 *win)
{
    s32 n = win->f1c;
    u8 *src = win->f23;

    goto check;
    do {
        n--;
        *G_060A6958++ = *src++;
check:;
    } while (n != 0);

    win->f1c = 0;
    win->f14 = 0;
    win->f16 = 0;

    if (win->f22 == 0)
        CALL_06005B24();
}

/* ROM 0x06040144 */
// @func 0x06040144 DECOMPILED
void FUN_06040144(Win06040044 *win, s16 amount)
{
    s16 step;
    s32 rem;
    u8 *ptr;
    s16 id;
    s16 h;

    win->f16 -= amount;
    if (win->f16 < 0)
        win->f16 = 0;

    while (amount > 0) {
        if (G_060A48F9 != 0)
            break;
        if (win->f03 != 0)
            break;

        step = amount;
        if (step > 2)
            step = 2;
        ptr = win->f23;
        rem = win->f1c;

        while (rem != 0) {
            id = *ptr++;
            h = G_060A5E0C[id].h - step;
            G_060A5E0C[id].h = h;
            rem--;

            if (h < 0) {
                *G_060A6958++ = (u8)id;
                *(--ptr) = win->f23[--win->f1c];
            } else {
                G_060A5E0C[id].y -= step;
            }
        }

        CALL_06005B24();
        CALL_0603F634(win);
        amount -= 2;
    }
}

/* ROM 0x06040200 */
// @func 0x06040200 DECOMPILED
void FUN_06040200(Win06040044 *win)
{
    win->f14 = 0;
    G_0607A87D = 0;
}

/* ROM 0x0604020A */
// @func 0x0604020A DECOMPILED
void FUN_0604020a(Win06040044 *win)
{
    Entry060a5e0c *r = &win->rect;
    s16 n = r->y + win->f16 + win->f1e - r->h - 1;

    if (n > 0)
        FUN_06040144(win, n);
}

/* ROM 0x06040238 */
// @func 0x06040238 DECOMPILED
void FUN_06040238(Win06040044 *win)
{
    FUN_0604020a(win);
    win->f14 = 0;
    win->f16 += win->f1e;
    G_0607A87D = 0;
}

/* ROM 0x0604025A (unlisted in symbols.txt) */
void FUN_0604025a(Win06040044 *win, s16 x, s16 y)
{
    win->f14 = x;
    win->f16 = y;
    G_0607A87D = 0;
}

/* ROM 0x0604026A (unlisted in symbols.txt) */
void FUN_0604026a(Win06040044 *win, s16 ch)
{
    CALL_0604029C(win, ch, win->f18, win->f1a);
}

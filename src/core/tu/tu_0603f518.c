/* Translation unit tu_0603f518 (0x0603F518..0x0603F7A4, 652 bytes)
 *
 * Window/rectangle geometry helpers, button-latch check, zoom animation
 * interpolation, wait loop, and status getter.
 */
#include "sh2.h"

extern void FUN_060b03a4(void);
extern void FUN_060b1c0c(void);
extern void FUN_06041174(void);
extern void FUN_06005b24(void);

typedef struct {
    s16 x;
    s16 y;
} Pt16;

typedef struct {
    Pt16 p[2];
} Rect16;

typedef struct {
    Rect16 r[2];
} RectPair;

typedef struct {
    s8 f0;
    s8 f1;
    s8 f2;
} LatchObj;

#define G_060A13D0 (*(volatile u16 *)0x060A13D0)
#define G_060A13D2 (*(volatile u16 *)0x060A13D2)
#define G_060A4920 (*(volatile u32 *)0x060A4920)
#define G_060A6962 (*(u16 *)0x060A6962)

#define CALL_060B03A4 ((void (*)(u32, u32, u32, Pt16 *, s16))(void *)FUN_060b03a4)
#define CALL_060B1C0C ((s32 (*)(s32))(void *)FUN_060b1c0c)
#define CALL_06041174 ((void (*)(void))(void *)FUN_06041174)
#define CALL_06005B24 ((void (*)(void))(void *)FUN_06005b24)

/* ROM 0x0603F518 */
// @func 0x0603F518 MATCHING
void FUN_0603f518(u32 a, u32 b, u32 c, const Rect16 *r, s16 x)
{
    Pt16 quad[4];
    const Pt16 *p1;

    quad[0] = r->p[0];
    p1 = &r->p[1];
    quad[2] = *p1;
    quad[1].x = p1->x;
    quad[1].y = r->p[0].y;
    quad[3].x = r->p[0].x;
    quad[3].y = p1->y;

    CALL_060B03A4(a, b, c, quad, x);
}

/* ROM 0x0603F56A */
// @func 0x0603F56A DECOMPILED
void FUN_0603f56a(Rect16 *dst, const RectPair *pair)
{
    const Pt16 *sp0 = &pair->r[0].p[0];
    const Pt16 *sp1 = &pair->r[0].p[1];
    const Pt16 *dp0 = &pair->r[1].p[0];
    const Pt16 *dp1 = &pair->r[1].p[1];
    Pt16 *out1 = &dst->p[1];
    s16 dx0 = dp0->x;
    s16 dy0 = dp0->y;
    s16 dw = (s16)(dp1->x - dx0 + 1);
    s16 dh = (s16)(dp1->y - dy0 + 1);
    s16 sw = (s16)(sp1->x - sp0->x + 1);
    s16 sh = (s16)(sp1->y - sp0->y + 1);

    dst->p[0].x = (s16)(((s32)dst->p[0].x * dw) / sw + dx0);
    dst->p[0].y = (s16)(((s32)dst->p[0].y * dh) / sh + dy0);
    out1->x = (s16)(((s32)(out1->x + 1) * (s32)dw) / sw + dx0);
    out1->y = (s16)(((s32)(out1->y + 1) * (s32)dh) / sh + dy0);

    if (dst->p[0].x < out1->x) {
        out1->x--;
    }
    if (dst->p[0].y < out1->y) {
        out1->y--;
    }
}

/* ROM 0x0603F634 */
// @func 0x0603F634 DECOMPILED
void FUN_0603f634(LatchObj *p)
{
    if (p->f1 > 0) {
        if (p->f2 != 0) {
            if ((G_060A13D0 & 0x70) == 0) {
                p->f2 = 0;
            }
        } else {
            if ((G_060A13D2 & 0x70) != 0) {
                p->f2 = 1;
            }
        }
    }
}

/* ROM 0x0603F664 */
// @func 0x0603F664 DECOMPILED
void FUN_0603f664(RectPair *rp, s16 cur, s16 total)
{
    s32 scale;
    s16 h;
    s16 w;
    s16 y0;
    s16 x0;

    scale = CALL_060B1C0C(((s32)cur * 0x005A0000) / (s32)total);

    h = (s16)((u32)(((s32)(rp->r[0].p[1].y - rp->r[0].p[0].y + 1) * scale) + 0x8000) >> 16);
    y0 = (s16)(((s32)(rp->r[0].p[1].y + rp->r[0].p[0].y + 1) / 2) - ((s32)h / 2));
    rp->r[1].p[0].y = y0;
    rp->r[1].p[1].y = (s16)(y0 + h - 1);

    w = (s16)((u32)(((s32)(rp->r[0].p[1].x - rp->r[0].p[0].x + 1) * scale) + 0x8000) >> 16);
    x0 = (s16)(((s32)(rp->r[0].p[1].x + rp->r[0].p[0].x + 1) / 2) - ((s32)w / 2));
    rp->r[1].p[0].x = x0;
    rp->r[1].p[1].x = (s16)(x0 + w - 1);
}

/* ROM 0x0603F720 */
// @func 0x0603F720 DECOMPILED
void FUN_0603f720(void)
{
    s32 i;

    CALL_06041174();
    if (G_060A4920 != 0 && (~G_060A13D0 & 0x70) != 0) {
        do {
            CALL_06005B24();
        } while (G_060A4920 != 0 && (~G_060A13D0 & 0x70) != 0);

        i = 30;
        goto loop_cond;
    loop_body:
        CALL_06005B24();
        i--;
    loop_cond:
        if (i != 0) {
            goto loop_body;
        }
    }
}

/* ROM 0x0603F76E */
// @func 0x0603F76E DECOMPILED
u32 FUN_0603f76e(void)
{
    return G_060A6962;
}

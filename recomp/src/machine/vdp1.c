/* FireHearth recomp: VDP1 (sprite / polygon processor), software reference renderer.
 *
 * Walks the command table in VRAM and draws into the back framebuffer (512x256, 16 bpp; 8 bpp
 * mode is stored the same way with byte pixels). Quads are rasterised the way the hardware
 * does it: lines stepped between the left (A-D) and right (B-C) edges, each line drawn with
 * an extra pixel on diagonal steps so that no holes appear. */
#include "saturn.h"

#include <stdlib.h>
#include <string.h>

static inline uint16_t vr16(const vdp1_t *v, uint32_t a) { a &= 0x7FFFE; return (uint16_t)(v->vram[a] << 8 | v->vram[a + 1]); }

#define FB_W 512
#define FB_H 256

void vdp1_reset(saturn_t *s)
{
    vdp1_t *v = &s->vdp1;
    memset(v->vram, 0, sizeof v->vram);
    memset(v->fb, 0, sizeof v->fb);
    v->draw_fb = 0;
    v->tvmr = v->fbcr = v->ptmr = 0;
    v->ewdr = 0; v->ewlr = 0; v->ewrr = (uint16_t)((320 / 8) << 9 | 223);
    v->edsr = 0;
    v->sys_clip_x = 319; v->sys_clip_y = 223;
}

/* ---------------------------------------------------------------- pixels */

typedef struct {
    int cmd_mode;               /* CMDPMOD */
    uint16_t colr;
    uint32_t srca;
    int w, h;                   /* texture size */
    int color_mode;
    int ccalc;
    int hflip, vflip;
    uint16_t grd[4];            /* gouraud colours A,B,C,D (RGB555) */
    int gouraud;
    uint32_t lut;
} drawctx_t;

static inline int clip_ok(const vdp1_t *v, const drawctx_t *d, int x, int y)
{
    if (x < 0 || y < 0 || x > v->sys_clip_x || y > v->sys_clip_y || x >= FB_W || y >= FB_H) return 0;
    if (d->cmd_mode & 0x400) {                         /* user clipping */
        int in = x >= v->user_clip_x0 && x <= v->user_clip_x1 && y >= v->user_clip_y0 && y <= v->user_clip_y1;
        if (d->cmd_mode & 0x200) { if (in) return 0; }  /* draw outside */
        else if (!in) return 0;
    }
    return 1;
}

static inline uint16_t fb_get(const vdp1_t *v, int x, int y)
{
    const uint8_t *p = &v->fb[v->draw_fb][(y * FB_W + x) * 2];
    return (uint16_t)(p[0] << 8 | p[1]);
}
static inline void fb_put(vdp1_t *v, int x, int y, uint16_t c)
{
    uint8_t *p = &v->fb[v->draw_fb][(y * FB_W + x) * 2];
    p[0] = (uint8_t)(c >> 8); p[1] = (uint8_t)c;
}

static uint16_t gouraud_apply(uint16_t c, uint16_t g)
{
    int r = (c & 0x1F) + (g & 0x1F) - 0x10;
    int gg = ((c >> 5) & 0x1F) + ((g >> 5) & 0x1F) - 0x10;
    int b = ((c >> 10) & 0x1F) + ((g >> 10) & 0x1F) - 0x10;
    r = r < 0 ? 0 : r > 31 ? 31 : r;
    gg = gg < 0 ? 0 : gg > 31 ? 31 : gg;
    b = b < 0 ? 0 : b > 31 ? 31 : b;
    return (uint16_t)((c & 0x8000) | b << 10 | gg << 5 | r);
}

static void plot(vdp1_t *v, const drawctx_t *d, int x, int y, uint16_t c, uint16_t g)
{
    if (!clip_ok(v, d, x, y)) return;
    if ((d->cmd_mode & 0x100) && ((x ^ y) & 1)) return; /* mesh */
    if (d->cmd_mode & 0x8000) {                         /* MSB on: only set the MSB of the pixel */
        fb_put(v, x, y, fb_get(v, x, y) | 0x8000);
        return;
    }
    if (d->gouraud && (c & 0x8000)) c = gouraud_apply(c, g);
    switch (d->ccalc & 3) {
    case 0: break;
    case 1: {                                           /* shadow: darken RGB destination */
        uint16_t dst = fb_get(v, x, y);
        if (!(dst & 0x8000)) return;
        c = (uint16_t)(0x8000 | ((dst >> 1) & 0x3DEF));
        break;
    }
    case 2:                                             /* half luminance */
        if (c & 0x8000) c = (uint16_t)(0x8000 | ((c >> 1) & 0x3DEF));
        break;
    case 3: {                                           /* half transparent over RGB destination */
        uint16_t dst = fb_get(v, x, y);
        if ((dst & 0x8000) && (c & 0x8000))
            c = (uint16_t)(0x8000 | (((c & 0x7BDE) >> 1) + ((dst & 0x7BDE) >> 1)));
        break;
    }
    }
    fb_put(v, x, y, c);
}

/* Texel fetch: returns 1 and the colour, or 0 if transparent. *end counts end codes. */
static int texel(const vdp1_t *v, const drawctx_t *d, int u, int t, uint16_t *out, int *end)
{
    if (d->hflip) u = d->w - 1 - u;
    if (d->vflip) t = d->h - 1 - t;
    const int ecd = (d->cmd_mode & 0x80) != 0, spd = (d->cmd_mode & 0x40) != 0;
    uint32_t base = d->srca;
    switch (d->color_mode) {
    case 0: case 1: {
        uint8_t b = v->vram[(base + (uint32_t)(t * d->w + u) / 2) & 0x7FFFF];
        int px = (u & 1) ? (b & 0xF) : (b >> 4);
        if (!ecd && px == 0xF) { (*end)++; return 0; }
        if (!spd && px == 0) return 0;
        if (d->color_mode == 0) *out = (uint16_t)((d->colr & 0xFFF0) | px);
        else *out = vr16(v, d->lut + (uint32_t)px * 2);
        return 1;
    }
    case 2: case 3: case 4: {
        uint8_t px = v->vram[(base + (uint32_t)(t * d->w + u)) & 0x7FFFF];
        if (!ecd && px == 0xFF) { (*end)++; return 0; }
        if (!spd && px == 0) return 0;
        if (d->color_mode == 2) *out = (uint16_t)((d->colr & 0xFFC0) | (px & 0x3F));
        else if (d->color_mode == 3) *out = (uint16_t)((d->colr & 0xFF80) | (px & 0x7F));
        else *out = (uint16_t)((d->colr & 0xFF00) | px);
        return 1;
    }
    default: {
        uint16_t px = vr16(v, base + (uint32_t)(t * d->w + u) * 2);
        if (!ecd && px == 0x7FFF) { (*end)++; return 0; }
        if (!spd && !(px & 0x8000)) return 0;
        *out = px;
        return 1;
    }
    }
}

static uint16_t lerp_rgb(uint16_t a, uint16_t b, int num, int den)
{
    if (den <= 0) return a;
    int r = (a & 0x1F) + ((b & 0x1F) - (a & 0x1F)) * num / den;
    int g = ((a >> 5) & 0x1F) + (((b >> 5) & 0x1F) - ((a >> 5) & 0x1F)) * num / den;
    int bl = ((a >> 10) & 0x1F) + (((b >> 10) & 0x1F) - ((a >> 10) & 0x1F)) * num / den;
    return (uint16_t)(bl << 10 | g << 5 | r);
}

/* Draw one textured (or flat) line from (x0,y0) to (x1,y1), texture row t, u from 0..w-1. */
static void draw_line(vdp1_t *v, const drawctx_t *d, int x0, int y0, int x1, int y1, int t,
                      int textured, uint16_t flat, uint16_t g0, uint16_t g1)
{
    int dx = x1 - x0, dy = y1 - y0;
    int adx = abs(dx), ady = abs(dy);
    int n = adx > ady ? adx : ady;
    int sx = dx < 0 ? -1 : 1, sy = dy < 0 ? -1 : 1;
    int x = x0, y = y0, err = 0;
    int ends = 0;
    if (n > 2048) return;                               /* degenerate / off-screen garbage */
    for (int i = 0; i <= n; i++) {
        uint16_t c = flat;
        int vis = 1;
        if (textured) {
            int u = n ? (int)((int64_t)i * (d->w - 1) / n) : 0;
            vis = texel(v, d, u, t, &c, &ends);
            if (ends >= 2) break;
        }
        uint16_t g = d->gouraud ? lerp_rgb(g0, g1, i, n) : 0;
        if (vis) plot(v, d, x, y, c, g);
        if (i == n) break;
        /* step with an extra pixel on diagonal moves (hardware anti-aliasing) */
        if (adx >= ady) {
            x += sx; err += ady * 2;
            if (err > adx) { err -= adx * 2; if (vis) plot(v, d, x, y, c, g); y += sy; }
        } else {
            y += sy; err += adx * 2;
            if (err > ady) { err -= ady * 2; if (vis) plot(v, d, x, y, c, g); x += sx; }
        }
    }
}

static void draw_quad(vdp1_t *v, const drawctx_t *d, const int *xs, const int *ys, int textured, uint16_t flat)
{
    /* edges: left A->D (0->3), right B->C (1->2) */
    int l = abs(xs[3] - xs[0]) > abs(ys[3] - ys[0]) ? abs(xs[3] - xs[0]) : abs(ys[3] - ys[0]);
    int r = abs(xs[2] - xs[1]) > abs(ys[2] - ys[1]) ? abs(xs[2] - xs[1]) : abs(ys[2] - ys[1]);
    int n = l > r ? l : r;
    if (n > 2048) return;
    int64_t lx = (int64_t)xs[0] << 16, ly = (int64_t)ys[0] << 16, rx = (int64_t)xs[1] << 16, ry = (int64_t)ys[1] << 16;
    int64_t dlx = n ? (((int64_t)(xs[3] - xs[0]) << 16) / n) : 0, dly = n ? (((int64_t)(ys[3] - ys[0]) << 16) / n) : 0;
    int64_t drx = n ? (((int64_t)(xs[2] - xs[1]) << 16) / n) : 0, dry = n ? (((int64_t)(ys[2] - ys[1]) << 16) / n) : 0;
    for (int i = 0; i <= n; i++) {
        int t = textured ? (n ? (int)((int64_t)i * (d->h - 1) / n) : 0) : 0;
        uint16_t g0 = d->gouraud ? lerp_rgb(d->grd[0], d->grd[3], i, n) : 0;
        uint16_t g1 = d->gouraud ? lerp_rgb(d->grd[1], d->grd[2], i, n) : 0;
        draw_line(v, d, (int)((lx + 0x8000) >> 16), (int)((ly + 0x8000) >> 16),
                  (int)((rx + 0x8000) >> 16), (int)((ry + 0x8000) >> 16), t, textured, flat, g0, g1);
        lx += dlx; ly += dly; rx += drx; ry += dry;
    }
}

/* Axis-aligned sprite (normal / scaled): nearest sampling, exact pixel coverage. */
static void draw_rect_sprite(vdp1_t *v, const drawctx_t *d, int x0, int y0, int dw, int dh)
{
    if (dw <= 0 || dh <= 0 || dw > 2048 || dh > 2048) return;
    for (int j = 0; j < dh; j++) {
        int t = (int)((int64_t)j * d->h / dh);
        int ends = 0;
        uint16_t g0 = d->gouraud ? lerp_rgb(d->grd[0], d->grd[3], j, dh - 1) : 0;
        uint16_t g1 = d->gouraud ? lerp_rgb(d->grd[1], d->grd[2], j, dh - 1) : 0;
        for (int i = 0; i < dw; i++) {
            int u = (int)((int64_t)i * d->w / dw);
            uint16_t c;
            if (!texel(v, d, u, t, &c, &ends)) { if (ends >= 2) break; continue; }
            plot(v, d, x0 + i, y0 + j, c, d->gouraud ? lerp_rgb(g0, g1, i, dw - 1) : 0);
        }
    }
}

static int sext13(uint16_t v) { return (int)(int16_t)(uint16_t)(v << 3) >> 3; }

static void erase_fb(vdp1_t *v, int which)
{
    int x0 = ((v->ewlr >> 9) & 0x3F) * 8, y0 = v->ewlr & 0x1FF;
    int x1 = ((v->ewrr >> 9) & 0x7F) * 8, y1 = v->ewrr & 0x1FF;
    if (x1 > FB_W) x1 = FB_W;
    if (y1 >= FB_H) y1 = FB_H - 1;
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x < x1; x++) {
            uint8_t *p = &v->fb[which][(y * FB_W + x) * 2];
            p[0] = (uint8_t)(v->ewdr >> 8); p[1] = (uint8_t)v->ewdr;
        }
}

void vdp1_draw(saturn_t *s)
{
    vdp1_t *v = &s->vdp1;
    uint32_t addr = 0, ret = 0;
    int has_ret = 0, count = 0;
    v->edsr = (uint16_t)((v->edsr & 2) ? 1 : 0);
    for (; count < 20000; count++) {
        uint32_t a = addr & 0x7FFFF;
        uint16_t ctrl = vr16(v, a);
        v->copr = (uint16_t)(a >> 3);
        if (ctrl & 0x8000) break;                       /* end */
        int jp = (ctrl >> 12) & 7;
        if (!(jp & 4)) {                                /* not skipped */
            drawctx_t d;
            memset(&d, 0, sizeof d);
            d.cmd_mode = vr16(v, a + 4);
            d.colr = vr16(v, a + 6);
            d.srca = (uint32_t)vr16(v, a + 8) * 8;
            uint16_t size = vr16(v, a + 10);
            d.w = ((size >> 8) & 0x3F) * 8;
            d.h = size & 0xFF;
            d.color_mode = (d.cmd_mode >> 3) & 7;
            d.ccalc = d.cmd_mode & 7;
            d.gouraud = (d.ccalc & 4) != 0;
            d.hflip = (ctrl >> 4) & 1;
            d.vflip = (ctrl >> 5) & 1;
            d.lut = (uint32_t)d.colr * 8;
            if (d.gouraud) {
                uint32_t g = (uint32_t)vr16(v, a + 0x1C) * 8;
                for (int i = 0; i < 4; i++) d.grd[i] = vr16(v, g + (uint32_t)i * 2);
            }
            int xa = sext13(vr16(v, a + 0x0C)), ya = sext13(vr16(v, a + 0x0E));
            int xb = sext13(vr16(v, a + 0x10)), yb = sext13(vr16(v, a + 0x12));
            int xc = sext13(vr16(v, a + 0x14)), yc = sext13(vr16(v, a + 0x16));
            int xd = sext13(vr16(v, a + 0x18)), yd = sext13(vr16(v, a + 0x1A));
            const int lx = v->local_x, ly = v->local_y;
            switch (ctrl & 0xF) {
            case 0x0:                                   /* normal sprite */
                draw_rect_sprite(v, &d, xa + lx, ya + ly, d.w, d.h);
                break;
            case 0x1: {                                 /* scaled sprite */
                int zp = (ctrl >> 8) & 0xF;
                int x0, y0, dw, dh;
                if (zp == 0) {
                    x0 = xa; y0 = ya; dw = xc - xa + 1; dh = yc - ya + 1;
                    if (dw <= 0) { x0 = xc; dw = xa - xc + 1; d.hflip ^= 1; }
                    if (dh <= 0) { y0 = yc; dh = ya - yc + 1; d.vflip ^= 1; }
                } else {
                    dw = xb; dh = yb;
                    int hx = zp & 3, vy = (zp >> 2) & 3;
                    x0 = hx == 1 ? xa : hx == 2 ? xa - dw / 2 : xa - dw;
                    y0 = vy == 1 ? ya : vy == 2 ? ya - dh / 2 : ya - dh;
                    if (dw < 0) { dw = -dw; x0 -= dw; d.hflip ^= 1; }
                    if (dh < 0) { dh = -dh; y0 -= dh; d.vflip ^= 1; }
                }
                draw_rect_sprite(v, &d, x0 + lx, y0 + ly, dw, dh);
                break;
            }
            case 0x2: case 0x3: {                       /* distorted sprite */
                int xs[4] = { xa + lx, xb + lx, xc + lx, xd + lx }, ys[4] = { ya + ly, yb + ly, yc + ly, yd + ly };
                draw_quad(v, &d, xs, ys, 1, 0);
                break;
            }
            case 0x4: {                                 /* polygon */
                int xs[4] = { xa + lx, xb + lx, xc + lx, xd + lx }, ys[4] = { ya + ly, yb + ly, yc + ly, yd + ly };
                draw_quad(v, &d, xs, ys, 0, d.colr);
                break;
            }
            case 0x5: case 0x7: {                       /* polyline */
                int xs[4] = { xa + lx, xb + lx, xc + lx, xd + lx }, ys[4] = { ya + ly, yb + ly, yc + ly, yd + ly };
                for (int i = 0; i < 4; i++)
                    draw_line(v, &d, xs[i], ys[i], xs[(i + 1) & 3], ys[(i + 1) & 3], 0, 0, d.colr,
                              d.grd[i], d.grd[(i + 1) & 3]);
                break;
            }
            case 0x6:                                   /* line */
                draw_line(v, &d, xa + lx, ya + ly, xb + lx, yb + ly, 0, 0, d.colr, d.grd[0], d.grd[1]);
                break;
            case 0x8: case 0xB:                         /* user clipping */
                v->user_clip_x0 = (int16_t)(vr16(v, a + 0x0C) & 0x3FF); v->user_clip_y0 = (int16_t)(vr16(v, a + 0x0E) & 0x1FF);
                v->user_clip_x1 = (int16_t)(vr16(v, a + 0x14) & 0x3FF); v->user_clip_y1 = (int16_t)(vr16(v, a + 0x16) & 0x1FF);
                break;
            case 0x9:                                   /* system clipping */
                v->sys_clip_x = (int16_t)(vr16(v, a + 0x14) & 0x3FF); v->sys_clip_y = (int16_t)(vr16(v, a + 0x16) & 0x1FF);
                break;
            case 0xA:                                   /* local coordinates */
                v->local_x = (int16_t)xa; v->local_y = (int16_t)ya;
                break;
            default: break;
            }
        }
        v->lopr = (uint16_t)(a >> 3);
        switch (jp & 3) {
        case 0: addr = a + 32; break;
        case 1: addr = (uint32_t)vr16(v, a + 2) * 8; break;
        case 2:
            if (!has_ret) { ret = a + 32; has_ret = 1; }
            addr = (uint32_t)vr16(v, a + 2) * 8;
            break;
        case 3:
            if (has_ret) { addr = ret; has_ret = 0; } else addr = a + 32;
            break;
        }
    }
    v->edsr |= 2;
    v->frame_drawn = 1;
    scu_raise(s, SCU_SPRITE);
    scu_dma_trigger(s, 6);
}

/* ------------------------------------------------------- frame handling */

static void swap(saturn_t *s)
{
    vdp1_t *v = &s->vdp1;
    v->draw_fb ^= 1;
    v->edsr = (uint16_t)((v->edsr & 2) ? 1 : 0);      /* previous end -> BEF */
}

void vdp1_vblank_in(saturn_t *s)
{
    vdp1_t *v = &s->vdp1;
    const int fcm = (v->fbcr >> 1) & 1, fct = v->fbcr & 1;
    int changed = 0;
    /* A manual erase (FCM=1, FCT=0) clears the display buffer while the field after the
     * request is scanned out: that field still shows the old picture, so the erase is
     * applied here, at the end of it, before any change. */
    if (v->erase_armed) { erase_fb(v, v->draw_fb ^ 1); v->erase_armed = 0; }
    if (!fcm) { swap(s); erase_fb(v, v->draw_fb); changed = 1; }   /* 1-cycle mode: change + erase */
    else {
        if (v->erase_pending) { v->erase_armed = 1; v->erase_pending = 0; }
        if (v->fb_change_pending) { swap(s); changed = 1; v->fb_change_pending = 0; }
    }
    (void)fct;
    if (v->tvmr & 8) erase_fb(v, v->draw_fb);         /* VBE */
    v->draw_pending = changed && v->ptmr == 2;
}

void vdp1_vblank_out(saturn_t *s)
{
    vdp1_t *v = &s->vdp1;
    if (v->draw_pending) { v->draw_pending = 0; vdp1_draw(s); }
}

uint16_t vdp1_reg_read(saturn_t *s, uint32_t off)
{
    vdp1_t *v = &s->vdp1;
    switch (off & 0x1E) {
    case 0x10: return v->edsr;
    case 0x12: return v->lopr;
    case 0x14: return v->copr;
    case 0x16: return (uint16_t)(0x1000 | (v->ptmr & 2 ? 0x100 : 0) | (v->fbcr & 0x1F) << 3 | (v->tvmr & 0xF));
    default: return 0;
    }
}

void vdp1_reg_write(saturn_t *s, uint32_t off, uint16_t val)
{
    vdp1_t *v = &s->vdp1;
    switch (off & 0x1E) {
    case 0x00: v->tvmr = val; break;
    case 0x02:
        v->fbcr = val;
        if ((val & 3) == 3) v->fb_change_pending = 1;
        else if ((val & 3) == 2) v->erase_pending = 1;
        break;
    case 0x04:
        v->ptmr = val & 3;
        if (v->ptmr == 1) vdp1_draw(s);
        break;
    case 0x06: v->ewdr = val; break;
    case 0x08: v->ewlr = val; break;
    case 0x0A: v->ewrr = val; break;
    case 0x0C: break;                                  /* ENDR: drawing is instantaneous */
    default: break;
    }
}

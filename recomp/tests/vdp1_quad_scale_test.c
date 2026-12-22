/* Regression test for VDP1 axis-aligned quad upscaling (issue #3: transparent line on chatbox).
 *
 * At render_scale N > 1, axis-aligned V1K_QUAD commands (polygons and distorted sprites) must
 * cover the full scaled pixel footprint [min*N, (max+1)*N - 1] just like V1K_RECT sprites,
 * so that adjacent sprites and polygons meet without subpixel gaps. */
#include "vdp1_raster.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint8_t g_vram[0x80000];

static void draw_one(const v1_target_t *t, const v1_cmd_t *c)
{
    static v1_job_t *jobs;
    static int cap;
    int n;
    while ((n = v1_cmd_jobs(c, 0, t->scale, jobs, cap)) < 0) {
        cap = cap ? cap * 2 : 4096;
        jobs = (v1_job_t *)realloc(jobs, (size_t)cap * sizeof *jobs);
    }
    for (int i = 0; i < n; i++) v1_raster_job(t, g_vram, c, &jobs[i]);
}

static v1_cmd_t make_rect(int x0, int y0, int w, int h, uint16_t col)
{
    v1_cmd_t c;
    memset(&c, 0, sizeof c);
    c.kind = V1K_RECT;
    c.textured = 0;
    c.colr = col;
    c.sys_clip_x = 319;
    c.sys_clip_y = 223;
    c.x[0] = (int16_t)x0;
    c.y[0] = (int16_t)y0;
    c.x[1] = (int16_t)w;
    c.y[1] = (int16_t)h;
    return c;
}

static v1_cmd_t make_quad(int xa, int ya, int xb, int yb, int xc, int yc, int xd, int yd, uint16_t col)
{
    v1_cmd_t c;
    memset(&c, 0, sizeof c);
    c.kind = V1K_QUAD;
    c.textured = 0;
    c.colr = col;
    c.sys_clip_x = 319;
    c.sys_clip_y = 223;
    c.x[0] = (int16_t)xa; c.y[0] = (int16_t)ya;
    c.x[1] = (int16_t)xb; c.y[1] = (int16_t)yb;
    c.x[2] = (int16_t)xc; c.y[2] = (int16_t)yc;
    c.x[3] = (int16_t)xd; c.y[3] = (int16_t)yd;
    return c;
}

static int check_filled(const uint16_t *fb, int scale, int x0, int y0, int x1, int y1, const char *label)
{
    const int pitch = V1_FB_W * scale;
    for (int y = y0 * scale; y < (y1 + 1) * scale; y++) {
        for (int x = x0 * scale; x < (x1 + 1) * scale; x++) {
            if (fb[(size_t)y * pitch + x] == 0) {
                fprintf(stderr, "FAIL [%s] scale=%d: transparent pixel at subpixel (%d,%d) [native (%d,%d)]\n",
                        label, scale, x, y, x / scale, y / scale);
                return 1;
            }
        }
    }
    return 0;
}

static int check_exact_box(const uint16_t *fb, int scale, int x0, int y0, int x1, int y1, const char *label)
{
    const int pitch = V1_FB_W * scale;
    const int sx0 = x0 * scale, sy0 = y0 * scale;
    const int sx1 = (x1 + 1) * scale - 1, sy1 = (y1 + 1) * scale - 1;
    for (int y = sy0 - 1; y <= sy1 + 1; y++) {
        for (int x = sx0 - 1; x <= sx1 + 1; x++) {
            if (x < 0 || y < 0 || x >= V1_FB_W * scale || y >= V1_FB_H * scale) continue;
            int inside = (x >= sx0 && x <= sx1 && y >= sy0 && y <= sy1);
            int filled = fb[(size_t)y * pitch + x] != 0;
            if (inside != filled) {
                fprintf(stderr, "FAIL [%s] scale=%d: at (%d,%d) expected=%d got=%d\n",
                        label, scale, x, y, inside, filled);
                return 1;
            }
        }
    }
    return 0;
}

int main(void)
{
    int fails = 0;
    for (int scale = 1; scale <= 4; scale++) {
        const size_t n = (size_t)V1_FB_W * scale * V1_FB_H * scale;
        uint16_t *fb = (uint16_t *)calloc(n, sizeof(uint16_t));
        const v1_target_t t = { NULL, fb, scale };

        /* 1. Exact chatbox geometry from Magic Knight Rayearth (USA):
         *    inner polygon (32,152)-(286,198) surrounded by scaled-sprite borders. */
        v1_cmd_t inner = make_quad(32, 152, 286, 152, 286, 198, 32, 198, 0xD3C2);
        v1_cmd_t top   = make_rect(32, 136, 255, 16, 0xD3C0);
        v1_cmd_t bot   = make_rect(32, 199, 255, 8,  0xD3C0);
        v1_cmd_t left  = make_rect(16, 152, 16,  47, 0xD3C0);
        v1_cmd_t right = make_rect(287, 152, 17, 47, 0xD3C0);
        draw_one(&t, &inner);
        draw_one(&t, &top);
        draw_one(&t, &bot);
        draw_one(&t, &left);
        draw_one(&t, &right);
        fails += check_filled(fb, scale, 32, 151, 286, 199, "chatbox_seam_tb");
        fails += check_filled(fb, scale, 31, 152, 287, 198, "chatbox_seam_lr");

        /* 2. Horizontally & vertically flipped axis-aligned quad. */
        memset(fb, 0, n * sizeof(uint16_t));
        v1_cmd_t flipped = make_quad(60, 40, 20, 40, 20, 10, 60, 10, 0x801F);
        draw_one(&t, &flipped);
        fails += check_exact_box(fb, scale, 20, 10, 60, 40, "flipped_quad");

        /* 3. 90-degree rotated axis-aligned quad. */
        memset(fb, 0, n * sizeof(uint16_t));
        v1_cmd_t rot90 = make_quad(10, 20, 10, 50, 40, 50, 40, 20, 0x83E0);
        draw_one(&t, &rot90);
        fails += check_exact_box(fb, scale, 10, 20, 40, 50, "rot90_quad");

        /* 4. Full-screen polygon (0,0)-(319,223). */
        memset(fb, 0, n * sizeof(uint16_t));
        v1_cmd_t full = make_quad(0, 0, 319, 0, 319, 223, 0, 223, 0xFFFF);
        draw_one(&t, &full);
        fails += check_exact_box(fb, scale, 0, 0, 319, 223, "fullscreen_quad");

        free(fb);
    }
    if (fails) return 1;
    printf("PASS vdp1_quad_scale_test\n");
    return 0;
}

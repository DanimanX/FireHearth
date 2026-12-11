/* Translation unit tu_060355a8 (0x060355A8..0x06036864) */
#include "sh2.h"

extern void FUN_06036864(void);
extern void FUN_06036f2a(void);
extern void FUN_06038114(void);
extern void mkr_soft_reset(void);

extern void FUN_060067f0(void *arg0, void *dst);
extern void FUN_060af756(s32 id, s32 mode, s32 flags, s32 w, s32 h, void *data);
extern void FUN_06007ae8(s32 dst_off, s32 count, const void *src);
extern void vdp2_enable_display(void);
extern void FUN_060aeeb0(s32 layer, s32 arg1, s32 r, s32 g, s32 b);
extern void FUN_060afb14(s32 arg0);
extern void FUN_060b0514(s32 prio, s32 arg1, s32 arg2, s32 arg3,
                         s32 tex_id, void *pos, s32 color);
extern void FUN_060b0940(s32 prio, s32 arg1, s32 arg2, s32 arg3,
                         s32 tex_id, void *quad, s32 color);
extern void FUN_060b03a4(s32 prio, s32 r, s32 gb, void *quad, s32 color);
extern void FUN_0602c84c(s32 bank, s32 id, s32 ch);
extern s32  FUN_060b1ba8(s32 a, s32 b);
extern void FUN_060afbd8(void);
extern void FUN_060043da(void);
extern void FUN_06004490(void);
extern void FUN_060aeb48(void);
extern void vdp2_disable_display(void);
extern void FUN_06032f80(void);

#define TRACE_LINE(n)                                                        \
    do {                                                                     \
        *(u16 *)0x060744DA = (u16)(n);                                       \
        ((u32 *)0x060A6CE8)[(*(u8 *)0x0607AF8C)++] = 0x00040000UL | (u32)(n);\
    } while (0)

typedef struct {
    s16 x;
    s16 y;
} Point16;

/* @func 0x060355A8 DECOMPILED */
s8 FUN_060355a8(void)
{
    u8 *tex_hdr[18];
    Point16 quad[4];
    u8 *base_ptr;
    s32 scale[4];
    s32 i;
    s32 timer;
    s32 j;
    s32 k;
    s16 fade;
    s8 state;
    s8 ret_val;
    const s8 *seq_ptr;
    s8 flag;
    s32 inv;

    base_ptr = (u8 *)0x00290000;
    flag = 0;

    TRACE_LINE(111);
    FUN_060067f0((void *)0x060A8E58, base_ptr);
    TRACE_LINE(113);

    for (i = 0; i < 18; i++) {
        tex_hdr[i] = base_ptr + *(u32 *)(base_ptr + (i << 3));
        FUN_060af756(i, 32, 0x5000,
                     (s32)*(s16 *)(tex_hdr[i] + 4),
                     (s32)*(s16 *)(tex_hdr[i] + 6),
                     tex_hdr[i] + *(u32 *)(tex_hdr[i] + 8));
        FUN_06007ae8(0, 256, tex_hdr[i] + 16);
    }

    TRACE_LINE(126);
    vdp2_enable_display();
    TRACE_LINE(128);

    state = 0;
    ret_val = 0;

    do {
        TRACE_LINE(132);
        if ((*(u16 *)0x060A13D2 & 0x80) != 0 && state < 9) {
            TRACE_LINE(134);
            FUN_060aeeb0(1, 256, 0, 0, 0);
            for (j = 0; j < 4; j++) {
                scale[j] = 0x00010000;
            }
            timer = 90;
            state = 9;
            flag = 1;
        }

        TRACE_LINE(143);
        FUN_060afb14(1);
        TRACE_LINE(145);

        switch (state) {
        case 0:
            TRACE_LINE(148);
            timer = 30;
            state = 1;
            break;

        case 1:
            TRACE_LINE(153);
            FUN_060b0514(0, 0, 160, 0xFFFF, 0, (void *)0x0607444C, 0xFFFF);
            if (--timer == 0) {
                for (j = 0; j < 4; j++) {
                    scale[j] = 0x4000;
                }
                timer = 0;
                state = 2;
            }
            TRACE_LINE(162);
            break;

        case 2:
            TRACE_LINE(165);
            if (flag == 0) {
                FUN_0602c84c(4, 170, 0);
                flag = 1;
            }
            timer++;
            for (j = 0; j < 4; j++) {
                for (i = 0; i < 3; i++) {
                    for (k = 0; k < 4; k++) {
                        inv = FUN_060b1ba8(0x00010000, scale[j]);
                        quad[k].x = (s16)((u32)(*(s16 *)(0x06074458 + (i << 4) + (k << 2)) * inv) >> 16)
                                    + *(s16 *)0x06074454;
                        inv = FUN_060b1ba8(0x00010000, scale[j]);
                        quad[k].y = (s16)((u32)(*(s16 *)(0x06074458 + (i << 4) + (k << 2) + 2) * inv) >> 16)
                                    + *(s16 *)0x06074456;
                    }
                    FUN_060b0940(16 - j, 0, 160, 0xFFFF, i + 2, quad, 0xFFFF);
                }
                if (timer > (j << 2) && scale[j] < 0x00010000) {
                    scale[j] += 0x0C00;
                    if (scale[j] > 0x00010000) {
                        scale[j] = 0x00010000;
                    }
                }
            }
            FUN_060b0514(0, 0, 160, 0xFFFF, 0, (void *)0x0607444C, 0xFFFF);
            if (scale[3] == 0x00010000) {
                timer = 15;
                state = 3;
            }
            TRACE_LINE(190);
            break;

        case 3:
            TRACE_LINE(193);
            for (i = 0; i < 3; i++) {
                FUN_060b0514(16, 0, 160, 0xFFFF, i + 2,
                             (void *)(0x06074488 + (i << 2)), 0xFFFF);
            }
            FUN_060b0514(0, 0, 160, 0xFFFF, 0, (void *)0x0607444C, 0xFFFF);
            if (--timer == 0) {
                for (k = 0; k < 4; k++) {
                    quad[k].x = *(s16 *)(0x06074498 + (k << 2));
                    quad[k].y = *(s16 *)(0x06074498 + (k << 2) + 2);
                }
                fade = 0;
                state = 4;
            }
            TRACE_LINE(205);
            break;

        case 4:
            TRACE_LINE(208);
            FUN_060b03a4(32, 192, 255, quad, 0xFFFF);
            for (i = 0; i < 3; i++) {
                FUN_060b0514(16, 0, 160, 0xFFFF, i + 2,
                             (void *)(0x06074488 + (i << 2)), 0xFFFF);
            }
            FUN_060b0514(0, 0, 160, 0xFFFF, 0, (void *)0x0607444C, 0xFFFF);
            if (quad[0].x >= 0) {
                quad[0].x -= 12;
                quad[1].x += 12;
                quad[2].x += 12;
                quad[3].x -= 12;
            } else {
                quad[0].y -= 3;
                quad[1].y -= 3;
                quad[2].y += 3;
                quad[3].y += 3;
                fade += 8;
                if (fade > 255) {
                    fade = 255;
                }
                FUN_060aeeb0(1, 256, (s32)fade, (s32)fade, (s32)fade);
            }
            if (quad[0].y < 0) {
                timer = 30;
                state = 5;
            }
            TRACE_LINE(233);
            break;

        case 5:
            TRACE_LINE(236);
            FUN_060b03a4(32, 192, 255, (void *)0x060744A8, 0xFFFF);
            FUN_060aeeb0(1, 256, 255, 255, 255);
            if (--timer == 0) {
                fade = 255;
                timer = 16;
                state = 6;
            }
            TRACE_LINE(244);
            break;

        case 6:
            TRACE_LINE(247);
            FUN_060b0514(16, 0, 160, 0xFFFF, 5, (void *)0x06074494, 0xFFFF);
            FUN_060b0514(0, 0, 160, 0xFFFF, 1, (void *)0x06074450, 0xFFFF);
            fade -= 16;
            if (fade < 0) {
                fade = 0;
            }
            FUN_060aeeb0(1, 256, (s32)fade, (s32)fade, (s32)fade);
            if (--timer == 0) {
                seq_ptr = (const s8 *)0x060744BC;
                i = 11;
                timer = (s32)*seq_ptr++;
                state = 7;
            }
            TRACE_LINE(260);
            break;

        case 7:
            TRACE_LINE(263);
            FUN_060b0514(16, 0, 160, 0xFFFF, 5, (void *)0x06074494, 0xFFFF);
            FUN_060b0514(0, 0, 160, 0xFFFF, 1, (void *)0x06074450, 0xFFFF);
            if (--timer == 0) {
                timer = (s32)*seq_ptr++;
                if (timer > 0) {
                    i++;
                } else {
                    i = 6;
                    timer = 8;
                    state = 8;
                }
            }
            TRACE_LINE(277);
            break;

        case 8:
            TRACE_LINE(280);
            FUN_060b0514(8, 0, 160, 0xFFFF, i, (void *)0x060744C2, 0xFFFF);
            FUN_060b0514(16, 0, 160, 0xFFFF, 5, (void *)0x06074494, 0xFFFF);
            FUN_060b0514(0, 0, 160, 0xFFFF, 1, (void *)0x06074450, 0xFFFF);
            if (--timer == 0) {
                i++;
                if (i < 10) {
                    timer = 8;
                } else {
                    timer = 90;
                    state = 9;
                }
            }
            TRACE_LINE(293);
            break;

        case 9:
            TRACE_LINE(296);
            FUN_060b0514(8, 0, 160, 0xFFFF, 10, (void *)0x060744C2, 0xFFFF);
            FUN_060b0514(16, 0, 160, 0xFFFF, 5, (void *)0x06074494, 0xFFFF);
            FUN_060b0514(0, 0, 160, 0xFFFF, 1, (void *)0x06074450, 0xFFFF);
            if (--timer == 0) {
                for (k = 0; k < 4; k++) {
                    quad[k].x = *(s16 *)(0x060744C6 + (k << 2));
                    quad[k].y = *(s16 *)(0x060744C6 + (k << 2) + 2);
                }
                timer = 2;
                state = 10;
            }
            TRACE_LINE(308);
            break;

        case 10:
            TRACE_LINE(311);
            if (flag == 1) {
                FUN_0602c84c(4, 173, 2);
                flag = 2;
            }
            FUN_060b0940(16, 0, 160, 0xFFFF, 17, quad, 0xFFFF);
            FUN_060b0514(8, 0, 160, 0xFFFF, 10, (void *)0x060744C2, 0xFFFF);
            FUN_060b0514(16, 0, 160, 0xFFFF, 5, (void *)0x06074494, 0xFFFF);
            FUN_060b0514(0, 0, 160, 0xFFFF, 1, (void *)0x06074450, 0xFFFF);
            if ((*(u16 *)0x060A13D2 & 0x80) != 0) {
                ret_val = 1;
                state = 12;
            } else if (--timer == 0) {
                if (quad[0].y > *(s16 *)0x060744D8) {
                    quad[0].y--;
                    quad[1].y--;
                    quad[2].y++;
                    quad[3].y++;
                    timer = 2;
                } else {
                    timer = 600;
                    state = 11;
                }
            }
            TRACE_LINE(336);
            break;

        case 11:
            TRACE_LINE(339);
            FUN_060b0514(16, 0, 160, 0xFFFF, 17, (void *)0x060744D6, 0xFFFF);
            FUN_060b0514(8, 0, 160, 0xFFFF, 10, (void *)0x060744C2, 0xFFFF);
            FUN_060b0514(16, 0, 160, 0xFFFF, 5, (void *)0x06074494, 0xFFFF);
            FUN_060b0514(0, 0, 160, 0xFFFF, 1, (void *)0x06074450, 0xFFFF);
            if ((*(u16 *)0x060A13D2 & 0x80) != 0) {
                FUN_0602c84c(4, 174, 3);
                ret_val = 1;
                state = 12;
            } else if (--timer == 0) {
                ret_val = 0;
                state = 12;
            }
            TRACE_LINE(353);
            break;

        case 12:
            TRACE_LINE(356);
            scale[1] = FUN_060b1ba8(0x00010000, scale[0]);

            for (k = 0; k < 4; k++) {
                quad[k].x = (s16)((u32)(*(s16 *)(0x06074458 + (k << 2)) * scale[1]) >> 16)
                            + *(s16 *)0x06074454;
            }
            quad[0].y = *(s16 *)0x0607445A + *(s16 *)0x06074456;
            quad[1].y = (s16)((u32)(*(s16 *)0x0607445E * scale[1]) >> 16) + *(s16 *)0x06074456;
            quad[2].y = (s16)((u32)(*(s16 *)0x06074462 * scale[1]) >> 16) + *(s16 *)0x06074456;
            quad[3].y = *(s16 *)0x06074466 + *(s16 *)0x06074456;
            FUN_060b0940(32, 0, 160, 0xFFFF, 2, quad, 0xFFFF);

            for (k = 0; k < 4; k++) {
                quad[k].x = (s16)((u32)(*(s16 *)(0x06074468 + (k << 2)) * scale[1]) >> 16)
                            + *(s16 *)0x06074454;
                quad[k].y = (s16)((u32)(*(s16 *)(0x0607446A + (k << 2)) * scale[1]) >> 16)
                            + *(s16 *)0x06074456;
            }
            FUN_060b0940(32, 0, 160, 0xFFFF, 3, quad, 0xFFFF);

            for (k = 0; k < 4; k++) {
                quad[k].x = (s16)((u32)(*(s16 *)(0x06074478 + (k << 2)) * scale[1]) >> 16)
                            + *(s16 *)0x06074454;
            }
            quad[0].y = (s16)((u32)(*(s16 *)0x0607447A * scale[1]) >> 16) + *(s16 *)0x06074456;
            quad[1].y = *(s16 *)0x0607447E + *(s16 *)0x06074456;
            quad[2].y = *(s16 *)0x06074482 + *(s16 *)0x06074456;
            quad[3].y = (s16)((u32)(*(s16 *)0x06074486 * scale[1]) >> 16) + *(s16 *)0x06074456;
            FUN_060b0940(32, 0, 160, 0xFFFF, 4, quad, 0xFFFF);

            FUN_060b0514(16, 0, 160, 0xFFFF, 17, (void *)0x060744D6, 0xFFFF);
            FUN_060b0514(8, 0, 160, 0xFFFF, 10, (void *)0x060744C2, 0xFFFF);
            FUN_060b0514(0, 0, 160, 0xFFFF, 1, (void *)0x06074450, 0xFFFF);

            scale[0] -= 0x0C00;
            if (scale[0] <= 0x4000) {
                state = 13;
            }
            TRACE_LINE(416);
            break;

        case 13:
            TRACE_LINE(419);
            break;

        default:
            TRACE_LINE(422);
            break;
        }

        TRACE_LINE(425);
        FUN_060afbd8();
        TRACE_LINE(427);
        FUN_060043da();
        FUN_06004490();
        TRACE_LINE(432);
        FUN_060aeb48();
        TRACE_LINE(434);
    } while (state < 13);

    TRACE_LINE(436);
    vdp2_disable_display();
    TRACE_LINE(438);
    FUN_06032f80();
    TRACE_LINE(440);

    return ret_val;
}

#define G_060A13D2 (*(volatile u16 *)0x060A13D2)
#define G_060A4B2C (*(volatile u32 *)0x060A4B2C)

/* @func 0x06036808 DECOMPILED */
void FUN_06036808(void)
{
    FUN_06036864();
    G_060A4B2C = 1;

    while (G_060A4B2C != 0) {
        FUN_06036f2a();
        FUN_06038114();
        FUN_060aeb48();
    }

    while ((G_060A13D2 & 0x0080) == 0)
        FUN_060aeb48();

    mkr_soft_reset();
}

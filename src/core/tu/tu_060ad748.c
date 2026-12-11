/* Translation unit tu_060ad748 (0x060AD748..0x060AE360, 3096 bytes) */
#include "sh2.h"

extern void FUN_060563cc(u32 channel, u32 value, u32 base);
extern void FUN_060acb08(u32 target, u32 index, s32 count, void *data);
extern void FUN_060ad1c8(u32 layer_bit, s8 ratio);

void FUN_060add0c(u32 condition, s16 dr, s16 dg, s16 db);

#define G_VDP2_RAMCTL   (*(volatile u16 *)0x060C263A)
#define G_COFF_REGS     ((volatile s16 *)0x060C3556)
#define G_COFF_FLAGS    (*(volatile u32 *)0x060C3568)
#define G_FADE_TARGET   (*(volatile u32 *)0x060C3594)
#define G_FADE_INTERVAL (*(volatile u32 *)0x060C3598)
#define G_FADE_TIMER    (*(volatile u32 *)0x060C359C)
#define G_PAL_START     (*(volatile u32 *)0x060C35A0)
#define G_PAL_COUNT     (*(volatile u32 *)0x060C35A4)
#define G_COFF_STEP_R   (*(volatile s16 *)0x060C35A8)
#define G_COFF_STEP_G   (*(volatile s16 *)0x060C35AA)
#define G_COFF_STEP_B   (*(volatile s16 *)0x060C35AC)
#define G_COFF_REM_R    (*(volatile s16 *)0x060C35AE)
#define G_COFF_REM_G    (*(volatile s16 *)0x060C35B0)
#define G_COFF_REM_B    (*(volatile s16 *)0x060C35B2)
#define G_COFF_END_R    (*(volatile s16 *)0x060C35B4)
#define G_COFF_END_G    (*(volatile s16 *)0x060C35B6)
#define G_COFF_END_B    (*(volatile s16 *)0x060C35B8)
#define G_RATIO_CUR     (*(volatile u8  *)0x060C35BA)
#define G_RATIO_END     (*(volatile u8  *)0x060C35BB)
#define G_FADE_MODE     (*(volatile u8  *)0x060C35BC)
#define G_RATIO_DIR     (*(volatile u8  *)0x060C35BD)
#define G_PAL_TABLE     ((volatile u8   *)0x060C35BE)

typedef struct {
    u32 bit31 : 1;
    u32 pad0  : 4;
    u32 bit26 : 1;
    u32 pad1  : 26;
} CoffFlags;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 r0;
    u16 g0;
    u16 b0;
    u16 r1;
    u16 g1;
    u16 b1;
} CoffRegs;

#define G_COFF_FLAGS_BF ((volatile CoffFlags *)0x060C3568)
#define G_COFF_REGS_S   ((volatile CoffRegs *)0x060C3556)

typedef struct {
    u16 w0;
    u16 w2;
    u16 w4;
    u16 w6;
    u16 w8;
    u16 w10;
    u16 w12;
    u16 w14;
} Vdp2ShadowRegs;

#define G_VDP2_SHADOW ((volatile Vdp2ShadowRegs *)0x060C3528)

/* VDP2 fade state machine step (invoked during V-blank):
 *   mode 1: steps RGB palette entries toward target values and uploads to CRAM
 *   mode 2: steps color calculation ratio and updates enabled VDP2 layers
 *   mode 3: steps RGB color offset values and commits final offset on finish */
/* @func 0x060AD748 DECOMPILED */
void FUN_060ad748(void)
{
    u32 i;
    u8  color_buf[4];
    u32 color_word;
    s16 step;

    switch (G_FADE_MODE) {
    case 1:
        if (G_FADE_INTERVAL > G_FADE_TIMER) {
            G_FADE_TIMER += 1;
            return;
        }

        G_FADE_MODE = 0;
        for (i = 0; i < G_PAL_COUNT; i++) {
            /* Red channel */
            if (G_PAL_TABLE[i] > G_PAL_TABLE[i + 0x300]) {
                G_PAL_TABLE[i + 0x300] += 1;
                G_FADE_MODE = 1;
            } else if (G_PAL_TABLE[i] < G_PAL_TABLE[i + 0x300]) {
                G_PAL_TABLE[i + 0x300] -= 1;
                G_FADE_MODE = 1;
            }

            /* Green channel */
            if (G_PAL_TABLE[i + 0x100] > G_PAL_TABLE[i + 0x400]) {
                G_PAL_TABLE[i + 0x400] += 1;
                G_FADE_MODE = 1;
            } else if (G_PAL_TABLE[i + 0x100] < G_PAL_TABLE[i + 0x400]) {
                G_PAL_TABLE[i + 0x400] -= 1;
                G_FADE_MODE = 1;
            }

            /* Blue channel */
            if (G_PAL_TABLE[i + 0x200] > G_PAL_TABLE[i + 0x500]) {
                G_PAL_TABLE[i + 0x500] += 1;
                G_FADE_MODE = 1;
            } else if (G_PAL_TABLE[i + 0x200] < G_PAL_TABLE[i + 0x500]) {
                G_PAL_TABLE[i + 0x500] -= 1;
                G_FADE_MODE = 1;
            }
        }

        G_FADE_TIMER = 0;

        if (((G_VDP2_RAMCTL & 0x3000) >> 12) == 2) {
            /* 24-bit RGB888 color RAM mode */
            for (i = 0; i < G_PAL_COUNT; i++) {
                color_buf[0] = 0;
                color_buf[1] = G_PAL_TABLE[i + 0x300];
                color_buf[2] = G_PAL_TABLE[i + 0x400];
                color_buf[3] = G_PAL_TABLE[i + 0x500];
                FUN_060acb08(G_FADE_TARGET, G_PAL_START + i, 1, color_buf);
            }
        } else {
            /* 15-bit RGB555 color RAM mode */
            for (i = 0; i < G_PAL_COUNT; i++) {
                color_word = (u32)G_PAL_TABLE[i + 0x300];
                color_word = (color_word << 5) | (u32)G_PAL_TABLE[i + 0x400];
                color_word = (color_word << 5) | (u32)G_PAL_TABLE[i + 0x500];
                FUN_060acb08(G_FADE_TARGET, G_PAL_START + i, 1, &color_word);
            }
        }
        break;

    case 2:
        if (G_FADE_INTERVAL > G_FADE_TIMER) {
            G_FADE_TIMER += 1;
            return;
        }

        if (G_RATIO_DIR != 0) {
            G_RATIO_CUR += 1;
            if (G_RATIO_CUR >= G_RATIO_END) {
                G_RATIO_CUR = G_RATIO_END;
                G_FADE_MODE = 0;
            }
        } else {
            G_RATIO_CUR -= 1;
            if (G_RATIO_CUR <= G_RATIO_END) {
                G_RATIO_CUR = G_RATIO_END;
                G_FADE_MODE = 0;
            }
        }

        if ((G_FADE_TARGET & 0x0100UL) != 0) {
            FUN_060ad1c8(0x0100UL, (s8)G_RATIO_CUR);
        }
        if ((G_FADE_TARGET & 0x0200UL) != 0) {
            FUN_060ad1c8(0x0200UL, (s8)G_RATIO_CUR);
        }
        if ((G_FADE_TARGET & 0x0400UL) != 0) {
            FUN_060ad1c8(0x0400UL, (s8)G_RATIO_CUR);
        }
        if ((G_FADE_TARGET & 0x0800UL) != 0) {
            FUN_060ad1c8(0x0800UL, (s8)G_RATIO_CUR);
        }
        if ((G_FADE_TARGET & 0x1000UL) != 0) {
            FUN_060ad1c8(0x1000UL, (s8)G_RATIO_CUR);
        }
        if ((G_FADE_TARGET & 0x2000UL) != 0) {
            FUN_060ad1c8(0x2000UL, (s8)G_RATIO_CUR);
        }
        if ((G_FADE_TARGET & 0x4000UL) != 0) {
            FUN_060ad1c8(0x4000UL, (s8)G_RATIO_CUR);
        }
        if ((G_FADE_TARGET & 0x8000UL) != 0) {
            FUN_060ad1c8(0x8000UL, (s8)G_RATIO_CUR);
        }
        if ((G_FADE_TARGET & 0x0004UL) != 0) {
            FUN_060ad1c8(0x0004UL, (s8)G_RATIO_CUR);
        }
        if ((G_FADE_TARGET & 0x0008UL) != 0) {
            FUN_060ad1c8(0x0008UL, (s8)G_RATIO_CUR);
        }
        if ((G_FADE_TARGET & 0x0010UL) != 0) {
            FUN_060ad1c8(0x0010UL, (s8)G_RATIO_CUR);
        }
        if ((G_FADE_TARGET & 0x0020UL) != 0) {
            FUN_060ad1c8(0x0020UL, (s8)G_RATIO_CUR);
        }
        if ((G_FADE_TARGET & 0x0001UL) != 0) {
            FUN_060ad1c8(0x0001UL, (s8)G_RATIO_CUR);
        }
        if ((G_FADE_TARGET & 0x0002UL) != 0) {
            FUN_060ad1c8(0x0002UL, (s8)G_RATIO_CUR);
        }
        if ((G_FADE_TARGET & 0x0080UL) != 0) {
            FUN_060ad1c8(0x0080UL, (s8)G_RATIO_CUR);
        }

        G_FADE_TIMER = 0;
        break;

    case 3:
        if (G_FADE_INTERVAL > G_FADE_TIMER) {
            G_FADE_TIMER += 1;
            return;
        }

        step = G_COFF_STEP_R;
        G_COFF_REM_R = (s16)(G_COFF_REM_R - step);
        G_COFF_REM_G = (s16)(G_COFF_REM_G - G_COFF_STEP_G);
        G_COFF_REM_B = (s16)(G_COFF_REM_B - G_COFF_STEP_B);

        if (step > 0) {
            if (G_COFF_REM_R <= 0) {
                G_COFF_STEP_R = 0;
            }
        } else {
            if (G_COFF_REM_R >= 0) {
                G_COFF_STEP_R = 0;
            }
        }

        if (G_COFF_STEP_G > 0) {
            if (G_COFF_REM_G <= 0) {
                G_COFF_STEP_G = 0;
            }
        } else {
            if (G_COFF_REM_G >= 0) {
                G_COFF_STEP_G = 0;
            }
        }

        if (G_COFF_STEP_B > 0) {
            if (G_COFF_REM_B <= 0) {
                G_COFF_STEP_B = 0;
            }
        } else {
            if (G_COFF_REM_B >= 0) {
                G_COFF_STEP_B = 0;
            }
        }

        FUN_060add0c(G_FADE_TARGET, G_COFF_STEP_R, G_COFF_STEP_G, G_COFF_STEP_B);

        if (G_COFF_STEP_R == 0 && G_COFF_STEP_G == 0 && G_COFF_STEP_B == 0) {
            G_FADE_MODE = 0;
            if (G_FADE_TARGET == 0) {
                G_COFF_FLAGS_BF->bit26 = 1;
                G_COFF_REGS_S->r0 = G_COFF_END_R;
                G_COFF_FLAGS_BF->bit26 = 1;
                G_COFF_REGS_S->g0 = G_COFF_END_G;
                G_COFF_FLAGS_BF->bit26 = 1;
                G_COFF_REGS_S->b0 = G_COFF_END_B;
            } else {
                G_COFF_FLAGS_BF->bit26 = 1;
                G_COFF_REGS_S->r1 = G_COFF_END_R;
                G_COFF_FLAGS_BF->bit26 = 1;
                G_COFF_REGS_S->g1 = G_COFF_END_G;
                G_COFF_FLAGS_BF->bit26 = 1;
                G_COFF_REGS_S->b1 = G_COFF_END_B;
            }
        }

        G_FADE_TIMER = 0;
        break;

    default:
        break;
    }
}

/* @func 0x060ADD0C DECOMPILED */
void FUN_060add0c(u32 condition, s16 dr, s16 dg, s16 db)
{
    volatile CoffFlags *flags = G_COFF_FLAGS_BF;
    volatile CoffRegs *regs = G_COFF_REGS_S;
    u16 mask = 0x01FF;

    if (condition == 0) {
        flags->bit26 = 1;
        regs->r0 = (u16)((regs->r0 & mask) + dr);
        flags->bit26 = 1;
        regs->g0 = (u16)((regs->g0 & mask) + dg);
        flags->bit26 = 1;
        regs->b0 = (u16)((regs->b0 & mask) + db);
    } else {
        flags->bit26 = 1;
        regs->r1 = (u16)((regs->r1 & mask) + dr);
        flags->bit26 = 1;
        regs->g1 = (u16)((regs->g1 & mask) + dg);
        flags->bit26 = 1;
        regs->b1 = (u16)((regs->b1 & mask) + db);
    }
}

/* @func 0x060ADDF0 DECOMPILED */
void FUN_060addf0(void)
{
    volatile CoffFlags *flags = G_COFF_FLAGS_BF;
    volatile Vdp2ShadowRegs *regs = G_VDP2_SHADOW;

    flags->bit31 = 1;
    regs->w0 = (u16)((regs->w0 & 0x0FFF) | 0x3000);
    flags->bit31 = 1;
    regs->w12 = (u16)(regs->w12 & 0xFFBF);
    flags->bit31 = 1;
    regs->w0 = (u16)((regs->w0 & 0xFFDF) | 0x0020);
    flags->bit31 = 1;
    regs->w0 = (u16)(regs->w0 & 0xFFEF);
    flags->bit31 = 1;
    regs->w0 = (u16)((regs->w0 & 0xFFF0) | 0x0007);

    flags->bit31 = 1;
    regs->w4 = (u16)(regs->w4 & 0xFFF0);
    flags->bit31 = 1;
    regs->w4 = (u16)(regs->w4 & 0xFF0F);
    flags->bit31 = 1;
    regs->w4 = (u16)(regs->w4 & 0xF0FF);
    flags->bit31 = 1;
    regs->w4 = (u16)(regs->w4 & 0x0FFF);

    flags->bit31 = 1;
    regs->w6 = (u16)(regs->w6 & 0xFFF0);
    flags->bit31 = 1;
    regs->w6 = (u16)(regs->w6 & 0xFF0F);

    flags->bit31 = 1;
    regs->w4 = (u16)(regs->w4 & 0xFFF0);
    flags->bit31 = 1;
    regs->w4 = (u16)(regs->w4 & 0xFF0F);
    flags->bit31 = 1;
    regs->w4 = (u16)(regs->w4 & 0xF0FF);

    flags->bit31 = 1;
    regs->w6 = (u16)(regs->w6 & 0xFFF0);
    flags->bit31 = 1;
    regs->w6 = (u16)(regs->w6 & 0xFF0F);

    flags->bit31 = 1;
    regs->w8 = (u16)(regs->w8 & 0xFFFE);
    flags->bit31 = 1;
    regs->w8 = (u16)(regs->w8 & 0xFFFD);
    flags->bit31 = 1;
    regs->w8 = (u16)(regs->w8 & 0xFFFB);
    flags->bit31 = 1;
    regs->w8 = (u16)(regs->w8 & 0xFFF7);
    flags->bit31 = 1;
    regs->w8 = (u16)(regs->w8 & 0xFFEF);
    flags->bit31 = 1;
    regs->w8 = (u16)(regs->w8 & 0xFFDF);

    flags->bit31 = 1;
    regs->w10 = (u16)(regs->w10 & 0xFFFC);
    flags->bit31 = 1;
    regs->w10 = (u16)(regs->w10 & 0xFFF3);
    flags->bit31 = 1;
    regs->w10 = (u16)(regs->w10 & 0xFFCF);
    flags->bit31 = 1;
    regs->w10 = (u16)(regs->w10 & 0xFF3F);
    flags->bit31 = 1;
    regs->w10 = (u16)(regs->w10 & 0xFCFF);

    flags->bit31 = 1;
    regs->w12 = (u16)(regs->w12 & 0x7FFF);
    flags->bit31 = 1;
    regs->w12 = (u16)(regs->w12 & 0x8FFF);
    flags->bit31 = 1;
    regs->w12 = (u16)(regs->w12 & 0xFBFF);
    flags->bit31 = 1;
    regs->w12 = (u16)(regs->w12 & 0xFDFF);
    flags->bit31 = 1;
    regs->w12 = (u16)((regs->w12 & 0xFEFF) | 0x0100);
    flags->bit31 = 1;
    regs->w12 = (u16)(regs->w12 & 0xFFBF);
    flags->bit31 = 1;
    regs->w12 = (u16)(regs->w12 & 0xFFDF);
    flags->bit31 = 1;
    regs->w12 = (u16)(regs->w12 & 0xFFEF);
    flags->bit31 = 1;
    regs->w12 = (u16)(regs->w12 & 0xFFF7);
    flags->bit31 = 1;
    regs->w12 = (u16)(regs->w12 & 0xFFFB);
    flags->bit31 = 1;
    regs->w12 = (u16)(regs->w12 & 0xFFFD);
    flags->bit31 = 1;
    regs->w12 = (u16)(regs->w12 & 0xFFFE);

    flags->bit31 = 1;
    regs->w14 = (u16)(regs->w14 & 0xFFFC);
    flags->bit31 = 1;
    regs->w14 = (u16)(regs->w14 & 0xFFF3);
    flags->bit31 = 1;
    regs->w14 = (u16)(regs->w14 & 0xFFCF);
    flags->bit31 = 1;
    regs->w14 = (u16)(regs->w14 & 0xFF3F);
    flags->bit31 = 1;
    regs->w14 = (u16)(regs->w14 & 0xFCFF);

    flags->bit31 = 1;
    regs->w2 = (u16)(regs->w2 & 0xFFFE);
    flags->bit31 = 1;
    regs->w2 = (u16)(regs->w2 & 0xFFFD);
    flags->bit31 = 1;
    regs->w2 = (u16)(regs->w2 & 0xFFFB);
}

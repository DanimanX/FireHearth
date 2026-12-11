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

#define G_060ADD74 (*(u16 *)0x060ADD74)
#define G_060ADD76 (*(u16 *)0x060ADD76)
#define G_060ADDE8 (*(u16 *)0x060ADDE8)

#define G_060ADF22 (*(u16 *)0x060ADF22)
#define G_060ADF24 (*(u16 *)0x060ADF24)
#define G_060ADF28 (*(u32 *)0x060ADF28)
#define G_060ADF2C (*(u32 *)0x060ADF2C)
#define G_060ADF30 (*(u32 *)0x060ADF30)
#define G_060ADF34 (*(u16 *)0x060ADF34)
#define G_060ADF38 (*(u16 *)0x060ADF38)
#define G_060ADF3C (*(u16 *)0x060ADF3C)
#define G_060ADF40 (*(u16 *)0x060ADF40)
#define G_060ADF44 (*(u16 *)0x060ADF44)
#define G_060ADF48 (*(u16 *)0x060ADF48)
#define G_060AE0C8 (*(u16 *)0x060AE0C8)
#define G_060AE0CC (*(u32 *)0x060AE0CC)
#define G_060AE0D0 (*(u16 *)0x060AE0D0)
#define G_060AE0D4 (*(u16 *)0x060AE0D4)
#define G_060AE0D8 (*(u16 *)0x060AE0D8)
#define G_060AE0DC (*(u16 *)0x060AE0DC)
#define G_060AE0E0 (*(u16 *)0x060AE0E0)
#define G_060AE0E4 (*(u16 *)0x060AE0E4)
#define G_060AE0E8 (*(u16 *)0x060AE0E8)
#define G_060AE0EC (*(u16 *)0x060AE0EC)
#define G_060AE0F0 (*(u16 *)0x060AE0F0)
#define G_060AE256 (*(u16 *)0x060AE256)
#define G_060AE258 (*(u32 *)0x060AE258)
#define G_060AE25C (*(u16 *)0x060AE25C)
#define G_060AE260 (*(u16 *)0x060AE260)
#define G_060AE264 (*(u16 *)0x060AE264)
#define G_060AE268 (*(u16 *)0x060AE268)
#define G_060AE26C (*(u16 *)0x060AE26C)
#define G_060AE270 (*(u16 *)0x060AE270)
#define G_060AE274 (*(u16 *)0x060AE274)
#define G_060AE278 (*(u16 *)0x060AE278)
#define G_060AE350 (*(u16 *)0x060AE350)
#define G_060AE354 (*(u32 *)0x060AE354)
#define G_060AE358 (*(u16 *)0x060AE358)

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
                G_COFF_FLAGS |= 0x04000000UL;
                G_COFF_REGS[2] = G_COFF_END_R;
                G_COFF_FLAGS |= 0x04000000UL;
                G_COFF_REGS[3] = G_COFF_END_G;
                G_COFF_FLAGS |= 0x04000000UL;
                G_COFF_REGS[4] = G_COFF_END_B;
            } else {
                G_COFF_FLAGS |= 0x04000000UL;
                G_COFF_REGS[5] = G_COFF_END_R;
                G_COFF_FLAGS |= 0x04000000UL;
                G_COFF_REGS[6] = G_COFF_END_G;
                G_COFF_FLAGS |= 0x04000000UL;
                G_COFF_REGS[7] = G_COFF_END_B;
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
    u32 *work_ram_base;
    u32 mask;
    u32 channel;
    u32 result;
    s16 delta0;
    s16 delta1;
    s16 delta2;
    s16 delta3;
    s16 delta4;
    s16 delta5;

    (void)dr;
    (void)dg;
    (void)db;

    work_ram_base = (u32 *)0x060C3568;
    mask = G_060ADD76;
    channel = 1;

    if (condition) {
        FUN_060563cc(channel, 0x060C3568, G_060ADD74);

        delta0 = *(s16 *)(work_ram_base + 4);
        result = (*(u16 *)(work_ram_base + 4) & mask) + (u32)delta0;
        *(u16 *)(work_ram_base + 4) = (u16)result;

        FUN_060563cc(channel, 0x060C3568, G_060ADD74);

        delta1 = *(s16 *)(work_ram_base + 6);
        result = (*(u16 *)(work_ram_base + 6) & mask) + (u32)delta1;
        *(u16 *)(work_ram_base + 6) = (u16)result;

        FUN_060563cc(channel, 0x060C3568, G_060ADD74);

        delta2 = *(s16 *)(work_ram_base + 8);
        result = (*(u16 *)(work_ram_base + 8) & mask) + (u32)delta2;
        *(u16 *)(work_ram_base + 8) = (u16)result;
    } else {
        channel = 1;

        FUN_060563cc(channel, 0x060C3568, G_060ADDE8);

        delta3 = *(s16 *)(work_ram_base + 10);
        result = (*(u16 *)(work_ram_base + 10) & mask) + (u32)delta3;
        *(u16 *)(work_ram_base + 10) = (u16)result;

        FUN_060563cc(channel, 0x060C3568, G_060ADDE8);

        delta4 = *(s16 *)(work_ram_base + 12);
        result = (*(u16 *)(work_ram_base + 12) & mask) + (u32)delta4;
        *(u16 *)(work_ram_base + 12) = (u16)result;

        FUN_060563cc(channel, 0x060C3568, G_060ADDE8);

        delta5 = *(s16 *)(work_ram_base + 14);
        result = (*(u16 *)(work_ram_base + 14) & mask) + (u32)delta5;
        *(u16 *)(work_ram_base + 14) = (u16)result;
    }
}

/* @func 0x060ADDF0 DECOMPILED */
void FUN_060addf0(void)
{
    u32 one = 1;
    u16 mask_ff;
    u32 reg_base;
    u32 reg_ptr;
    u32 set_fn;
    u16 val;
    u16 mask;
    u16 mask_fff0;
    u16 mask_ff0f;
    u16 mask_ffef;
    u16 mask_fffe;
    u16 mask_fffd;
    u16 mask_fffb;
    u16 extra;

    mask_ff = G_060ADF22;
    reg_base = G_060ADF28;
    reg_ptr = G_060ADF2C;
    set_fn = G_060ADF30;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)reg_ptr;
    mask = G_060ADF24;
    val = (val & 0xFFFF) & mask_ff;
    val = val | mask;
    *(u16 *)reg_ptr = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    mask = G_060ADF34;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    mask = G_060ADF38;
    val = *(u16 *)reg_ptr;
    val = (val & 0xFFFF) & mask;
    val = val | 32;
    *(u16 *)reg_ptr = val;

    FUN_060563cc(reg_base, one, one);

    mask_ffef = G_060ADF3C;
    val = *(u16 *)reg_ptr;
    val = (val & 0xFFFF) & mask_ffef;
    *(u16 *)reg_ptr = val;

    FUN_060563cc(reg_base, one, one);

    mask_fff0 = G_060ADF40;
    val = *(u16 *)reg_ptr;
    val = (val & 0xFFFF) & mask_fff0;
    val = val | 7;
    *(u16 *)reg_ptr = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 4);
    val = (val & 0xFFFF) & mask_fff0;
    *(u16 *)(reg_ptr + 4) = val;

    FUN_060563cc(reg_base, one, one);

    mask_ff0f = G_060ADF44;
    val = *(u16 *)(reg_ptr + 4);
    val = (val & 0xFFFF) & mask_ff0f;
    *(u16 *)(reg_ptr + 4) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 4);
    mask = G_060ADF48;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 4) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 4);
    val = (val & 0xFFFF) & mask_ff;
    *(u16 *)(reg_ptr + 4) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 6);
    val = (val & 0xFFFF) & mask_fff0;
    *(u16 *)(reg_ptr + 6) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 6);
    val = (val & 0xFFFF) & mask_ff0f;
    *(u16 *)(reg_ptr + 6) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 4);
    val = (val & 0xFFFF) & mask_fff0;
    *(u16 *)(reg_ptr + 4) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 4);
    val = (val & 0xFFFF) & mask_ff0f;
    *(u16 *)(reg_ptr + 4) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 4);
    val = (val & 0xFFFF) & mask_ff0f;
    *(u16 *)(reg_ptr + 4) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 4);
    mask = G_060AE0D0;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 4) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 4);
    val = (val & 0xFFFF) & mask_ff;
    *(u16 *)(reg_ptr + 4) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 6);
    val = (val & 0xFFFF) & mask_fff0;
    *(u16 *)(reg_ptr + 6) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 6);
    val = (val & 0xFFFF) & mask_ff0f;
    *(u16 *)(reg_ptr + 6) = val;

    FUN_060563cc(reg_base, one, one);

    mask_fffe = G_060AE0D4;
    val = *(u16 *)(reg_ptr + 8);
    val = (val & 0xFFFF) & mask_fffe;
    *(u16 *)(reg_ptr + 8) = val;

    FUN_060563cc(reg_base, one, one);

    mask_fffd = G_060AE0D8;
    val = *(u16 *)(reg_ptr + 8);
    val = (val & 0xFFFF) & mask_fffd;
    *(u16 *)(reg_ptr + 8) = val;

    FUN_060563cc(reg_base, one, one);

    mask_fffb = G_060AE0DC;
    val = *(u16 *)(reg_ptr + 8);
    val = (val & 0xFFFF) & mask_fffb;
    *(u16 *)(reg_ptr + 8) = val;

    FUN_060563cc(reg_base, one, one);

    extra = mask_fff0 + 7;
    val = *(u16 *)(reg_ptr + 8);
    val = (val & 0xFFFF) & extra;
    *(u16 *)(reg_ptr + 8) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 8);
    val = (val & 0xFFFF) & mask_ffef;
    *(u16 *)(reg_ptr + 8) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 8);
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 8) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 10);
    mask = G_060AE0E0;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 10) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 10);
    mask = G_060AE0E4;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 10) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 10);
    mask = G_060AE0E8;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 10) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 10);
    mask = G_060AE0EC;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 10) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 10);
    mask = G_060AE0F0;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 10) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    mask = G_060AE0C8;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    mask = G_060AE25C;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    mask = G_060AE260;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    mask = G_060AE264;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    mask = G_060AE268;
    extra = G_060AE256;
    val = (val & 0xFFFF) & mask;
    val = val | extra;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    mask = G_060AE26C;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    val = (val & 0xFFFF) & mask_ffef;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    val = (val & 0xFFFF) & mask_fff0;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    val = (val & 0xFFFF) & mask_fffb;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    val = (val & 0xFFFF) & mask_ff0f;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 12);
    val = (val & 0xFFFF) & mask_ff;
    *(u16 *)(reg_ptr + 12) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 14);
    mask = G_060AE270;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 14) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 14);
    mask = G_060AE274;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 14) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 14);
    mask = G_060AE278;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 14) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 14);
    mask = G_060AE350;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 14) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 14);
    mask = G_060AE358;
    val = (val & 0xFFFF) & mask;
    *(u16 *)(reg_ptr + 14) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 2);
    val = (val & 0xFFFF) & mask_ff;
    *(u16 *)(reg_ptr + 2) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 2);
    val = (val & 0xFFFF) & mask_ff0f;
    *(u16 *)(reg_ptr + 2) = val;

    FUN_060563cc(reg_base, one, one);

    val = *(u16 *)(reg_ptr + 2);
}

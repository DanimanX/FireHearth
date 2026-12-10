/* ROM 0x06042338 */
// @func 0x06042338 DECOMPILED
#include "sh2.h"

/* Debug menu update and rendering routine (stage select, movie/scene player,
 * sound bank/track/SE/PCM tester, and build version display).  Handles button
 * auto-repeat via 0x060A6CD6, cursor navigation via 0x0607AF68 (2 items in
 * compact mode or 9 items when 0x060A6CD7 != 0), parameter editing, text
 * rendering through the context at 0x060A6CD8, and action dispatch on confirm
 * buttons (mask 0x60).  Returns -1 to launch stage/mode, 1 to play movie, or
 * 0 to remain in the menu. */

extern s32  FUN_06029fe4(s8 stage_id);
extern s32  FUN_0602de08(void);
extern void FUN_060265aa(void);
extern void FUN_06006b20(void *path);
extern s32  thunk_thunk_FUN_06006b28(u8 **out_ptr, void *pattern);
extern void FUN_06006be6(u8 **out_ptr, void *pattern);
extern void FUN_060422f4(u8 *ctx, const char *str);
extern void FUN_0604226e(u8 *ctx, s32 ch);
extern s32  FUN_06056354(const char *s1, const char *s2);
extern void FUN_06055f78(char *dst, const char *src, s32 len);
extern void vdp2_disable_display(void);
extern void FUN_060aeb48(void);
extern void FUN_0602c4fc(void);
extern void FUN_0602d046(void);
extern void FUN_060afb14(s32 arg);
extern void FUN_060afbd8(void);
extern void FUN_0602de0c(s8 movie_id);
extern void FUN_0602bf8e(s8 bank);
extern void scsp_cmd_dispatch(s8 track, s8 param);
extern void FUN_0602d06e(s8 se_id, s32 vol, s32 pan);
extern void FUN_0602d184(s32 pcm_id, s32 vol, s32 pan);
extern void FUN_0602c818(void);

#define PAD1_HELD         (*(volatile u16 *)0x060A13D0)
#define PAD1_TRIG         (*(volatile u16 *)0x060A13D2)
#define PAD2_HELD         (*(volatile u16 *)0x060A13D4)
#define PAD2_TRIG         (*(volatile u16 *)0x060A13D6)
#define REPEAT_TIMER      (*(volatile s8  *)0x060A6CD6)
#define FULL_MENU_FLAG    (*(volatile s8  *)0x060A6CD7)
#define MENU_CURSOR       (*(volatile s8  *)0x0607AF68)
#define MOVIE_ID          (*(volatile s8  *)0x0607AF58)
#define STAGE_ID          (*(volatile s8  *)0x0607AF59)
#define PREV_STAGE_ID     (*(volatile s8  *)0x0607AF5A)
#define SND_BANK          (*(volatile s8  *)0x0607AF5B)
#define SND_TRACK         (*(volatile s8  *)0x0607AF5C)
#define SND_PARAM         (*(volatile u8  *)0x0607AF5D)
#define FLAG_WORD         (*(volatile s16 *)0x0607AF5E)
#define SE_ID             (*(volatile s8  *)0x0607AF60)
#define PCM_ID            (*(volatile s16 *)0x0607AF62)
#define PCM_MAX_ID        (*(volatile s16 *)0x0607AF64)
#define PCM_MIN_ID        (*(volatile s16 *)0x0607AF66)
#define SE_TABLE_PTR      (*(volatile u32 **)0x060A4918)
#define TEXT_CTX          ((u8 *)0x060A6CD8)
#define STAGE_LOAD_ID     (*(volatile s16 *)0x060BFBCC)
#define FILE_PATH_BUF     ((volatile char *)0x060BFBD6)

static void print_2digits(u8 *ctx, s32 val)
{
    FUN_0604226e(ctx, (val / 10) + '0');
    FUN_0604226e(ctx, (val % 10) + '0');
}

static void print_3digits(u8 *ctx, s32 val)
{
    FUN_0604226e(ctx, (val / 100) + '0');
    FUN_0604226e(ctx, ((val / 10) % 10) + '0');
    FUN_0604226e(ctx, (val % 10) + '0');
}

s32 FUN_06042338(void)
{
    u16 trig;
    u16 held;
    u32 input;
    s32 delta;
    s32 limit;
    s32 v;
    s8 v8;
    u32 max_se;
    u8 *file_ptr;
    u8 *ctx;
    const char *hex_tab;
    s32 color;
    char ver_buf[16];

    trig = (u16)((PAD1_TRIG | PAD2_TRIG) & 0x006F);
    held = (u16)((PAD1_HELD | PAD2_HELD) & 0x006F);
    delta = 0;

    if (trig != 0) {
        REPEAT_TIMER = 0;
    } else if (held != 0) {
        REPEAT_TIMER = (s8)(REPEAT_TIMER + 1);
        if (REPEAT_TIMER >= 30) {
            trig = held;
            REPEAT_TIMER = 27;
        }
    }

    input = (u32)trig;

    if ((input & 1) != 0) {
        MENU_CURSOR = (s8)(MENU_CURSOR - 1);
        if (MENU_CURSOR < 0) {
            limit = (FULL_MENU_FLAG != 0) ? 9 : 2;
            MENU_CURSOR = (s8)(MENU_CURSOR + limit);
        }
    }

    if ((input & 2) != 0) {
        MENU_CURSOR = (s8)(MENU_CURSOR + 1);
        limit = (FULL_MENU_FLAG != 0) ? 9 : 2;
        if (MENU_CURSOR >= limit) {
            MENU_CURSOR = 0;
        }
    }

    if ((input & 8) != 0) {
        delta--;
    }
    if ((input & 4) != 0) {
        delta++;
    }

    if (delta != 0 || MENU_CURSOR == 7) {
        switch (MENU_CURSOR) {
        case 0:
            do {
                STAGE_ID = (s8)(STAGE_ID + delta);
                if (STAGE_ID < 0) {
                    STAGE_ID = (s8)(STAGE_ID + 82);
                } else if (STAGE_ID >= 82) {
                    STAGE_ID = 0;
                }
            } while (FUN_06029fe4(STAGE_ID) == 0);
            break;

        case 1:
            MOVIE_ID = (s8)(MOVIE_ID + delta);
            if (MOVIE_ID < 0) {
                MOVIE_ID = (s8)(MOVIE_ID + FUN_0602de08());
            } else if ((s32)MOVIE_ID >= FUN_0602de08()) {
                MOVIE_ID = 0;
            }
            break;

        case 2:
            SND_BANK = (s8)((SND_BANK + delta) & 127);
            break;

        case 3:
            SND_TRACK = (s8)(SND_TRACK + delta);
            if (SND_TRACK < 0) {
                SND_TRACK = (s8)(SND_TRACK + 70);
            } else if (SND_TRACK >= 70) {
                SND_TRACK = 0;
            }
            break;

        case 4:
            SND_PARAM = (u8)((s32)(s8)SND_PARAM + delta);
            break;

        case 5:
            v = (s32)FLAG_WORD + delta;
            v8 = (s8)v;
            if (v8 < 0) {
                v += 256;
            } else if ((s32)v8 >= 256) {
                v = 0;
            }
            FLAG_WORD = (s16)((s32)(s8)v | (s32)(s16)0x8000);
            break;

        case 6:
            max_se = *SE_TABLE_PTR;
            if (max_se != 0) {
                SE_ID = (s8)(SE_ID + delta);
                if (SE_ID < 0) {
                    SE_ID = (s8)(SE_ID + (s32)max_se);
                } else if ((u32)(s32)SE_ID >= max_se) {
                    SE_ID = 0;
                }
            }
            break;

        case 7:
            if (STAGE_ID != PREV_STAGE_ID) {
                STAGE_LOAD_ID = (s16)STAGE_ID;
                FUN_060265aa();
                FUN_06006b20((void *)0x060BFBD6);
                if (thunk_thunk_FUN_06006b28(&file_ptr, (void *)0x060A96A8) >= 0) {
                    PCM_MIN_ID = (s16)(((s32)(s8)file_ptr[4] - '0') * 1000 +
                                       ((s32)(s8)file_ptr[5] - '0') * 100 +
                                       ((s32)(s8)file_ptr[6] - '0') * 10 +
                                       ((s32)(s8)file_ptr[7] - '0'));
                    FUN_06006be6(&file_ptr, (void *)0x060A96A8);
                    PCM_MAX_ID = (s16)(((s32)(s8)file_ptr[4] - '0') * 1000 +
                                       ((s32)(s8)file_ptr[5] - '0') * 100 +
                                       ((s32)(s8)file_ptr[6] - '0') * 10 +
                                       ((s32)(s8)file_ptr[7] - '0'));
                } else {
                    PCM_MAX_ID = 0;
                    PCM_MIN_ID = 0;
                }
                PREV_STAGE_ID = STAGE_ID;
                PCM_ID = PCM_MIN_ID;
            }
            PCM_ID = (s16)(PCM_ID + delta);
            if (PCM_ID < PCM_MIN_ID) {
                PCM_ID = PCM_MAX_ID;
            } else if (PCM_ID > PCM_MAX_ID) {
                PCM_ID = PCM_MIN_ID;
            }
            break;

        default:
            break;
        }
    }

    ctx = TEXT_CTX;
    if (FULL_MENU_FLAG == 0) {
        ctx[6] = 1;
        ctx[7] = 3;
        ctx[8] = (u8)((MENU_CURSOR == 0) ? 1 : 2);
        FUN_060422f4(ctx, (const char *)0x060A96B0);
        print_2digits(ctx, (s32)STAGE_ID);

        ctx[6] = 1;
        ctx[7] = 5;
        ctx[8] = (u8)((MENU_CURSOR == 1) ? 1 : 2);
        FUN_060422f4(ctx, (const char *)0x060A96BC);
        print_2digits(ctx, (s32)MOVIE_ID + 1);
    } else {
        ctx[6] = 1;
        ctx[7] = 3;
        ctx[8] = (u8)((MENU_CURSOR == 0) ? 1 : 2);
        FUN_060422f4(ctx, (const char *)0x060A96C8);
        print_2digits(ctx, (s32)STAGE_ID);

        ctx[6] = 1;
        ctx[7] = 5;
        ctx[8] = (u8)((MENU_CURSOR == 1) ? 1 : 2);
        FUN_060422f4(ctx, (const char *)0x060A96D8);
        print_2digits(ctx, (s32)MOVIE_ID + 1);

        ctx[6] = 1;
        ctx[7] = 7;
        ctx[8] = (u8)((MENU_CURSOR == 2) ? 1 : 2);
        FUN_060422f4(ctx, (const char *)0x060A96E8);
        print_3digits(ctx, (s32)SND_BANK);

        ctx[6] = 1;
        ctx[7] = 9;
        ctx[8] = (u8)((MENU_CURSOR == 3) ? 1 : 2);
        FUN_060422f4(ctx, (const char *)0x060A96F4);
        print_2digits(ctx, (s32)SND_TRACK);

        ctx[6] = 1;
        ctx[7] = 11;
        ctx[8] = (u8)((MENU_CURSOR == 4) ? 1 : 2);
        FUN_060422f4(ctx, (const char *)0x060A9704);
        print_3digits(ctx, (s32)(u32)SND_PARAM);

        ctx[6] = 1;
        ctx[7] = 13;
        ctx[8] = (u8)((MENU_CURSOR == 5) ? 1 : 2);
        hex_tab = (const char *)0x060A9710;
        FUN_060422f4(ctx, (const char *)0x060A9724);
        v = (s32)FLAG_WORD & 0xFF;
        FUN_0604226e(ctx, (s32)(s8)hex_tab[v / 256]);
        FUN_0604226e(ctx, (s32)(s8)hex_tab[(v / 16) % 16]);
        FUN_0604226e(ctx, (s32)(s8)hex_tab[(v % 256) % 16]);

        ctx[6] = 1;
        ctx[7] = 15;
        ctx[8] = (u8)((MENU_CURSOR == 6) ? 1 : 2);
        FUN_060422f4(ctx, (const char *)0x060A9730);
        print_2digits(ctx, (s32)SE_ID);

        ctx[6] = 1;
        ctx[7] = 17;
        ctx[8] = (u8)((MENU_CURSOR == 7) ? 1 : 2);
        FUN_060422f4(ctx, (const char *)0x060A9740);
        v = (s32)PCM_ID;
        FUN_0604226e(ctx, ((v / 100) % 10) + '0');
        FUN_0604226e(ctx, ((v / 10) % 10) + '0');
        FUN_0604226e(ctx, (v % 10) + '0');

        ctx[6] = 1;
        ctx[7] = 19;
        ctx[8] = (u8)((MENU_CURSOR == 8) ? 1 : 2);
        FUN_060422f4(ctx, (const char *)0x060A974C);

        color = (FUN_06056354((const char *)0x0607AB4F,
                              (const char *)0x060A9758) == 0) ? 13 : 7;

        ctx[6] = 1;
        ctx[7] = 21;
        ctx[8] = (u8)color;
        FUN_06055f78(ver_buf, (const char *)0x0600202A, 6);
        ver_buf[6] = ' ';
        ver_buf[7] = ' ';
        FUN_06055f78(ver_buf + 8, (const char *)0x06002032, 6);
        ver_buf[14] = '\0';
        FUN_060422f4(ctx, ver_buf);

        ctx[6] = 1;
        ctx[7] = 22;
        ctx[8] = (u8)color;
        FUN_060422f4(ctx, (const char *)0x0607AB40);
    }

    if ((input & 0x60) != 0) {
        switch (MENU_CURSOR) {
        case 0:
            FUN_0602c4fc();
            FUN_0602d046();
            vdp2_disable_display();
            FUN_060aeb48();
            return -1;

        case 1:
            FUN_060afb14(0);
            FUN_060afbd8();
            FUN_060aeb48();
            FUN_060aeb48();
            vdp2_disable_display();
            FUN_0602de0c(MOVIE_ID);
            return 1;

        case 2:
        case 3:
        case 4:
            FILE_PATH_BUF[0] = 'S';
            FILE_PATH_BUF[1] = 'O';
            FILE_PATH_BUF[2] = 'U';
            FILE_PATH_BUF[3] = 'N';
            FILE_PATH_BUF[4] = 'D';
            FILE_PATH_BUF[5] = '\0';
            FUN_0602bf8e(SND_BANK);
            scsp_cmd_dispatch(SND_TRACK, (s8)SND_PARAM);
            PREV_STAGE_ID = -1;
            break;

        case 5:
            FUN_0602c4fc();
            FUN_0602d046();
            vdp2_disable_display();
            FUN_060aeb48();
            return -1;

        case 6:
            FUN_0602d06e(SE_ID, 0x80, 0);
            break;

        case 7:
            FUN_0602d184((s32)PCM_ID + 0x0000FFFFL, 0x80, 0);
            break;

        case 8:
            FUN_0602c818();
            break;

        default:
            break;
        }
    }

    return 0;
}

/* Translation unit tu_06031220 (0x06031220..0x060315E0) */
#include "sh2.h"

extern s32 FUN_060315e0(s32 err, s32 op);

typedef u32 (*bup_set_date_fn)(void *date);
typedef s32 (*bup_write_fn)(u32 device, void *dir, u32 data, u8 mode);
typedef s32 (*bup_read_fn)(u32 device, u32 *param1, u32 *param2);
typedef s32 (*bup_stat_fn)(u32 device, u32 *param);
typedef s32 (*bup_dir_fn)(u32 device, u32 a0, u32 a1, u32 *buf);

#define G_RTC_PTR    (*(volatile u8 * volatile *)0x060C0C80)
#define G_BUP_TBL    (*(u32 * volatile *)0x06000354)
#define G_BUP_DEV    (*(volatile u32 *)0x060A49BC)
#define SMPC_SF      (*(volatile u8 *)0x20100063)
#define SMPC_COMREG  (*(volatile u8 *)0x2010001F)

struct bup_date_t {
    u8 year;
    u8 month;
    u8 day;
    u8 hour;
    u8 min;
};

struct bup_dir_t {
    u8  filename[12];
    u8  comment[11];
    u8  language;
    u32 date;
    u32 datasize;
};

/* @func 0x06031220 DECOMPILED */
s32 FUN_06031220(const u8 *filename, const u8 *comment, u32 data_ptr, u32 data_size, u8 mode)
{
    struct bup_date_t dt;
    struct bup_dir_t dir;
    volatile u8 *rtc;
    const u8 *src;
    u8 *dst;
    s16 i;
    s32 retry;
    s32 err;
    s32 res;
    u8 b6;
    u8 b5;
    u8 b;
    bup_set_date_fn set_date_fn;
    bup_write_fn write_fn;

    src = filename;
    dst = dir.filename;
    i = 0;
    do {
        *dst = *src++;
        dst++;
        if (*src == 0) {
            break;
        }
        i++;
    } while (i < 11);
    *dst = 0;

    src = comment;
    dst = dir.comment;
    i = 0;
    do {
        *dst = *src++;
        dst++;
        if (*src == 0) {
            break;
        }
        i++;
    } while (i < 10);
    *dst = 0;

    dir.language = 1;

    rtc = G_RTC_PTR;
    b6 = rtc[6];
    b5 = rtc[5];
    dt.year = (u8)((((u32)(b6 >> 4)) * 232U) + (((u32)(b6 & 0x0FU)) * 100U)
                   + (((u32)(b5 >> 4)) * 10U) + (u32)(b5 & 0x0FU) + 68U);
    dt.month = (u8)(rtc[4] & 0x0FU);
    b = rtc[3];
    dt.day = (u8)(((b >> 4) * 10) + (b & 0x0FU));
    b = rtc[2];
    dt.hour = (u8)(((b >> 4) * 10) + (b & 0x0FU));
    b = rtc[1];
    dt.min = (u8)(((b >> 4) * 10) + (b & 0x0FU));

    set_date_fn = (bup_set_date_fn)G_BUP_TBL[10];
    dir.date = set_date_fn(&dt);
    dir.datasize = data_size;

    res = 0;
    for (retry = 0; retry < 5; retry++) {
        while ((SMPC_SF & 1) == 1) {
        }
        SMPC_SF = 1;
        SMPC_COMREG = 26;
        while ((SMPC_SF & 1) != 0) {
        }

        write_fn = (bup_write_fn)G_BUP_TBL[4];
        err = write_fn(G_BUP_DEV, &dir, data_ptr, mode);

        while ((SMPC_SF & 1) == 1) {
        }
        SMPC_SF = 1;
        SMPC_COMREG = 25;
        while ((SMPC_SF & 1) != 0) {
        }

        if (err == 0) {
            return (s32)G_BUP_DEV;
        }
        res = FUN_060315e0(err, 2);
        if (res != -8) {
            return res;
        }
    }

    return res;
}

/* @func 0x060313BE DECOMPILED */
s32 FUN_060313be(u32 *param1, u32 *param2)
{
    s32 err;
    s32 res;
    s32 retry;
    bup_read_fn read_fn;

    while ((SMPC_SF & 1) == 1) {
    }
    SMPC_SF = 1;
    SMPC_COMREG = 26;
    while ((SMPC_SF & 1) != 0) {
    }

    for (retry = 0; retry < 5; retry++) {
        read_fn = (bup_read_fn)G_BUP_TBL[5];
        err = read_fn(G_BUP_DEV, param1, param2);
        if (err == 0) {
            while ((SMPC_SF & 1) == 1) {
            }
            SMPC_SF = 1;
            SMPC_COMREG = 25;
            while ((SMPC_SF & 1) != 0) {
            }
            return (s32)G_BUP_DEV;
        }
        res = FUN_060315e0(err, 1);
        if (res != -7) {
            break;
        }
    }

    while ((SMPC_SF & 1) == 1) {
    }
    SMPC_SF = 1;
    SMPC_COMREG = 25;
    while ((SMPC_SF & 1) != 0) {
    }

    return res;
}

/* @func 0x06031462 DECOMPILED */
s32 FUN_06031462(u32 *param)
{
    s32 err;
    s32 res;
    s32 attempt_count;
    bup_stat_fn stat_fn;

    while ((SMPC_SF & 1) == 1) {
    }
    SMPC_SF = 1;
    SMPC_COMREG = 26;
    while ((SMPC_SF & 1) != 0) {
    }

    for (attempt_count = 0; attempt_count < 5; attempt_count++) {
        stat_fn = (bup_stat_fn)G_BUP_TBL[6];
        err = stat_fn(G_BUP_DEV, param);
        if (err == 0) {
            while ((SMPC_SF & 1) == 1) {
            }
            SMPC_SF = 1;
            SMPC_COMREG = 25;
            while ((SMPC_SF & 1) != 0) {
            }
            return (s32)G_BUP_DEV;
        }
        res = FUN_060315e0(err, 3);
        if (res != -9) {
            break;
        }
    }

    while ((SMPC_SF & 1) == 1) {
    }
    SMPC_SF = 1;
    SMPC_COMREG = 25;
    while ((SMPC_SF & 1) != 0) {
    }

    return res;
}

/* @func 0x06031502 DECOMPILED */
s32 FUN_06031502(u32 a0)
{
    u32 frame[9];
    bup_dir_fn fn = (bup_dir_fn)G_BUP_TBL[7];
    s32 v = fn(G_BUP_DEV, a0, 1, frame);

    if (v < 0) {
        return -v;
    }
    return v;
}

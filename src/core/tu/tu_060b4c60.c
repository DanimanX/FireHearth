/* Translation unit tu_060b4c60 (0x060B4C60..0x060B52C0) */
#include "sh2.h"

extern s32  FUN_060b553a(s32 err_code);
extern s32  gfs_get_file_info();
extern void FUN_060bc840(u8 *cd_stat);
extern void FUN_060bd8f4(void);
extern s32  FUN_060b4a18(s32 *obj);
extern s32  FUN_060b5a1a(s32 *sub, ...);
extern s32  FUN_060b55ac(s32 *obj);
extern s32  FUN_060bab3a(s32 *obj);
extern s32  FUN_060bb394(s32 *obj, s32 count, s32 zero);
extern s32  FUN_060bab5a(s32 *obj);
extern u32  FUN_060baa6a(u8 *obj);
extern u32  FUN_060b5872(u32 p);
extern u32  FUN_060b5918(u32 p);
extern u32  FUN_060b5aea(u32 p);
extern void FUN_060b55e4(u32 p);
extern s32  FUN_060bab2a(u8 *sub, u32 val);
extern u32  FUN_060bab54(u32, u32);
extern u32  FUN_060bb784(u8 *inner);

s32  FUN_060b4d90(s32 *obj, s32 param2, s32 param3, s32 param4);
void FUN_060b4f6c(u8 *obj, u32 *out_a, u32 *out_b);
u32  FUN_060b4fd4(u8 *obj);
u32  FUN_060b4ffe(u32 p);
u32  FUN_060b519e(u8 *obj, u32 value);

/* @func 0x060B4C60 DECOMPILED */
s32 FUN_060b4c60(u8 *gfs, s32 nsct, void *buf, s32 bsize)
{
    u8  *base;
    s32  old_para;
    s32  err;
    s32  timer;
    s32  nbyte;
    s32  stat;
    u32  atr;
    u8   cd_stat[12];

    if (gfs == (u8 *)0) {
        return FUN_060b553a(-11);
    }

    base = gfs + 12;
    old_para = (s32)FUN_060b519e(gfs, 0x7FFFFFFFu);
    if (old_para != 0) {
        old_para = 0x7FFFFFFF;
    }

    err = FUN_060b4d90((s32 *)gfs, nsct, (s32)buf, bsize);
    if (err != 0) {
        *(s32 *)(base + 92) = old_para;
        return err;
    }

    gfs_get_file_info(gfs, 0, 0, 0, &atr);
    timer = -1;

    for (;;) {
        err = (s32)FUN_060b4ffe((u32)gfs);
        if (err == 0) {
            break;
        }
        if (err < 0) {
            *(s32 *)(base + 92) = old_para;
            return err;
        }
        if (*(s32 *)(gfs + 108 + 52) == 6) {
            break;
        }

        if (*(s32 *)(base + 28) == 0) {
            if (timer < 0) {
                FUN_060bc840(cd_stat);
                if ((cd_stat[0] & 15) != 2 && (atr & 64) == 0) {
                    timer = 0;
                }
            }

            FUN_060bd8f4();

            if (timer > 3000) {
                FUN_060b4f6c(gfs, (u32 *)&stat, (u32 *)&nbyte);
                if (nbyte <= 0) {
                    *(s32 *)(base + 92) = old_para;
                    return FUN_060b553a(-22);
                }
            }

            if (timer >= 0) {
                timer++;
            }
        }
    }

    FUN_060b4f6c(gfs, (u32 *)&stat, (u32 *)&nbyte);
    FUN_060b553a(0);
    *(s32 *)(base + 92) = old_para;
    return nbyte;
}

/* @func 0x060B4D90 DECOMPILED */
s32 FUN_060b4d90(s32 *obj, s32 param2, s32 param3, s32 param4)
{
    s32 result;
    s32 *sub_base;
    s32 *field12;
    s32 *field20;
    s32 field20_value;
    s32 clamped_count;
    s32 success;
    s32 type_field;
    s32 stack_ptr;
    s32 flags;
    s32 callback_result;

    success = 0;
    result = 0;

    if (obj == 0) {
        result = FUN_060b553a(-11);
        goto done;
    }

    sub_base = obj + 108;
    field12 = obj + 12;
    field20 = (s32 *)(field12 + 5);
    field20_value = *field20;

    FUN_060b4a18(field12);

    clamped_count = field20_value - 0;
    if (clamped_count < param2)
        clamped_count = param2;

    if (clamped_count < 0) {
        result = FUN_060b553a(-17);
        goto done;
    }

    type_field = *(obj + 4);
    if (type_field == 0) {
        FUN_060b5a1a(field12);
        success = 1;
    }

    stack_ptr = (s32)&flags;
    flags = 0;
    *(obj + 4) = 1;
    callback_result = gfs_get_file_info(obj, clamped_count, 0, stack_ptr);

    if (callback_result & 64) {
        FUN_060bab3a(sub_base);
        FUN_060bb394(sub_base, 0, 0);
    } else {
        s32 type_at_52;
        type_at_52 = *(s32 *)((char *)sub_base + 52);
        if (type_at_52 == 0 || type_at_52 == 6) {
            FUN_060bab3a(sub_base);
            FUN_060bb394(sub_base, param3, param4);
            FUN_060bab5a(sub_base);
            success = 1;
        }
    }

    if (success == 0) {
        result = FUN_060b553a(-16);
        goto done;
    }

    FUN_060b55ac(obj);
    *(obj + 8) = 1;
    result = FUN_060b553a(0);

done:
    return result;
}

/* @func 0x060B4E82 DECOMPILED */
s32 FUN_060b4e82(u32 *obj, s32 limit)
{
    s32 distance;

    if (obj == 0)
        return FUN_060b553a(-11);
    if (obj[1] != 0)
        return FUN_060b553a(-16);

    distance = (s32)(*(u32 *)((u8 *)obj + 32) - FUN_060b4a18((s32 *)obj));

    if (distance < limit)
        FUN_060b5a1a((s32 *)((u8 *)obj + 12), (u32)distance);
    else
        FUN_060b5a1a((s32 *)((u8 *)obj + 12), (u32)limit);

    obj[1] = 2;
    obj[2] = 1;
    FUN_060b55ac((s32 *)obj);
    return FUN_060b553a(0);
}

/* @func 0x060B4F6C DECOMPILED */
void FUN_060b4f6c(u8 *obj, u32 *out_a, u32 *out_b)
{
    u32 flags;

    if (obj == 0) {
        FUN_060b553a(-11);
        goto done;
    }

    *out_a = *(u32 *)(obj + 4);

    gfs_get_file_info(obj, 0, 0, 0, &flags);

    if (flags & 64) {
        *out_b = 0;
        goto done;
    }

    if (*(u32 *)(obj + 4) == 2)
        *out_b = FUN_060baa6a(obj);
    else
        *out_b = *(u32 *)(obj + 116);   /* ((u8 *)obj + 108) + 8 */

done:
    FUN_060b553a(0);
}

/* @func 0x060B4FD4 DECOMPILED */
u32 FUN_060b4fd4(u8 *obj)
{
    u8 *inner = obj + 0x0c;

    if (*(u32 *)(inner + 28) == 0) {
        u32 res = FUN_060bb784(inner);
        if (res == 2)
            *(u32 *)(obj + 0x08) = 1;
    }
    return *(u32 *)(obj + 0x08);
}

/* @func 0x060B4FFE DECOMPILED */
u32 FUN_060b4ffe(u32 p)
{
    u32 v;

    if (p == 0)
        return (u32)FUN_060b553a(-11);

    if (*(u32 *)(p + 8) == 0)
        goto done;
    if (*(u32 *)(p + 8) == 0xFFFFFFFFu)
        return FUN_060b4fd4((u8 *)p);

    v = FUN_060b5872(p);
    if ((s32)v < 0)
        return v;

    if (FUN_060b5918(p) == 6) {
        v = FUN_060b5872(p);
        if ((s32)v < 0)
            return v;
        if (FUN_060b5aea(p) != 0) {
            *(u32 *)(p + 4) = 0;
            *(u32 *)(p + 8) = 0;
            FUN_060b55e4(p);
        }
    }

done:
    FUN_060b553a(0);
    return *(u32 *)(p + 8);
}

/* @func 0x060B5140 DECOMPILED */
s32 FUN_060b5140(u8 *handle, u32 arg1)
{
    u32 status;
    s32 ret;

    if (handle == (u8 *)0) {
        return FUN_060b553a(-11);
    }

    gfs_get_file_info(handle, 0, 0, 0, &status);
    if ((status & 0x40u) != 0) {
        return -17;
    }

    *(u32 *)(handle + 108 + 56) = arg1;
    ret = FUN_060bab2a(handle + 108, arg1);
    FUN_060b553a(0);
    return ret;
}

/* @func 0x060B519E DECOMPILED */
u32 FUN_060b519e(u8 *obj, u32 value)
{
    u32 out;
    u32 old;

    if (obj == 0)
        return (u32)FUN_060b553a(-11);

    gfs_get_file_info(obj, 0, 0, &out);
    if ((out & 64) != 0)
        return (u32)-17;

    old = *(u32 *)(obj + 104);
    *(u32 *)(obj + 104) = value;
    FUN_060b553a(0);
    return old;
}

/* @func 0x060B51FA DECOMPILED */
s32 FUN_060b51fa(u32 handle, u32 arg)
{
    u32 buf[2];

    if (handle == 0)
        return FUN_060b553a(-11);

    buf[1] = arg;
    gfs_get_file_info(handle, 0, 0, 0, &buf[0]);

    if ((buf[0] & 64) != 0)
        return -17;

    buf[1] = FUN_060bab54(handle + 108, buf[1]);
    FUN_060b553a(0);
    return (s32)buf[1];
}

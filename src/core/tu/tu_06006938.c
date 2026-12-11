/* Translation unit tu_06006938 (0x06006938..0x06006B20, 488 bytes)
 *
 * Buffered stream reader: close handle, read bytes with 2048-byte sector
 * fast-path, refill 0x2000-byte buffer, and clear active directory flag.
 *
 * Note: all 4 functions call external routines via PC-relative pool loads
 * (unrelocated 0x00000000 in .o), so verify_func.py reports CLOSE/PARTIAL
 * rather than MATCHING.
 */
#include "sh2.h"

extern void gfs_close(void);
extern void FUN_06055f78(void);
extern void FUN_060b4c60(void);
extern void FUN_060b47c2(void);
extern void FUN_06056354(void);
extern void FUN_06056368(void);
extern void gfs_name_to_id(void);
extern void FUN_060b4724(void);
extern void FUN_06006c9c(void);

#define G_0608F090 (*(u8 *)0x0608F090)

#define CALL_GFS_CLOSE ((void (*)(u32))(void *)gfs_close)
#define CALL_06055F78  ((void (*)(void *, void *, s32))(void *)FUN_06055f78)
#define CALL_060B4C60  ((s32 (*)(u32, s32, void *, s32))(void *)FUN_060b4c60)
#define CALL_060B47C2  ((s32 (*)(void *))(void *)FUN_060b47c2)

typedef struct {
    u8 *ptr;      /* +0x00 */
    s32 avail;    /* +0x04 */
    u8 *buf;      /* +0x08 */
    u32 handle;   /* +0x0C */
    u16 status;   /* +0x10 */
} StreamDesc;

s32 FUN_06006a02(StreamDesc *p);

/* ROM 0x06006938 */
// @func 0x06006938 DECOMPILED
void FUN_06006938(StreamDesc *o)
{
    CALL_GFS_CLOSE(o->handle);
    o->handle = 0;
    o->status = 0;
}

/* ROM 0x06006952 */
// @func 0x06006952 DECOMPILED
s32 FUN_06006952(StreamDesc *desc, u8 *dst, s32 len)
{
    s32 total;
    s32 avail;
    s32 sectors;
    s32 n;

    avail = desc->avail;
    if (avail >= len) {
        CALL_06055F78(dst, desc->ptr, len);
        desc->avail -= len;
        desc->ptr += len;
        return len;
    }

    total = 0;
    if (avail > 0) {
        CALL_06055F78(dst, desc->ptr, avail);
        dst += desc->avail;
        len -= desc->avail;
        total = desc->avail;
    }

    sectors = len / 2048;
    if (sectors != 0) {
        n = sectors << 11;
        CALL_060B4C60(desc->handle, sectors, dst, n);
        dst += n;
        len -= n;
        total += n;
    }

    FUN_06006a02(desc);
    CALL_06055F78(dst, desc->ptr, len);
    total += len;
    desc->avail -= len;
    desc->ptr += len;
    return total;
}

/* ROM 0x06006A02 */
// @func 0x06006A02 DECOMPILED
s32 FUN_06006a02(StreamDesc *p)
{
    s32 h;

    h = CALL_060B4C60(p->handle, 4, p->buf, 0x2000);
    p->avail = h;
    if (h == 0) {
        p->status = 1;
        return -1;
    }
    p->ptr = p->buf;
    return p->avail;
}

/* Unlisted retail helper at ROM 0x06006A34 */
void *FUN_06006a34(void)
{
    return (void *)0x0608F090;
}

/* Unlisted retail helper at ROM 0x06006A3A */
s16 FUN_06006a3a(void)
{
    if (G_0608F090 == 0) {
        return *(s16 *)0x0608F0A0;
    }
    return *(s16 *)0x0608F0A2;
}

/* ROM 0x06006A50 */
// @func 0x06006A50 DECOMPILED
void FUN_06006a50(void)
{
    if (G_0608F090 != 0) {
        G_0608F090 = 0;
        CALL_060B47C2((void *)0x06085178);
    }
}

/* Unlisted retail helper at ROM 0x06006A90 */
s32 FUN_06006a90(s8 *name, s32 flag)
{
    s8 *cur = (s8 *)0x0608F090;
    s8 first = *cur;
    s32 r;

    if (first != 0 && first == *name) {
        if (((s32 (*)(s8 *, s8 *))(void *)FUN_06056354)(cur, name) == 0) {
            return 0;
        }
    }

    FUN_06006a50();
    *(s16 *)0x0608F0A2 = 0;
    ((void (*)(s8 *, s8 *))(void *)FUN_06056368)(cur, name);

    *(s32 *)0x06086984 = 1;
    *(u32 *)0x0608698C = 0x06086990;
    *(s32 *)0x06086988 = 0x5A0;

    r = ((s32 (*)(s8 *))(void *)gfs_name_to_id)(name);
    if (flag == 0 && r < 0) {
        return r;
    }

    r = ((s32 (*)(s32, void *))(void *)FUN_060b4724)(r, (void *)0x06086984);
    if (flag == 0 && r < 0) {
        return r;
    }

    *(s16 *)0x0608F0A2 = (s16)r;
    ((void (*)(s32))(void *)FUN_06006c9c)(r);
    return CALL_060B47C2((void *)0x06086984);
}

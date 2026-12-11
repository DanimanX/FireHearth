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

#define G_0608F090 (*(u8 *)0x0608F090)

#define CALL_GFS_CLOSE ((void (*)(u32))0x060B4954)
#define CALL_06055F78  ((void (*)(void *, void *, s32))0x06055F78)
#define CALL_060B4C60  ((s32 (*)(u32, s32, void *, s32))0x060B4C60)
#define CALL_060B47C2  ((s32 (*)(void *))0x060B47C2)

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

/* ROM 0x06006A50 */
// @func 0x06006A50 DECOMPILED
void FUN_06006a50(void)
{
    if (G_0608F090 != 0) {
        G_0608F090 = 0;
        CALL_060B47C2((void *)0x06085178);
    }
}

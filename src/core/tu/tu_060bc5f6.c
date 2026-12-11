/* Translation unit tu_060bc5f6 (0x060BC5F6..0x060BC724, 302 bytes)
 *
 * CD / GFS driver channel control and request-queuing routines operating on
 * the driver state block pointed to by *(Drv_060bc5f6 **)0x060C47F8.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - All 3 functions are DECOMPILED (PARTIAL 71% / 84% / 86%): in retail
 *     these routines shared a larger GFS library TU with FUN_060bc840,
 *     FUN_060bcff4, and FUN_060bd060 (called via PC-relative bsr rather than
 *     indirect jsr @rN) and interleaved inline literal pools.
 */
#include "sh2.h"

extern void FUN_060bcff4(void);
extern void FUN_060bc840(void);
extern void FUN_060b7814(void);
extern void FUN_060b279c(void);
extern void FUN_060bd060(void);

typedef struct {
    u8  pad0[24];
    s8  slots[32];      /* +0x18 (24) */
    u32 key;            /* +0x38 (56) */
    u8  pad1[0x2C8];
    u32 f304;           /* +0x304 */
    u32 f308;           /* +0x308 */
    u32 pending;        /* +0x30C */
    u32 req_a;          /* +0x310 */
    u32 req_b;          /* +0x314 */
    u32 req_c;          /* +0x318 */
    u32 req_zero;       /* +0x31C */
    u32 req_d;          /* +0x320 */
    u32 req_e;          /* +0x324 */
} Drv_060bc5f6;

#define G_060C47F8 (*(Drv_060bc5f6 **)0x060C47F8)

#define CALL_060BCFF4 ((void (*)(u32 *))(void *)FUN_060bcff4)
#define CALL_060BC840 ((u32 (*)(u8 *))(void *)FUN_060bc840)
#define CALL_060B7814 ((void (*)(u32))(void *)FUN_060b7814)
#define CALL_060B279C ((void (*)(u32))(void *)FUN_060b279c)
#define CALL_060BD060 ((void (*)(u8 *))(void *)FUN_060bd060)

/* ROM 0x060BC5F6 */
// @func 0x060BC5F6 DECOMPILED
s32 FUN_060bc5f6(u32 id, u32 key)
{
    u32 local;

    if (id != 0xFF && G_060C47F8->slots[id] != 1)
        return -7;

    if (G_060C47F8->key != key)
        return -9;

    G_060C47F8->f304 = 1;
    G_060C47F8->f308 = id;

    CALL_060BCFF4(&local);
    return 0;
}

/* ROM 0x060BC656 */
// @func 0x060BC656 DECOMPILED
s32 FUN_060bc656(u32 handle, u32 expect)
{
    u8 buffer[12];
    u16 status;

    if (G_060C47F8->key != expect)
        return -9;

    status = (u16)CALL_060BC840(buffer);
    if ((status & 32) != 0)
        return -13;
    if ((buffer[0] & 15) == 7)
        return -14;

    CALL_060B7814(0xFFEFu);
    CALL_060B279C(handle);
    return 0;
}

/* ROM 0x060BC6B8 */
// @func 0x060BC6B8 DECOMPILED
s32 FUN_060bc6b8(u32 a, u32 b, u32 c, u32 d, u32 e)
{
    u8 buf[4];

    if (G_060C47F8->pending != 0)
        return -1;

    G_060C47F8->pending  = 1;
    G_060C47F8->req_a    = a;
    G_060C47F8->req_b    = b;
    G_060C47F8->req_c    = c;
    G_060C47F8->req_zero = 0;
    G_060C47F8->req_d    = d;
    G_060C47F8->req_e    = e;

    CALL_060BD060(buf);
    return 0;
}

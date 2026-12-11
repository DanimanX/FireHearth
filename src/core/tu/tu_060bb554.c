/* Translation unit tu_060bb554 (0x060BB554..0x060BB898, 836 bytes) */
#include "sh2.h"

extern s32 FUN_060bb8e2(s32 *out_fad, s32 mode);
extern s32 FUN_060bb9f2(u8 *ctx, s32 val, s32 *out_status);
extern s32 FUN_060bba78(u8 *obj, s32 *out_count, s32 *out_status);
extern void FUN_060bbdbc(u8 *ctx);
extern s32 FUN_060bbdd4(u8 *ctx);
extern s32 FUN_060bbdf0(u32 a, u32 b, s32 c);
extern void FUN_060bc054(u8 *ctx, u32 *arg);
extern s32 FUN_060bc066(u8 *ctx);
extern s32 FUN_060bc0a2(u8 *ctx);
extern s32 FUN_060bc0da(u8 *ctx);
extern void FUN_060bc0e6(u8 *ctx);
extern s32 FUN_060bc656(u8 *param, u32 arg);

#define G_060C46C8 (*(u8 **)0x060C46C8)

/* @func 0x060BB554 DECOMPILED */
/* Copy-out helper: writes selected fields of the record at p through the seven
 * optional output pointers, each guarded by a NULL test.
 *
 * Arguments: p in r4, then r5, r6, r7 and four stack words at sp+0, sp+4,
 * sp+8 and sp+12, i.e. eight arguments.  The 6th (sp+4) is read first, at
 * 0x060BB554, into r1.
 *
 *   0x060BB556  if (r5) *r5 = *(u32 *)(p + 0)
 *   0x060BB55E  if (r6) *r6 = *(u32 *)(p + 4)
 *   0x060BB566  if (*(u32 *)(sp+8))  *(u32 *)(sp+8) = (u32)*(u8 *)(p + 14)
 *               -- `mov.b @(14,r4)` / `mov r0,r2` / `extu.b`
 *   0x060BB576  if (r7) *r7 = *(u32 *)(p + 16)
 *   0x060BB57E  if (*(u32 *)sp)      *(u32 *)sp = *(u32 *)(p + 20)
 *   0x060BB58A  if (*(u32 *)(sp+12)) *(u32 *)(sp+12) = (u32)*(u8 *)(p + 15)
 *   0x060BB59A  if (r1) -- the 6th argument:
 *               f = extu.b of the byte at p+15;
 *               `mov #8,r3` / `and` / `tst`: if (f & 8) the next test runs,
 *               `mov #16,r2` / `and` / `tst`: if (f & 16) *r1 = 0 (store in the
 *               `bra` delay slot at 0x060BB5BC), otherwise *r1 =
 *               *(u32 *)(p + 16) - *(u32 *)(p + 24).
 *               So *r1 is zero only when both bits 8 and 16 are set.
 * `rts` / `nop` and no r0 store: the routine is void. */
void FUN_060bb554(u32 p, u32 *o0, u32 *o4, u32 *o16,
                  u32 *o20, u32 *odelta, u32 *o14, u32 *o15)
{
    if (o0 != 0)                            /* tst r5,r5 / bt */
        *o0 = *(volatile u32 *)(p + 0);

    if (o4 != 0)                            /* tst r6,r6 / bt */
        *o4 = *(volatile u32 *)(p + 4);

    if (o14 != 0)                           /* mov.l @(8,r15),r0 */
        *o14 = (u32)*(volatile u8 *)(p + 14);

    if (o16 != 0)                           /* tst r7,r7 / bt */
        *o16 = *(volatile u32 *)(p + 16);

    if (o20 != 0)                           /* mov.l @r15,r0 */
        *o20 = *(volatile u32 *)(p + 20);

    if (o15 != 0)                           /* mov.l @(12,r15),r0 */
        *o15 = (u32)*(volatile u8 *)(p + 15);

    if (odelta != 0) {                      /* tst r1,r1 / bt */
        u32 f = (u8)*(volatile u8 *)(p + 15);

        if ((f & 8u) != 0u && (f & 16u) != 0u)
            *odelta = 0;                    /* bra delay: mov.l r2,@r1 */
        else
            *odelta = *(volatile u32 *)(p + 16) - *(volatile u32 *)(p + 24);
    }
}

/* @func 0x060BB784 DECOMPILED */
s32 FUN_060bb784(u8 *obj)
{
    u8 *ctx;
    u32 buf[5];
    u8 *buf_bytes;

    ctx = obj + 28;
    if (FUN_060bc0da(ctx) == 0) {
        return 8;
    }

    buf_bytes = (u8 *)buf;
    buf[0] = 3;
    buf[2] = 3;
    buf_bytes[16] = 0xFF;

    if (FUN_060bc656(buf_bytes, *(u32 *)(ctx + 28)) != 0) {
        return 8;
    }

    return 2;
}

/* GFS CD transfer vtable helper 0x060BB5CA (unlisted in symbols.txt) */
s32 FUN_060bb5ca(u8 *obj)
{
    u8 *ctx = obj + 28;
    s32 status;
    s32 fad;
    s32 count;
    u32 cmd[5];
    u8 *g;

    if (FUN_060bb9f2(ctx, FUN_060bb8e2(&fad, 0), &status) == 0) {
        return status;
    }

    if (FUN_060bc0da(ctx) != 0) {
        if (*(s32 *)(ctx + 44) > fad) {
            return 2;
        }
        FUN_060bc0e6(ctx);
        if (*(s32 *)(obj + 84) == *(s32 *)(obj + 88)) {
            g = G_060C46C8;
            if (*(s32 *)(g + 0xB0) <= fad) {
                *(u32 *)(g + 0xAC) = *(u32 *)(g + 0xB0);
                return 4;
            }
        }
        return 2;
    }

    if (FUN_060bba78(obj, &count, &status) == 0) {
        return status;
    }
    if (FUN_060bc0a2(ctx) == 0) {
        return 8;
    }
    if (FUN_060bc066(ctx) == 0) {
        return 8;
    }

    cmd[0] = 1;
    cmd[1] = *(u32 *)(ctx + 40);
    cmd[2] = 1;
    cmd[3] = *(u32 *)(ctx + 44) - cmd[1];
    ((u8 *)cmd)[16] = 0;

    status = FUN_060bc656((u8 *)cmd, *(u32 *)(ctx + 28));
    if (status != 0) {
        return 8;
    }

    *(u32 *)(obj + 88) += (u32)count;
    g = G_060C46C8;
    *(u32 *)(g + 0xAC) = cmd[1];
    *(u32 *)(g + 0xB0) = *(u32 *)(ctx + 44);
    return 1;
}

/* GFS CD transfer vtable helper 0x060BB6FC (unlisted in symbols.txt) */
void FUN_060bb6fc(u8 *obj, s32 reset_flag)
{
    u8 *ctx = obj + 28;
    s32 fad;
    u32 arg;
    u8 *g;

    if (reset_flag != 0) {
        g = G_060C46C8;
        *(u32 *)(g + 0xB0) = 0;
        *(u32 *)(g + 0xAC) = 0;
        FUN_060bbdbc(ctx);
        arg = 3;
        FUN_060bc054(ctx, &arg);
    }

    if (FUN_060bc0da(ctx) != 0) {
        FUN_060bc0e6(ctx);
        FUN_060bb8e2(&fad, 0);
        g = G_060C46C8;
        if (*(s32 *)(g + 0xB0) <= fad) {
            *(u32 *)(g + 0xAC) = *(u32 *)(g + 0xB0);
        }
    }
}

/* GFS CD transfer vtable helper 0x060BB7D6 (unlisted in symbols.txt) */
s32 FUN_060bb7d6(u8 *obj)
{
    return FUN_060bbdd4(obj + 28);
}

/* GFS CD transfer vtable helper 0x060BB7E2 (unlisted in symbols.txt) */
s32 FUN_060bb7e2(u32 a, u32 b)
{
    return FUN_060bbdf0(a, b, 0);
}

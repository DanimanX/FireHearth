/* Translation unit tu_0600f802 (0x0600F802..0x0600F8F4, 242 bytes)
 *
 * Byte-table lookup, 2D vector/Euler physics step, object field history
 * snapshot, and fixed-point projection helper.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_0600f802 (26B): DECOMPILED (uses shared pool literal 0x06058160)
 *   - mkr_phys_apply_vel (18B): MATCHING
 *   - mkr_phys_euler_step (30B): MATCHING
 *   - FUN_0600f84c (70B): DECOMPILED (CLOSE 100%: 69/70 bytes identical; only
 *                         the PC-relative mov.w displacement for 0x00FC differs
 *                         because the retail pool at 0x0600F8C4 begins with
 *                         4 halfwords from earlier functions)
 *   - FUN_0600f892 (50B): DECOMPILED (uses shared pool literals 0x060B1B94 and
 *                         0x060B1BA8)
 */
#include "sh2.h"

extern void FUN_060b1b94(void);
extern void FUN_060b1ba8(void);

#define G_06058160    ((const s8 *)0x06058160)
#define CALL_060B1B94 ((s32 (*)(s32, s32))(void *)FUN_060b1b94)
#define CALL_060B1BA8 ((void (*)(u32, u32))(void *)FUN_060b1ba8)

typedef struct {
    s32 f00;
    s32 f04;
    s32 x;
    s32 y;
    s32 f10;
    s32 vx;
    s32 vy;
    s32 f1c;
    s32 ax;
    s32 ay;
} Phys_0600f82e;

typedef struct {
    u8  pad0[0x1C];
    u32 f01c;
    u32 f020;
    u8  pad1[0x82];
    u16 f0a6;
    u8  pad2[0x4C];
    u32 f0f4;
    u32 f0f8;
    u32 f0fc;
    u32 f100;
    u32 f104;
    u32 f108;
    u16 f10c;
    u16 f10e;
    u16 f110;
} Obj_0600f84c;

/* ROM 0x0600F802 */
// @func 0x0600F802 DECOMPILED
s32 FUN_0600f802(u8 a0)
{
    const s8 *table = G_06058160;
    s32 i;

    a0 &= 7;
    for (i = 0; table[i] != (s32)a0; i++) {
    }
    return i;
}

/* ROM 0x0600F81C */
// @func 0x0600F81C MATCHING
void mkr_phys_apply_vel(u8 *p)
{
    *(u32 *)(p + 8) += *(u32 *)(p + 20);
    *(u32 *)(p + 12) += *(u32 *)(p + 24);
}

/* ROM 0x0600F82E */
// @func 0x0600F82E MATCHING
void mkr_phys_euler_step(Phys_0600f82e *p)
{
    s32 vx = p->vx + p->ax;
    s32 vy;

    p->vx = vx;
    vy = p->vy + p->ay;
    p->vy = vy;
    p->x += vx;
    p->y += vy;
}

/* ROM 0x0600F84C */
// @func 0x0600F84C DECOMPILED
void FUN_0600f84c(Obj_0600f84c *o)
{
    o->f104 = o->f0fc;
    o->f108 = o->f100;
    o->f110 = o->f10e;
    o->f0fc = o->f0f4;
    o->f100 = o->f0f8;
    o->f10e = o->f10c;
    o->f0f4 = o->f01c;
    o->f0f8 = o->f020;
    o->f10c = o->f0a6;
}

/* ROM 0x0600F892 */
// @func 0x0600F892 DECOMPILED
void FUN_0600f892(s32 a, s32 b, s32 c)
{
    u32 t1 = (u32)CALL_060B1B94(c, c);
    u32 t0 = (u32)(a - CALL_060B1B94(b, c)) << 1;

    CALL_060B1BA8(t0, t1);
}

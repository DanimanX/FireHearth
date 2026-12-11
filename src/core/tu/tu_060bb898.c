/* Translation unit tu_060bb898 (0x060BB898..0x060BBA78, 480 bytes) */
#include "sh2.h"

extern u16 FUN_060bc840(void *p);
extern s32 FUN_060bcc2a(void);

/* @func 0x060BB898 DECOMPILED */
/* The two calls in the listing are the SH-2 millicode division routines,
 * not ordinary functions: both take the dividend in r1 and the divisor in r0
 * and leave the quotient in r0.
 *   0x06055958: `tst r0,r0` guard, then the plain div0s/div1 loop, ending
 *               `addc r2,r1; mov r1,r0` -- unsigned division.
 *   0x06055AB4: the same loop wrapped in sign handling (`div0s r2,r1`,
 *               `movt r4`, `subc`), ending `mov r3,r0` -- signed division.
 * They are therefore written here as `/` on unsigned and on signed operands,
 * which is what the compiler expands them from. */

/* Divides by the record's byte at +12 and mixes the result with the byte at
 * +13.
 *
 *   n = *(u8 *)(p + 12);                    (`mov.b @(12,r4),r0`, extu.b
 *                                            into r6)
 *   if (n == 0) return v;                   (`tst r3,r3; bf` before the
 *                                            divisor is set up; the return
 *                                            is `mov r5,r0`)
 *   q1 = (u32)v / (u32)n;                   (divisor r0 = extu.b(n) is
 *                                            placed in the jsr delay slot)
 *   m  = *(u8 *)(p + 13);                   (`mov #13,r2; add r4,r2;
 *                                            mov.b @r2,r2`, extu.b)
 *   prod = q1 * (n + m);                    (`add r2,r3` then
 *                                            `mul.l r3,r0`, `sts macl,r0`
 *                                            -- the low 32 bits of the
 *                                            signed product, same value)
 *   q2 = v / (s32)n;                        (dividend r1 = r5 restored just
 *                                            before the second call)
 *   return q2 + prod;                       (`add r3,r0`)
 *
 * The first two arguments are the record pointer (r4) and the value to scale
 * (r5); only r5 is used as data. */
s32 FUN_060bb898(u8 *p, s32 v)
{
    u32 n;

    if (p[12] == 0)
        return v;

    n = p[12];
    return ((u32)v / n) * (n + p[13]) + (v / (s32)n);
}

/* @func 0x060BB8E2 DECOMPILED */
/* Processes a 16-bit value through a helper, optionally stores it,
   then dispatches on a 4-bit index to return a result code. */
typedef struct {
    u8 b0;
    u8 pad[7];
    u32 val8;
} Local060bb8e2;

u32 FUN_060bb8e2(u32 *param_a, u16 *param_b)
{
    u16 helper_result;
    Local060bb8e2 local;

    helper_result = FUN_060bc840(&local);

    if (param_b != 0) {
        *param_b = helper_result;
    }

    if (param_a != 0) {
        *param_a = local.val8;
    }

    if ((helper_result & 0x20) != 0) {
        return 3;
    }

    switch (local.b0 & 0xF) {
    case 0:
        return 2;
    case 1:
    case 2:
        return 0;
    case 3:
    case 8:
        return 1;
    case 4:
        return 2;
    case 5:
        return 1;
    case 6:
        return 3;
    case 7:
        return 4;
    case 9:
        return 5;
    case 10:
        return 6;
    default:
        return 5;
    }
}

/* @func 0x060BB9B4 DECOMPILED */
/* Picks one of three stored values according to the bits set in the flag word:
   bit 64 selects the first entry, otherwise bit 16 selects between a cleared
   value (when bit 8 is also set) and the second entry, otherwise the third
   entry is used. */
u32 FUN_060bb9b4(s32 flags)
{
    u32 selected;

    if (flags & 64) {
        selected = 0x0930;
    } else if (flags & 16) {
        if (flags & 8)
            selected = 0;
        else
            selected = 0x0914;
    } else if (flags & 8) {
        selected = 0x0800;
    } else {
        selected = 0x0800;
    }

    return selected;
}

/* @func 0x060BB9F2 DECOMPILED */
/* Dispatches on a command type and stores a result code into the output pointer. */
s32 FUN_060bb9f2(u32 unused, u32 command_type, u32 *result_ptr)
{
    switch (command_type)
    {
        case 0:
            if (FUN_060bcc2a() != 0)
            {
                *result_ptr = 1;
                return 1;
            }
            *result_ptr = 3;
            return 0;
        case 1:
        case 2:
            *result_ptr = 1;
            return 1;
        case 3:
            *result_ptr = 5;
            return 0;
        case 4:
            *result_ptr = 6;
            return 0;
        case 6:
            *result_ptr = 9;
            return 0;
        default:
            *result_ptr = 8;
            return 0;
    }
}

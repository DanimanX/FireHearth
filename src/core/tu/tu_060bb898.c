/* Translation unit tu_060bb898 (0x060BB898..0x060BBA78, 480 bytes) */
#include "sh2.h"

#define G_060BBA00 (*(u16 *)0x060BBA00)
#define G_060BBA02 (*(u16 *)0x060BBA02)
#define G_060BBA04 (*(u16 *)0x060BBA04)

extern u32 FUN_060bc840(u32 *p);
extern void FUN_060bcc2a(void);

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
    s32 n;
    u32 q1;
    s32 prod;
    s32 q2;

    n = (s32)*(volatile u8 *)(p + 12);
    if (n == 0)
        return v;

    q1 = (u32)v / (u32)n;
    prod = (s32)(q1 * (u32)(n + (s32)*(volatile u8 *)(p + 13)));
    q2 = v / n;

    return q2 + prod;
}

/* @func 0x060BB8E2 DECOMPILED */
/* Processes a 16-bit value through a helper, optionally stores it,
   then dispatches on a 4-bit index to return a result code. */
u32 FUN_060bb8e2(u32 *param_a, u32 *param_b, u32 *table_base)
{
    u32 helper_result;
    u32 stored_value;
    u32 index;

    helper_result = FUN_060bc840(param_a);

    if (param_b != 0) {
        *(u16 *)param_b = (u16)helper_result;
    }

    if (param_a != 0) {
        stored_value = *(u32 *)(param_a + 2);
        *(u32 *)param_a = stored_value;
    }

    if ((helper_result & 0x20) != 0) {
        return 3;
    }

    index = ((u8)table_base[2]) & 0xF;

    switch (index) {
    case 0:
        return 2;
    case 1:
        return 0;
    case 2:
        return 0;
    case 3:
        return 1;
    case 4:
        return 1;
    case 5:
        return 2;
    case 6:
        return 1;
    case 7:
        return 3;
    case 8:
        return 1;
    default:
        return 3;
    }
}

/* @func 0x060BB9B4 DECOMPILED */
/* Picks one of three stored values according to the bits set in the flag word:
   bit 64 selects the first entry, otherwise bit 16 selects between a cleared
   value (when bit 8 is also set) and the second entry, otherwise the third
   entry is used. */
u32 FUN_060bb9b4(u32 flags)
{
    u32 selected;

    if (flags & 64) {
        selected = G_060BBA00;
    } else if (flags & 16) {
        if (flags & 8)
            selected = 0;
        else
            selected = G_060BBA02;
    } else {
        selected = G_060BBA04;
    }

    return selected;
}

/* @func 0x060BB9F2 DECOMPILED */
/* Dispatches on a command type and stores a result code into the output pointer. */
void FUN_060bb9f2(u32 command_type, u32 *result_ptr)
{
    switch (command_type)
    {
        case 0:
            FUN_060bcc2a();
            if (0)
            {
                *result_ptr = 3;
            }
            else
            {
                *result_ptr = 1;
            }
            break;
        case 1:
            *result_ptr = 1;
            break;
        case 2:
            *result_ptr = 0;
            break;
        case 3:
            *result_ptr = 5;
            break;
        case 4:
            *result_ptr = 6;
            break;
        case 6:
            *result_ptr = 9;
            break;
        default:
            *result_ptr = 8;
            break;
    }
}

/* ROM 0x0603C3CC */
// @func 0x0603C3CC DECOMPILED
#include "sh2.h"

extern void FUN_06041938(u32, u32);

/* Twelve-way selector on the halfword at 0x060A4CFA.
 *   pool[0x0603C3F0] = 0x060A4CF8  byte cell; its second byte (+1) is the
 *                                  value `b` used by two cases
 *   pool[0x0603C3F4] = 0x060A4CFA  the switch halfword
 *   `mov #12,r1; cmp/hs r1,r0; bt 0x0603C446` skips the table when the index
 *   is >= 12.
 *   `mova 0x603C3F8,r0` + `mov.w @(r0,r1),r0` + `braf r0`: the 12 halfwords at
 *   0x0603C3F8 are byte offsets from 0x0603C3F0 (verified against the raw
 *   bytes: 0x0020, 0x0028, 0x002C, 0x0032, 0x0038, 0x003C, 0x0040, 0x0044,
 *   0x0048, 0x004C, 0x0050, 0x0054).  Adding them to 0x0603C3F0 gives the
 *   case bodies at 0x0603C410 ... 0x0603C444, each of which loads r14 and
 *   jumps to the join at 0x0603C446:
 *     case 0  0x0603C410  r14 = *(u8 *)(0x060A4CF8 + 1) + 9
 *     case 1  0x0603C418  r14 = r4            (r4 = 3 * b)
 *     case 2  0x0603C41C  r14 = r4 + 1
 *     case 3  0x0603C422  r14 = r4 + 2
 *     case 4  0x0603C428  r14 = 15
 *     case 5  0x0603C42C  r14 = 16
 *     case 6  0x0603C430  r14 = 18
 *     case 7  0x0603C434  r14 = 17
 *     case 8  0x0603C438  r14 = 19
 *     case 9  0x0603C43C  r14 = 12
 *     case 10 0x0603C440  r14 = 13
 *     case 11 0x0603C444  r14 = 14
 *   Join: `extu.b r14,r5`, `mov #6,r4`, `jmp @r3` with r3 =
 *   pool[0x0603C520] = 0x06041938 (delay slot `mov.l @r15+,r14`), so
 *   FUN_06041938(6, (u8)r14).
 * Symbol size note: the declared 0x64 bytes stop at 0x0603C430, in the middle
 * of the case bodies and before the join; the whole block through 0x0603C44F
 * is transcribed.  The `bt` for indices >= 12 enters the join with r14
 * untouched, which cannot happen while 0x060A4CFA is a 12-state counter; the
 * `default` arm below keeps the C defined and is reported as unreachable. */
void FUN_0603c3cc(void)
{
    u32 b;
    u32 r4;
    u32 r;

    b = sh2_rd8(0x060A4CF8 + 1);
    r4 = b * 3;

    switch (sh2_rd16(0x060A4CFA)) {
    case 0:  r = b + 9;   break;
    case 1:  r = r4;      break;
    case 2:  r = r4 + 1;  break;
    case 3:  r = r4 + 2;  break;
    case 4:  r = 15;      break;
    case 5:  r = 16;      break;
    case 6:  r = 18;      break;
    case 7:  r = 17;      break;
    case 8:  r = 19;      break;
    case 9:  r = 12;      break;
    case 10: r = 13;      break;
    case 11: r = 14;      break;
    default: r = 0;       break;   /* unreachable: index checked against 12 */
    }

    FUN_06041938(6, (u32)(u8)r);
}

/* Translation unit tu_0602a024 (0x0602A024..0x0602A14C, 296 bytes)
 *
 * Scroll/layer visibility and priority control helpers sharing the literal
 * pool at 0x0602A112..0x0602A14C.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_0602a024 (74B): DECOMPILED (92%, exact size; SHC 5.0 fills bt.s
 *     delay slot with `mov.b r5,@r15` and reorders 3 tail instructions).
 *   - FUN_0602a06e (164B): DECOMPILED (84%; first 27 instructions byte-identical,
 *     SHC 5.0 derives 0x060C3528 as `r7 - 64` from constant 0x060C3568 instead
 *     of loading a separate pool literal).
 */
#include "sh2.h"

extern void FUN_060acce8(void);
extern void FUN_060ad1c8(void);

typedef struct {
    u16 pad[6];
    u16 dispenbl;
} SclSysreg;

#define CALL_060ACCE8 ((void (*)(u32, s8))(void *)FUN_060acce8)
#define CALL_060AD1C8 ((void (*)(u32))(void *)FUN_060ad1c8)

#define G_060A16E0   (*(u8 *)0x060A16E0)
#define G_0609CCD0   (*(s16 *)0x0609CCD0)
#define TAB_0606865E ((u16 *)0x0606865E)
#define TAB_060A16D8 ((s8 *)0x060A16D8)
#define TAB_060A16D4 ((u8 *)0x060A16D4)
#define G_060C3568   (*(u8 *)0x060C3568)
#define G_060C3528   ((SclSysreg *)0x060C3528)
#define G_060C54D8   (*(s16 *)0x060C54D8)

/* ROM 0x0602A024 */
// @func 0x0602A024 DECOMPILED
void FUN_0602a024(s16 a, s8 b)
{
    if (a & 0x80)
        G_060A16E0 = a & 15;
    if (!(a & 0x40) && G_0609CCD0 == 1)
        return;
    CALL_060ACCE8(TAB_0606865E[a & 15], b);
    TAB_060A16D8[a & 15] = b;
}

/* ROM 0x0602A06E */
// @func 0x0602A06E DECOMPILED
void FUN_0602a06e(s16 idx, u8 val)
{
    s16 bit;

    TAB_060A16D4[idx] = val;

    if (val < 32) {
        CALL_060AD1C8(TAB_0606865E[idx & 15]);
        return;
    }

    if (val == 32)
        bit = 0;
    else
        bit = 1;

    switch (idx) {
    case 0:
        G_060C3568 |= 0x80;
        G_060C3528->dispenbl = (G_060C3528->dispenbl & 0xFFFE) | bit;
        break;
    case 1:
        G_060C3568 |= 0x80;
        G_060C3528->dispenbl = (bit << 1) | (G_060C3528->dispenbl & 0xFFFD);
        break;
    case 2:
        G_060C3568 |= 0x80;
        G_060C3528->dispenbl = (bit << 2) | (G_060C3528->dispenbl & 0xFFFB);
        break;
    case 3:
        G_060C3568 |= 0x80;
        G_060C3528->dispenbl = (bit << 3) | (G_060C3528->dispenbl & 0xFFF7);
        break;
    }

    if (G_060C54D8 == 0)
        G_060C54D8 = 1;
}

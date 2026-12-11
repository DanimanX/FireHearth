/* ROM 0x060AEEB0 */
// @func 0x060AEEB0 DECOMPILED
#include "sh2.h"

typedef struct {
    u32 pad0  : 5;
    u32 bit26 : 1;
    u32 pad1  : 26;
} Reg060C3568;

#define G_060C3568 ((volatile Reg060C3568 *)0x060C3568)
#define G_060C3556 ((volatile u16 *)0x060C3556)

void FUN_060aeeb0(s32 channel, u32 flags, s16 r, s16 g, s16 b)
{
    volatile Reg060C3568 *reg = G_060C3568;
    volatile u16 *work = G_060C3556;

    if (channel == 0) {
        reg->bit26 = 1;
        work[2] = (u16)r;

        reg->bit26 = 1;
        work[3] = (u16)g;

        reg->bit26 = 1;
        work[4] = (u16)b;
    } else {
        reg->bit26 = 1;
        work[5] = (u16)r;

        reg->bit26 = 1;
        work[6] = (u16)g;

        reg->bit26 = 1;
        work[7] = (u16)b;
    }

    if (flags & 0x0100) {
        reg->bit26 = 1;
        work[0] = (u16)((work[0] & 0xFFBF) | 0x0040);

        reg->bit26 = 1;
        work[1] = (u16)((work[1] & 0xFFBF) | (channel << 6));
    }

    if (flags & 4) {
        reg->bit26 = 1;
        work[0] = (u16)((work[0] & 0xFFFE) | 0x0001);

        reg->bit26 = 1;
        work[1] = (u16)((work[1] & 0xFFFE) | channel);
    }

    if (flags & 8) {
        reg->bit26 = 1;
        work[0] = (u16)((work[0] & 0xFFFD) | 0x0002);

        reg->bit26 = 1;
        work[1] = (u16)((work[1] & 0xFFFD) | (channel << 1));
    }

    if (flags & 16) {
        reg->bit26 = 1;
        work[0] = (u16)((work[0] & 0xFFFB) | 0x0004);

        reg->bit26 = 1;
        work[1] = (u16)((work[1] & 0xFFFB) | (channel << 2));
    }

    if (flags & 32) {
        reg->bit26 = 1;
        work[0] = (u16)((work[0] & 0xFFF7) | 0x0008);

        reg->bit26 = 1;
        work[1] = (u16)((work[1] & 0xFFF7) | (channel << 3));
    }

    if (flags & 1) {
        reg->bit26 = 1;
        work[0] = (u16)((work[0] & 0xFFEF) | 0x0010);

        reg->bit26 = 1;
        work[1] = (u16)((work[1] & 0xFFEF) | (channel << 4));
    }
}

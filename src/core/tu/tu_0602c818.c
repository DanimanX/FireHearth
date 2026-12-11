/* Translation unit tu_0602c818 (0x0602C818..0x0602C920, 264 bytes)
 *
 * Sound sequence stop/start/slot-release helpers sharing the literal pool
 * at 0x0602C904..0x0602C920.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - Exact 264-byte layout (52B + 126B + 58B + 28B pool).
 *   - All 6 32-bit pool literals and the 0x0100 16-bit literal match retail.
 *   - FUN_0602c818 (52B): DECOMPILED (96%, 100% mnemonics; SHC 5.0 schedules
 *     r5/r4 arg setup and r12/r13 pool loads in opposite order vs retail).
 *   - FUN_0602c84c (126B): DECOMPILED (83%, exact size; stack slot ordering
 *     and r4/r5 call arg scheduling differ slightly vs retail).
 *   - FUN_0602c8ca (58B): DECOMPILED (86%, exact size; loop latch placement
 *     differs slightly vs retail).
 */
#include "sh2.h"

extern void FUN_060b37a8(void);
extern void FUN_060b2f44(void);
extern void FUN_060b2ea2(void);

#define CALL_060B37A8 ((void (*)(u16 *, u16))(void *)FUN_060b37a8)
#define CALL_060B2F44 ((void (*)(s32))(void *)FUN_060b2f44)
#define CALL_060B2EA2 ((u8 (*)(u16, s8, s8, s8))(void *)FUN_060b2ea2)

#define G_0606B8C8 (*(u32 *)0x0606B8C8)
#define G_0606B8A8 ((u32 *)0x0606B8A8)

/* ROM 0x0602C818 */
// @func 0x0602C818 DECOMPILED
void FUN_0602c818(void)
{
    s32 i;
    u16 status[2];

    i = 0;
    do {
        CALL_060B2F44(0);
        CALL_060B37A8(status, 0);
        i++;
    } while (status[0] != 0 && i != 256);
}

/* ROM 0x0602C84C */
// @func 0x0602C84C DECOMPILED
s32 FUN_0602c84c(s8 a, s8 b, s8 c)
{
    u16 status[2];
    u16 i;
    u16 *reg = (u16 *)0x25A00780;

    G_0606B8C8++;

    for (i = 1; i < 7; i++) {
        CALL_060B37A8(status, i);
        if (status[0] == 0)
            break;
    }

    reg[i] = 0x0100;

    if (CALL_060B2EA2(i, a, b, c) != 0)
        return -1;

    G_0606B8A8[i] = G_0606B8C8;
    return G_0606B8C8;
}

/* ROM 0x0602C8CA */
// @func 0x0602C8CA DECOMPILED
void FUN_0602c8ca(u32 handle)
{
    s32 i;

    for (i = 1; ; i++) {
        if (G_0606B8A8[i] == handle)
            break;
        if (i == 8)
            break;
    }

    if (i != 8) {
        CALL_060B2F44(i);
        G_0606B8A8[i] = 0;
    }
}

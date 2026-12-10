/* Translation unit tu_060b7808 (0x060B7808..0x060B783C, 52 bytes)
 *
 * Sega CD Block register accessors (CDC_GetDataPtr / CDC_GetHirqReq /
 * CDC_ClrHirqReq / CDC_SetHirqReq) sharing a 3-word literal pool at
 * 0x060B7830..0x060B783C.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060b7808: MATCHING (byte-identical + identical pool word)
 *   - FUN_060b780e: CLOSE (SHC 5.0 uses r3 instead of r0 for @rN load)
 *   - FUN_060b7814: DECOMPILED (SHC 5.0 inlines FUN_060b7828 instead of bra)
 *   - FUN_060b7828: MATCHING (byte-identical + identical pool word; retail
 *     pads the 2-byte pre-pool alignment gap with 0xFFFF vs gas 0x0000)
 */
#include "sh2.h"

#define CDB_DTR    ((void *)0x25818000)
#define CDB_HIRQ   (*(volatile u16 *)0x25890008)
#define G_HIRQ_ACC (*(volatile u16 *)0x060C4744)

void FUN_060b7828(u16 val);

/* ROM 0x060B7808 */
// @func 0x060B7808 MATCHING
void *FUN_060b7808(void)
{
    return CDB_DTR;
}

/* ROM 0x060B780E */
// @func 0x060B780E DECOMPILED
s16 FUN_060b780e(void)
{
    return *(volatile s16 *)0x25890008;
}

/* ROM 0x060B7814 */
// @func 0x060B7814 DECOMPILED
void FUN_060b7814(u16 mask)
{
    G_HIRQ_ACC |= CDB_HIRQ;
    FUN_060b7828(mask | 1);
}

/* ROM 0x060B7828 */
// @func 0x060B7828 MATCHING
void FUN_060b7828(u16 val)
{
    CDB_HIRQ = val;
}

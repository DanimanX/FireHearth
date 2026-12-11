/* Translation unit tu_060b783c (0x060B783C..0x060B7878, 60 bytes)
 *
 * Sega CD Block HIRQ helpers (CDC_InitHirq / CDC_SetHirqAcc / unlisted
 * CDC_GetHirqMsk at 0x060B785A) sharing a literal pool at
 * 0x060B7860..0x060B786C.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - cdc_wait_hirq (18B): PARTIAL 78% (identical logic and registers;
 *     external call to 0x060B7828 uses mov.l+jsr instead of same-library bsr)
 *   - cdc_clr_hirq (12B): PARTIAL 83% (SHC 5.0 omits redundant extu.w r4,r4)
 */
#include "sh2.h"

extern void FUN_060b7828(void);

#define CALL_060B7828 ((void (*)(u16))(void *)FUN_060b7828)
#define G_HIRQ_ACC    (*(volatile u16 *)0x060C4744)
#define CDB_HIRQ_MSK  (*(volatile s16 *)0x2589000C)

/* ROM 0x060B783C */
// @func 0x060B783C DECOMPILED
void cdc_wait_hirq(void)
{
    CALL_060B7828(0x0BE1);
    G_HIRQ_ACC = 0;
}

/* ROM 0x060B784E */
// @func 0x060B784E DECOMPILED
void cdc_clr_hirq(u16 bits)
{
    G_HIRQ_ACC |= bits;
}

/* ROM 0x060B785A (unlisted in symbols.txt; CDC_GetHirqMsk) */
s16 FUN_060b785a(void)
{
    return CDB_HIRQ_MSK;
}

/* ROM 0x0601678C */
// @func 0x0601678c DECOMPILED
#include "sh2.h"

/* Byte flag in work RAM; meaning unknown. */
#define G_0609AB04 (*(volatile u8 *)0x0609AB04)

/* 0x0605A5E4 is passed as a literal pointer argument (HIGH_WORK_RAM). */
#define P_0605A5E4 0x0605A5E4

extern void FUN_0600b006(u32, u32);

/* Calls FUN_0600b006(obj + 0x14, 0x0605A5E4), clears the global flag and
 * initialises two bytes of obj. r0 ends as 0 but only as the stored value,
 * so the routine is treated as returning void. */
void FUN_0601678c(u8 *obj)
{
    FUN_0600b006((u32)(obj + 0x14), P_0605A5E4);
    G_0609AB04 = 0;
    obj[12] = 14;
    obj[14] = 0;
}

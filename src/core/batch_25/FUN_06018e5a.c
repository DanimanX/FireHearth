/* ROM 0x06018E5A */
// @func 0x06018E5A DECOMPILED
#include "sh2.h"

extern void FUN_0601dbae(void);

#define CALL_0601DBAE ((s32 (*)(u32))(void *)FUN_0601dbae)

/* One-byte flags in High Work RAM; any non-zero flag means "busy". */
#define B_060A4857 (*(u8 *)0x060A4857)
#define B_0609AB09 (*(u8 *)0x0609AB09)
#define B_0609AB06 (*(u8 *)0x0609AB06)
#define B_0609AB08 (*(u8 *)0x0609AB08)
#define B_0609AD69 (*(u8 *)0x0609AD69)

/* "Idle" predicate: 1 only when none of the five flags is set and the
 * command issued through FUN_0601dbae(0x17B) reports success (r0 == 0).
 * Each `tst r0,r0; bf` jumps to the shared `mov #0,r0` return path; the last
 * test is `tst r0,r0; bt` into `mov #1,r0`. */
s32 FUN_06018e5a(void)
{
    if (B_060A4857)
        return 0;
    if (B_0609AB09)
        return 0;
    if (B_0609AB06)
        return 0;
    if (B_0609AB08)
        return 0;
    if (B_0609AD69)
        return 0;
    if (CALL_0601DBAE(0x017B) != 0)
        return 0;
    return 1;
}

/* ROM 0x06024E3E */
// @func 0x06024E3E DECOMPILED
#include "sh2.h"

/* Publishes an object as the current one, resets its two sub-records and
 * hands the 20-byte sub-object to the node loader.
 *
 * Evidence:
 *   pool 0x06024EE8 = 0x0609AC44 (HIGH_WORK_RAM) receives r4.
 *   pool 0x06024EEC = 0x0601DC50 -> FUN_0601dc50(obj, 0) (`mov #0,r5` in the
 *   jsr delay slot).
 *   pool 0x06024EF0 = 0x0602345A -> FUN_0602345a(obj+20): r4 = r14 with
 *   `add #20,r4` in the jsr delay slot.
 *   The next two read-modify-writes are on obj+20+108: `mov #108,r0` with
 *   `mov.w @(r0,r4)` / `or #1` / `mov.w r2,@(r0,r4)` and then the same with
 *   `or #4` - two separate halfword updates (kept as two volatile updates).
 *   pool 0x06024EF4 = 0x0605EC44 is r5 for the pool 0x06024EF8 = 0x0600AFFC
 *   -> FUN_0600affc(obj+20, 0x0605EC44) call (`add #20,r4` in the delay slot).
 *   pool 0x06024EFC = 0x060A78E0 is r5 and pool 0x06024F00 = 0x0600B006 ->
 *   FUN_0600b006(obj+20, 0x060A78E0) is a tail call (`jmp @r3`, r14 restored
 *   in the delay slot). */
extern void FUN_0601dc50(u8 *obj, u32 value);
extern void FUN_0602345a(u8 *obj);
extern void FUN_0600affc(u8 *obj, u32 value);
extern void FUN_0600b006(u8 *obj, u32 value);

#define G_0609AC44 (*(u32 *)0x0609AC44)

void FUN_06024e3e(u8 *obj)
{
    G_0609AC44 = (u32)obj;

    FUN_0601dc50(obj, 0);
    FUN_0602345a(obj + 20);

    *(vu16 *)(obj + 20 + 108) |= 1;
    *(vu16 *)(obj + 20 + 108) |= 4;

    FUN_0600affc(obj + 20, 0x0605EC44u);
    FUN_0600b006(obj + 20, 0x060A78E0u);
}

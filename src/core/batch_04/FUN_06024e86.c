/* ROM 0x06024E86 */
// @func 0x06024E86 DECOMPILED
#include "sh2.h"

extern void FUN_0600b006(u32 obj, u32 table);

/* Tail call: r4 becomes the caller's pointer + 0x14, r5 is the fixed address
 * 0x060A78F0 (a word table in High Work RAM -- FUN_0600b006 stores it at
 * obj+52 and indexes it with `mov.w @(r0,r6)`). `jmp @r3` is the return path,
 * the `add #4,r15` in its delay slot only drops the saved r4. */
void FUN_06024e86(u32 obj)
{
    FUN_0600b006(obj + 0x14, 0x060A78F0u);
}

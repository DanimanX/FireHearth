/* ROM 0x060B5AA8 */
// @func 0x060b5aa8 DECOMPILED
#include "sh2.h"

/* Destructor for one object: returns immediately for NULL, otherwise calls
 * FUN_060b55e4(obj) and FUN_060b54b6(obj) (r4 = obj in both `bsr` delay
 * slots) and finally tail-jumps (`jmp @r3`) to FUN_060bbcac(obj + 40).
 * The pointer handed to the last call is staged in the 4-byte frame by
 * `mov r14,r4` / `add #12,r4` / `mov r4,r3` / `add #28,r3`. */
extern void FUN_060b55e4(u32 *obj);
extern void FUN_060b54b6(u32 *p);
extern void FUN_060bbcac(u32 *o);

void FUN_060b5aa8(u32 *obj)
{
    if (obj == 0)
        return;

    FUN_060b55e4(obj);
    FUN_060b54b6(obj);
    FUN_060bbcac((u32 *)((u8 *)obj + 40));
}

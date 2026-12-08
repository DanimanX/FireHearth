/* ROM 0x0603D7FC */
// @func 0x0603D7FC DECOMPILED
#include "sh2.h"

/* Fills three sub-structures of one record through FUN_0603bdbc:
 *
 *   FUN_0603bdbc(p,      flags, n + 52);   (r6 = (n + 14) + 38; the word
 *                                           argument is spilled to the frame
 *                                           and reloaded, so it is zero-
 *                                           extended before the add)
 *   FUN_0603bdbc(p + 16, flags, 14 + 41);  (`add #16,r4` in the jsr delay
 *                                           slot, r6 = 55)
 *   FUN_0603bdbc(p + 64, flags, 14 + 42);  (`add #64,r4`, r6 = 56, `jmp`
 *                                           tail call so its result is
 *                                           returned)
 * r14 holds the shared 14, r13 the flags argument, r12 the record pointer.
 * The three offsets 52/55/56 differ by exactly the 16-byte and 48-byte
 * strides of the sub-objects. */
extern void FUN_0603bdbc(u32 a, u32 b, u32 c);

void FUN_0603d7fc(u8 *p, u32 flags, u16 n)
{
    FUN_0603bdbc((u32)p, flags, (u32)n + 52);
    FUN_0603bdbc((u32)(p + 16), flags, 14 + 41);
    FUN_0603bdbc((u32)(p + 64), flags, 14 + 42);
}

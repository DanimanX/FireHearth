/* ROM 0x06006654 */
// @func 0x06006654 DECOMPILED
#include "sh2.h"

/* Three stores around an intrusive list:
 *   mov.l r4,@r4            ; obj->link = obj (self-referential head)
 *   shll2 r6                ; r6 = index * 4
 *   mov.l r4,@(r0,r6)       ; ((u32 *)0x06083F7C)[index] = obj
 *   shlr2 r5 / shlr r5      ; r5 = value >> 3
 *   mov.l r5,@(4,r4)        ; obj->value = value >> 3   (rts delay slot)
 * 0x06083F7C is a word array in High Work RAM; its meaning is unknown. The
 * >>3 is exact: two shifts by 2 and one by 1. */
#define G_06083F7C ((volatile u32 *)0x06083F7C)

void FUN_06006654(u32 obj, u32 value, u32 index)
{
    *(volatile u32 *)obj = obj;
    G_06083F7C[index] = obj;
    *(volatile u32 *)(obj + 4) = value >> 3;
}

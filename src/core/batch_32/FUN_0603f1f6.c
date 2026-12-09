/* ROM 0x0603F1F6 */
// @func 0x0603F1F6 DECOMPILED
#include "sh2.h"

extern void FUN_060067f0(u32 *entry, u32 value);

#define G_060A95CC_BLOCK ((u32 *)0x060A95CC)
#define G_06074888_WORD  (*(u32 *)0x06074888)
#define G_060BFC38_INDEX (*(u8 *)0x060BFC38)

/* Copies the 16-byte block at 0x060A95CC onto the stack, then calls
   FUN_060067f0 with the block entry selected by the index byte at
   0x060BFC38 (index - 1) and the word stored at 0x06074888. */
void FUN_0603f1f6(void)
{
    u32 local_block[4];
    u32 *block_src;
    u32 value;
    u32 entry_index;
    u32 *entry;

    block_src = G_060A95CC_BLOCK;
    local_block[0] = block_src[0];
    local_block[1] = block_src[1];
    local_block[2] = block_src[2];
    local_block[3] = block_src[3];

    value = G_06074888_WORD;

    entry_index = (u32)G_060BFC38_INDEX - 1u;
    entry = &local_block[entry_index];

    FUN_060067f0(entry, value);
}

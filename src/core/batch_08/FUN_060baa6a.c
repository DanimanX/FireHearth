/* ROM 0x060BAA6A */
// @func 0x060BAA6A DECOMPILED
#include "sh2.h"

/* Dispatch through the handler table at 0x060C5930 (High Work RAM): entry
 * index is the word at p+0x28 (loaded as *(p+0xC+0x1C)), stride 16 bytes.
 * The selected entry is called with (p+0xC, 0xFFFF, 0) and the jump is a tail
 * call - sp is restored in the `jmp @r0` delay slot. */
void FUN_060baa6a(u32 p)
{
    void (*handler)(u32, u32, u32);

    handler = (void (*)(u32, u32, u32))
        *(volatile u32 *)(0x060C5930 + (*(volatile u32 *)(p + 0x28) << 4));
    handler(p + 0xC, 0x0000FFFF, 0);
}

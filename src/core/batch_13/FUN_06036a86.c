/* ROM 0x06036A86 */
// @func 0x06036A86 DECOMPILED
#include "sh2.h"

extern void FUN_06055f78(u32 vram, void *src, u32 len);

/* Uploads a block to VDP1 VRAM (0x25E00000 + argument 2). The block starts
 * at object+0x30+0x10 and is (u32 at object+0x34)-0x10 bytes long; the same
 * length is returned. */
u32 FUN_06036a86(u32 obj, u32 vram_off)
{
    u32 len = *(volatile u32 *)(obj + 0x34) - 16;

    FUN_06055f78(vram_off + 0x25E00000,
                 (void *)(obj + *(volatile u32 *)(obj + 0x30) + 16),
                 len);
    return len;
}

/* ROM 0x060AA76C */
// @func 0x060AA76C DECOMPILED
#include "sh2.h"

/* Pointers loaded from the literal pool at 0x060AA7CC..0x060AA7E0
   (all live in HIGH_WORK_RAM). */
#define G_060C0D08 (*(u8  *)0x060C0D08)  /* element count for the loop */
#define G_060C0CBC (*(u8  *)0x060C0CBC)  /* per-element source stride */
#define G_060C0CC0 (*(u32 *)0x060C0CC0)  /* source base address */
#define G_060C0C9C (*(u8  *)0x060C0C9C)  /* small header byte, +2 before scaling */
#define G_060C0CA4 (*(u32 *)0x060C0CA4)  /* scale factor for the header byte */
#define G_060C0CB0 (*(u32 *)0x060C0CB0)  /* destination base address */

/* Copies G_060C0D08 bytes from a strided source table into a
   destination buffer, skipping the first two bytes of that buffer. */
void FUN_060aa76c(void)
{
    u32 index;
    u32 dst_offset;
    u32 src_addr;

    for (index = 0; index < (u32)G_060C0D08; index++) {
        /* dst = dest_base + (header_byte + 2) * scale + index */
        dst_offset = ((u32)G_060C0C9C + 2) * G_060C0CA4;
        dst_offset += G_060C0CB0;
        dst_offset += index;

        /* src = src_base + stride * index */
        src_addr = G_060C0CC0 + ((u32)G_060C0CBC * index);

        *(u8 *)(dst_offset + 2) = *(u8 *)src_addr;
    }
}

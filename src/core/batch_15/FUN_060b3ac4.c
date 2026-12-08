/* ROM 0x060B3AC4 */
// @func 0x060B3AC4 DECOMPILED
#include "sh2.h"

/* Validates an object before handing it to FUN_060b7f8e:
 *   if (p == NULL) { FUN_060b7c68(0x0504); return; }   (tail call: `jmp @r3`
 *                                                       with the pop in the
 *                                                       delay slot; r4 = the
 *                                                       pool word 0x060B3AF0)
 *   if (*(u32 *)(p[0] + 0x0144) != 1)                  (`mov.l @(r0,r1)` with
 *       FUN_060b7c68(0x0202);                           r1 = pool word
 *                                                       0x060B3BA8)
 *   FUN_060b7f8e(p);                                   (tail call)
 * 0x0504 / 0x0202 are message or error codes passed to FUN_060b7c68, which
 * stores them in High Work RAM and forwards them to a handler.
 *
 * NOTE ON THE TABLE SIZE: the `bf 0x060B3B18` at 0x060B3ACC jumps over the
 * inline literal pool (0x060B3AD8..0x060B3AF2 is a 16-bit table of 0x01xx
 * words plus 0x0504/0xFFFF; 0x060B3AF4..0x060B3B16 then holds 0x060B3BC0,
 * 0x060B3BFA, 0x060B3D6A, 0x060B3B86, 0x060B3E0C, 0x060B4AE8, 0x060B51FA,
 * 0x060B5140, 0x060B7C68) to the continuation at 0x060B3B18, which runs to
 * the `jmp`/delay at 0x060B3B30/0x060B3B32. symbols.txt ends this entry at
 * 0x060B3AF4 (size 0x30), inside the pool, 0x40 bytes short; the next symbol
 * (FUN_060b3b34) is where the routine really ends. The C below is the whole
 * routine. */
extern void FUN_060b7c68(u32 code);
extern void FUN_060b7f8e(u32 *p);

void FUN_060b3ac4(u32 *p)
{
    if (p == 0) {
        FUN_060b7c68(0x0504);
        return;
    }
    if (*(volatile u32 *)(p[0] + 0x0144) != 1)
        FUN_060b7c68(0x0202);
    FUN_060b7f8e(p);
}

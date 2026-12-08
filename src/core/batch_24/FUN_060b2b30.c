/* ROM 0x060B2B30 */
// @func 0x060B2B30 DECOMPILED
#include "sh2.h"

extern u8 FUN_060b391e(void);

#define G_060C46C0 (*(u32 *)0x060C46C0)

/* Queues one byte for the transfer engine with interrupts masked.
 *
 *   mask = (SR >> 4) & 15;               (saved IMASK nibble)
 *   SR = (SR & 0xFF0F) | 0xF0;           (pool word 0x060B2BE0 = 0xFF0F, then
 *                                         `or #240`)
 *   if (FUN_060b391e() != 0) {           (0x060B391E polls the queue)
 *       *((u8 *)G_060C46C0 + 2) = arg;   (0x060C46C0 holds the queue base)
 *       *(u16 *)G_060C46C0 = 0x8200;     (pool 0x060B2BE8 = 0x00008200)
 *       SR = (SR & 0xFF0F) | (mask << 4);
 *       return 0;
 *   }
 *   SR = (SR & 0xFF0F) | (mask << 4);
 *   return 1;
 *
 * Both SR accesses are inline asm, as in FUN_060a9b10: sh2.h carries no
 * control-register accessors.  The byte argument is spilled to the frame and
 * reloaded with `mov.b`, so only its low byte reaches the queue.  The two
 * return paths use `mov #1,r0` (queue idle) and `mov #0,r0` (byte queued). */
u32 FUN_060b2b30(u8 code)
{
    u32 mask;
    u32 sr;

    __asm__ ("stc sr,%0" : "=r"(sr));
    mask = (sr >> 4) & 15;

    sr = (sr & 0x0000FF0Fu) | 0xF0u;
    __asm__ ("ldc %0,sr" : : "r"(sr));

    if (FUN_060b391e() == 0) {
        __asm__ ("stc sr,%0" : "=r"(sr));
        sr = (sr & 0x0000FF0Fu) | (mask << 4);
        __asm__ ("ldc %0,sr" : : "r"(sr));
        return 1;
    }

    *((u8 *)G_060C46C0 + 2) = code;
    *(u16 *)G_060C46C0 = 0x8200;

    __asm__ ("stc sr,%0" : "=r"(sr));
    sr = (sr & 0x0000FF0Fu) | (mask << 4);
    __asm__ ("ldc %0,sr" : : "r"(sr));

    return 0;
}

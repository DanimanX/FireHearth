/* ROM 0x060B223C */
// @func 0x060B223C DECOMPILED
#include "sh2.h"

/* Builds a small command packet on the stack and hands it to FUN_060b7a5e.
 *
 * The 16-byte frame holds the first two arguments at +0 and +4 and the packet
 * at +8.  FUN_060b7a48(packet) initialises it, then +8 is set to 113 (0x71),
 * the second argument word is stored at +12, and the low byte of the first
 * argument overwrites the top byte of that word (mov.b r0,@(4,r3) with r3 =
 * packet+... i.e. packet+4).  Finally FUN_060b7a5e(0x0200, packet) is called
 * (the 0x0200 constant is the word literal at 0x060B2278, loaded with mov.w).
 * The 8-byte packet is only partially initialised, exactly as in the ROM. */
extern void FUN_060b7a48(u8 *packet);
extern void FUN_060b7a5e(u16 code, u8 *packet);

void FUN_060b223c(u32 a, u32 b)
{
    u8 frame[16];

    *(u32 *)(frame + 0) = a;
    *(u32 *)(frame + 4) = b;

    FUN_060b7a48(frame + 8);
    *(u8 *)(frame + 8) = 113;
    *(u32 *)(frame + 12) = b;
    *(u8 *)(frame + 12) = (u8)a;

    FUN_060b7a5e(0x0200, frame + 8);
}

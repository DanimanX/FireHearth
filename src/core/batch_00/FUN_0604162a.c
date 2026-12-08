/* ROM 0x0604162A */
// @func 0x0604162A DECOMPILED
#include "sh2.h"

extern void FUN_06041670(u32, u32);

/* 32-bit cell in High Work RAM; the address is the literal pool slot 0x06041634. */
#define G_060A4904 (*(u32 *)0x060A4904)

/* Tail call with a constant loaded from memory: the word at 0x060A4904 goes
 * into r5 while r4 is passed through untouched.
 *   ROM: d3 02 (mov.l .pool(0x06041634),r3) / a0 20 (bra FUN_06041670, +0x40)
 *        / 65 32 (mov.l @r3,r5 -- the `bra` delay slot)
 * The callee is 0x46 bytes ahead, within `bra` reach, which a single-function
 * translation unit cannot reproduce: GCC emits `mov.l .LC,r1 ; mov.l @r1,r5 ;
 * mov.l .LC2,r1 ; jmp @r1` instead. The meaning of the cell at 0x060A4904 is
 * not recovered. */
void FUN_0604162a(u32 a)
{
    FUN_06041670(a, G_060A4904);
}

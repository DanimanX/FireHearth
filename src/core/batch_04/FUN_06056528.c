/* ROM 0x06056528 */
// @func 0x06056528 NON_MATCHING
#include "sh2.h"

/* Not a callable function: a jump-table dispatch block that symbols.txt split
 * out of an unnamed routine.
 *
 *     0605651C  mov.l r2,@-r15     ; <- containing code, nowhere in symbols.txt
 *     0605651E  cmp/pz  r1
 *     06056520  bf/s   0x06056554
 *     06056522  mov    #32,r2      ; (delay) upper bound
 *     06056524  cmp/ge r2,r1
 *     06056526  bt     0x06056540  ; selector >= 32 -> exit, otherwise dispatch
 *     06056528  mov.l @(pool),r2   ; pool[0x0605653C] = 0x060564FC
 *     0605652A  add   r1,r2        ; index by r1 -- read here, never written
 *     0605652C  mov.b @r2,r2       ; offset = byte table[0x060564FC + r1]
 *     0605652E  mov.l @(pool),r1   ; pool[0x06056538] = 0x06056546
 *     06056530  add   r2,r1        ; target = 0x06056546 + offset
 *     06056532  jmp   @r1
 *     06056534  nop
 *     06056538  .word 0x06056546   ; the small pool the two loads use
 *     0605653C  .word 0x060564FC
 *     06056540  mov   #0,r0
 *     06056542  rts
 *     06056544  mov.l @r15+,r2
 *
 * 0x060564FC holds the byte offsets 0e 0c 0a 08 06 04 02 00 20 1e 1c 1a ...
 * 2e 2c 2a 28 26 40 3e 3c 3a 48 56, and 0x06056546 is the first of the chain of
 * `shlr r0` fragments that follow in the image (0x06056546, 0x06056558,
 * 0x06056568, ...), which is what the offsets select; reading that chain as a
 * "shift right by k" helper is an inference, the offsets are fact.
 *
 * Evidence that it is a fragment, not an entry point:
 *  - r1 is an argument register in the SH-2 ABI, but this code *reads* it
 *    without ever defining it; the selector is supplied by the enclosing code
 *    and arrives here by a `bt` from 0x06056526, not by a call.
 *  - it has no `rts` and no return convention of its own; control leaves
 *    through `jmp @r1`, and the shared exit at 0x06056540 is what returns.
 *  - the symbol's 0xE-byte extent stops right before the two pool words
 *    (0x06056538 / 0x0605653C) that the block loads, so the listed size is not
 *    self-contained either.
 *
 * Writing C for it would mean inventing both the selector and a return path,
 * so it is left as a stub; the enclosing, unsymbolised routine covers it. */

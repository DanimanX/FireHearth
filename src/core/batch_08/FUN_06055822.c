/* ROM 0x06055822 */
// @func 0x06055822 NON_MATCHING
#include "sh2.h"

/* Not coherent code: 0x06055822 is not a function entry. It lies inside
 * FUN_06055620 (config/symbols.txt: 0x06055620 size 0x298, i.e.
 * 0x06055620-0x060558B8), so the table entry is a mis-split.
 * Bytes: 2baa 2aba 2baa 298a 289a 298a 264a 246a 264a 275a 257a aeeb 275a
 * - three-XOR register swaps (r10<->r11, r8<->r9, r4<->r6, r5<->r7) followed
 * by `bra 0x06055612`, which is also mid-function, not an entry. Ghidra in
 * turn splits this address into a routine that branches into its own middle
 * (LAB_060557da is *before* this address) and reads tables at 0x06055844 /
 * 0x0605584c / 0x06055858 / 0x0605585c that are code bytes of FUN_06055620.
 * There is no rts and no self-contained body: left as a stub. */

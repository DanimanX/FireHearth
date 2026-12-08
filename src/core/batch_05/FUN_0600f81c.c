/* ROM 0x0600F81C */
// @func 0x0600F81C MATCHING
// Byte-exact with Hitachi SHC 5.0r32 `-O1 -speed` (`make verify SHC=1`);
// neither GNU compiler in this repository reproduces it.
#include "sh2.h"

/* Two in-place 32-bit vector adds on a struct passed by pointer:
 *   field +0x08 += field +0x14
 *   field +0x0C += field +0x18
 * The second store sits in the rts delay slot and therefore always runs. */
void FUN_0600f81c(u8 *p)
{
    *(u32 *)(p + 8) += *(u32 *)(p + 20);
    *(u32 *)(p + 12) += *(u32 *)(p + 24);
}

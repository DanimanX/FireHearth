/* ROM 0x0600AD6C */
// @func 0x0600AD6C DECOMPILED
#include "sh2.h"

/* Short init sequence; the last call is a tail call (`lds.l @r15+,pr` sits in
 * the `jmp` delay slot).
 *   0x06058118 is a pool literal passed by value in r4 (a high-work-RAM
 *   address, so it is a pointer argument);
 *   0 is materialised for the second call;
 *   0x0000FFFF is the pool literal for the third call - a BIOS-ROM address,
 *   most likely a vector or callback word, whose role is unconfirmed. */
extern void FUN_060af4a4(void *p);
extern void FUN_060af68a(u32 a0);
extern void FUN_060af676(u32 a0);

#define ADDR_06058118 ((void *)0x06058118)

void FUN_0600ad6c(void)
{
    FUN_060af4a4(ADDR_06058118);
    FUN_060af68a(0);
    FUN_060af676(0x0000FFFF);
}

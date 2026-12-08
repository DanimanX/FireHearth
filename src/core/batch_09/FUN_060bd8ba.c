/* ROM 0x060BD8BA */
// @func 0x060BD8BA DECOMPILED
#include "sh2.h"

extern void FUN_060b2420(void *buf);

/* Pointer held in High Work RAM; whatever it points at gets one byte written. */
#define G_060C47F8 (*(volatile u32 *)0x060C47F8)

/* Fills a 12-byte stack buffer with FUN_060b2420() and copies its first byte
 * into offset +0x40 of the object referenced by G_060C47F8.  The store sits in
 * the delay slot of `rts`, so it always happens. */
void FUN_060bd8ba(void)
{
    u8 buf[12];

    FUN_060b2420(buf);
    *(volatile u8 *)(G_060C47F8 + 0x40) = buf[0];
}

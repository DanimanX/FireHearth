/* ROM 0x0600F84C */
// @func 0x0600F84C DECOMPILED
#include "sh2.h"

/* Field snapshot of the structure at r4.
 *
 * The base offset 0x00FC is the PC-relative word literal at 0x0600F8CC
 * (value 0x00FC, positive as a mov.w load); the `add`/`sub` chain on r0 then
 * walks that base to the absolute offsets used below.  Nine copies are
 * issued in this order (word unless marked halfword):
 *   0x104<-0x0FC  0x108<-0x100  0x110<-0x10E (half)
 *   0x0FC<-0x0F4  0x100<-0x0F8  0x10E<-0x10C (half)
 *   0x0F4<-0x01C  0x0F8<-0x020  0x10C<-0x0A6 (half)
 * The first six shift an 18-byte record forward by 8 bytes; the last three
 * pull a vector from +0x1C/+0x20 (and a halfword from +0x0A6) into the
 * record that was just moved.  The final halfword store sits in the `rts`
 * delay slot, so it always executes. */
void FUN_0600f84c(u8 *p)
{
    *(u32 *)(p + 0x104) = *(u32 *)(p + 0x0FC);
    *(u32 *)(p + 0x108) = *(u32 *)(p + 0x100);
    *(u16 *)(p + 0x110) = *(u16 *)(p + 0x10E);
    *(u32 *)(p + 0x0FC) = *(u32 *)(p + 0x0F4);
    *(u32 *)(p + 0x100) = *(u32 *)(p + 0x0F8);
    *(u16 *)(p + 0x10E) = *(u16 *)(p + 0x10C);
    *(u32 *)(p + 0x0F4) = *(u32 *)(p + 0x01C);
    *(u32 *)(p + 0x0F8) = *(u32 *)(p + 0x020);
    *(u16 *)(p + 0x10C) = *(u16 *)(p + 0x0A6);
}

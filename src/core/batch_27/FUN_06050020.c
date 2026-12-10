/* ROM 0x06050020 */
// @func 0x06050020 DECOMPILED
#include "sh2.h"

/* Picks a random selector that differs from the current one, then installs
 * the matching 4-entry table on the object:
 *
 *   obj[12] = 4;
 *   do { v = mkr_rand_next() & 3; *(u16 *)(obj + 0xEE) = v; }
 *   while (*(u16 *)(obj + 0xEE) == obj[24]);
 *
 * The loop back edge is `bt 0x0605002E`, i.e. it repeats while the new value
 * equals the byte at obj+24 (0xEE is the 16-bit immediate at 0x0605010A used
 * with `mov.w @(r0,r14),r4`).  `switch (v)` then supplies r5:
 * 0x06082468 / 0x06082478 / 0x06082488 / 0x06082498 (pool literals), and
 * FUN_0600b006(obj + 20, table) is called through r13.  Finally the words at
 * obj+40 and obj+44 are cleared (`mov #0,r4`).  Nothing is returned. */
/* The field offset is the PC-relative immediate at 0x0605010A: 0x00EE. */
#define OFF_0605010A 0x00EEu

extern u32 mkr_rand_next(void);
extern void FUN_0600b006(u8 *p, u32 v);

void FUN_06050020(u8 *obj)
{
    u32 v;

    obj[12] = 4;
    do {
        v = mkr_rand_next() & 3;
        *(volatile u16 *)(obj + OFF_0605010A) = (u16)v;
    } while (*(volatile u16 *)(obj + OFF_0605010A) == obj[24]);

    switch (v) {
    case 0:
        FUN_0600b006(obj + 20, 0x06082468);
        break;
    case 1:
        FUN_0600b006(obj + 20, 0x06082478);
        break;
    case 2:
        FUN_0600b006(obj + 20, 0x06082488);
        break;
    case 3:
        FUN_0600b006(obj + 20, 0x06082498);
        break;
    default:
        break;
    }

    *(volatile u32 *)(obj + 40) = 0;
    *(volatile u32 *)(obj + 44) = 0;
}

/* ROM 0x0600B642 */
// @func 0x0600B642 DECOMPILED
#include "sh2.h"

/* Saves a few flag bytes of the sub-record at r5, patches them for the
 * duration of FUN_0600B500, then writes the saved bytes back.
 *
 * Offsets come from PC-relative word literals (the compiler folded
 * `&rec->f8C`-style addresses into 16-bit displacements):
 *   0x0600B6F0 = 140 (0x8C)  saved byte, toggled with 2
 *   0x0600B6F2 = 141 (0x8D)  forced to 1
 *   0x0600B6F4 = 143 (0x8F)  copied over 142 (0x8E)
 *   0x0600B6F6 = 144 (0x90)  forced to 0
 *   0x0600B6F8 = 142 (0x8E)  written back with the value saved from 0x8E
 * The u16 at 108 (0x6C) is tested with bit 16 (0x10): when clear the byte at
 * 0x8C is xor'ed with 2 before anything else (`mov #2,r3` / `xor r3,r2`).
 *
 * r4 and r6/r7 are never touched: the `bsr 0x0600B500` delay slot only sets
 * r5 = the record, and FUN_0600B500 reads r4, r6 and r7 itself (`mov r6,r10`
 * then `mov.w @(6,r10)`, `exts.w r7,r0`), so the three outer arguments are
 * forwarded unchanged. The routine writes no return value. */
extern void FUN_0600b500(u32 a1, u8 *rec, u32 a3, u32 a4);

void FUN_0600b642(u32 a1, u8 *rec, u32 a3, u32 a4)
{
    u8 b8c = rec[0x8C];
    u8 b8d;
    u8 b8e;
    u8 b90;

    if ((*(vu16 *)(rec + 0x6C) & 0x10) == 0)
        rec[0x8C] ^= 2;
    b8d = rec[0x8D];
    rec[0x8D] = 1;
    b8e = rec[0x8E];
    rec[0x8E] = rec[0x8F];
    b90 = rec[0x90];
    rec[0x90] = 0;
    FUN_0600b500(a1, rec, a3, a4);
    rec[0x8C] = b8c;
    rec[0x8D] = b8d;
    rec[0x8E] = b8e;
    rec[0x90] = b90;
}

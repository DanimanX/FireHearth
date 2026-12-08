/* ROM 0x0600E3A4 */
// @func 0x0600E3A4 DECOMPILED
#include "sh2.h"

/* Compares a 4-byte key with the two-word record pair selected by `idx`:
 *
 *   rec = 0x0605A6C4 + idx * 8;             (`shll2` then `shll`, pool literal)
 *   b   = *(u32 *)(rec + 4);
 *   v   = (u8)(value + 48);                 (`add #48,r0`, stored to the byte
 *                                            spill at sp+4)
 *   *(u8 *)(*(u32 *)rec + 3) = v;           (r2 = *(u32 *)rec, `add #3`)
 *   if (FUN_0605638c(*(u32 *)rec, b, 4) == 0)   (memcmp-shaped, n = 4)
 *       return 0;
 *   *(u8 *)0x0605C777 = (u8)(idx + 48);     (0x0605C771 + 6; the byte comes
 *                                            from sp+3, the LSB of the saved
 *                                            first argument)
 *   *(u8 *)0x0605C778 = v;                  (0x0605C771 + 7)
 *   FUN_060067f0(0x0605C771, b);            (r4 = r13, r5 = rec[1])
 *   return 1;
 *
 * 0x0605C771 is a name/message buffer: +6/+7 are filled with the two
 * "+48" byte values before the diagnostic call. */
extern s32 FUN_0605638c(const u8 *a, const u8 *b, u32 n);
extern s32 FUN_060067f0(u32 a, u32 b);

s32 FUN_0600e3a4(u32 idx, u32 value)
{
    u8 *rec = (u8 *)(0x0605A6C4 + idx * 8);
    u32 b = *(volatile u32 *)(rec + 4);
    u8 v = (u8)(value + 48);

    *(volatile u8 *)(*(volatile u32 *)rec + 3) = v;

    if (FUN_0605638c((const u8 *)*(volatile u32 *)rec, (const u8 *)b, 4) == 0)
        return 0;

    *(volatile u8 *)0x0605C777 = (u8)(idx + 48);
    *(volatile u8 *)0x0605C778 = v;
    FUN_060067f0(0x0605C771, b);

    return 1;
}

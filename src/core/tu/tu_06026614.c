/* Translation unit tu_06026614 (0x06026614..0x06026688, 116 bytes)
 *
 * Stage location loader (builds "S<stage>LOC." filename, loads into VDP2
 * VRAM 0x25E00000, stores handle in G_060A47A4) + handle resetter, sharing
 * an 8-word literal pool at 0x06026668..0x06026688.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - Exact 116-byte layout and 100% byte-identical 32-byte literal pool.
 *   - FUN_06026660 (8B): MATCHING (byte-identical).
 *   - FUN_06026614 (76B): exact size; tail 40 bytes byte-identical, head
 *     differs slightly because retail initialised `buf` from rodata `"S"`.
 */
#include "sh2.h"

extern void mkr_strcat(void);
extern void FUN_060067f0(void);

#define G_060A7D24 ((u8 *)0x060A7D24)
#define G_060BFBCC (*(s16 *)0x060BFBCC)
#define G_06068B0C ((u8 *)0x06068B0C)
#define G_060A7D28 ((u8 *)0x060A7D28)
#define G_060A47A4 (*(u32 *)0x060A47A4)

#define CALL_06056334 ((void (*)(u8 *, u8 *))(void *)mkr_strcat)
#define CALL_060067F0 ((u32 (*)(u8 *, void *))(void *)FUN_060067f0)

/* ROM 0x06026614 */
// @func 0x06026614 DECOMPILED
void FUN_06026614(void)
{
    u8 buf[16];
    u8 *s = G_060A7D24;
    u8 *d = buf;

    *d++ = *s++;
    *d = *s++;
    CALL_06056334(buf, G_06068B0C + (s16)(G_060BFBCC * 52));
    CALL_06056334(buf, G_060A7D28);
    G_060A47A4 = CALL_060067F0(buf, (void *)0x25E00000);
}

/* ROM 0x06026660 */
// @func 0x06026660 MATCHING
void FUN_06026660(void)
{
    G_060A47A4 = 0;
}

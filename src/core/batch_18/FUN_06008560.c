/* ROM 0x06008560 */
// @func 0x06008560 DECOMPILED
#include "sh2.h"

extern u32 FUN_0600b344(void *p);

/* Walks one 20-byte bucket of the object table at 0x060A1368 and releases
 * every entry that is either finished or flagged.
 *
 *   r11 = 0x060A1368 + (s8)(idx * 20)   -- `shll2`/`add r3`/`shll2` = *20
 *                                          followed by `exts.b`, so the
 *                                          element offset is a signed byte;
 *   r14 = *(*r11 + 4)                   -- first entry, then the `bra` delay
 *                                          slot at 0x06008584 loads *4(r14);
 *   loop test 0x060085D4: r0 = 0x060A1368 + (s8)(byte(r14+15) * 20) and the
 *   entry is the end of the ring when *4(r0) == r14.
 * Body, entered when FUN_0600b344(entry + 20) is non-zero, or when
 * FUN_0600b344 returned 0 and bit 5 of the halfword at entry + 0x80 is set
 * (`tst #32,r0` / `bt` at 0x060085AC):
 *   ++*(u8 *)(bucket + 18);
 *   if (*(u32 *)(entry + 0xC4)) (*(entry + 0xC4))(entry + 20);
 *   *(u32 *)(entry + 0x6C) = 0;
 *   *(u32 *)(entry + 0x70) = 0;
 * 0x80, 0xC4, 0x6C and 0x70 come from the `mov.w`/`mov #` immediates at
 * 0x060085A6, 0x060085B8, 0x060085CA and 0x060085CE (pool halfwords 0x0080
 * and 0x00C4 at 0x06008690 / 0x06008692).
 * NOTE: symbols.txt records this routine as 0x80 bytes, but the code runs to
 * the `rts` at 0x060085F2; the literal pool at 0x06008594 sits inside the
 * recorded extent and the last two blocks (0x060085E0..0x060085F6) are beyond
 * it.  The whole routine is transcribed here. r0 is never set as a return
 * value, so the routine is void. */
#define ENTRY_OF(i) (0x060A1368u + (u32)(s32)(s8)((i) * 20))

void FUN_06008560(u32 index)
{
    u32 bucket;
    u32 entry;

    bucket = ENTRY_OF(index);                   /* r11 */
    entry = *(u32 *)(bucket + 4);               /* mov.l @(4,r11),r14 */
    entry = *(u32 *)(entry + 4);                /* bra delay slot      */

    while (entry != *(u32 *)(ENTRY_OF(*(u8 *)(entry + 15)) + 4)) {
        if (FUN_0600b344((void *)(entry + 20)) ||
            (*(u16 *)(entry + 0x80) & 0x20u) != 0u) {
            *(u8 *)(bucket + 18) = (u8)(*(u8 *)(bucket + 18) + 1u);
            if (*(u32 *)(entry + 0xC4) != 0u) {
                void (*fn)(u32) = *(void (**)(u32))(entry + 0xC4);

                fn(entry + 20);                 /* jsr @r2, r4 = r14+20 */
            }
            *(u32 *)(entry + 0x6Cu) = 0;        /* mov #108,r0         */
            *(u32 *)(entry + 0x70u) = 0;        /* mov #112,r0         */
        }
        entry = *(u32 *)(entry + 4);            /* mov.l @(4,r14),r14  */
    }
}

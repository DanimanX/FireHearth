/* ROM 0x060AC7B2 */
// @func 0x060AC7B2 DECOMPILED
#include "sh2.h"

extern void FUN_060ac6cc(void);
extern void FUN_060ac84c(u16 *dst, const u16 *src, u32 bytes);
extern void FUN_060ac8cc(void);

/* State word (pool literal 0x060C54D8), the two copy lengths (0x060C54CC /
 * 0x060C54CE) and the source/destination pointer slots of each copy
 * (0x060C2614/0x060C2618 and 0x060C261C/0x060C2620). */
#define W_060C54D8 (*(u16 *)0x060C54D8)
#define W_060C54CC (*(u16 *)0x060C54CC)
#define W_060C54CE (*(u16 *)0x060C54CE)
#define P_060C2614 (*(u32 *)0x060C2614)
#define P_060C2618 (*(u32 *)0x060C2618)
#define P_060C261C (*(u32 *)0x060C261C)
#define P_060C2620 (*(u32 *)0x060C2620)

/* Frame-driven state machine on the word at 0x060C54D8 (the dispatch is a
 * chain of `cmp/eq #n,r0; bt`).
 *   state 1: FUN_060ac6cc(), clear the state word, tail-call FUN_060ac8cc().
 *   state 2: copy two word blocks with FUN_060ac84c(dst, src, len<<2) - the
 *            length word is doubled by `shll2`, so the argument is a byte
 *            count - then FUN_060ac6cc(), clear, tail-call.
 *   states 3..7 and anything else: the bt targets run straight into the
 *            `lds.l @r15+,pr` / `bra 0x60ac8cc` epilogue, so the state word is
 *            NOT cleared there.
 * The `mov.l @r4,r4` / `mov.l @r5,r5` pairs in the bsr delay slots are the
 * pointer dereferences of the two slots.  FUN_060ac8cc() is entered with our
 * return address still in pr (tail call); it returns 0. */
void FUN_060ac7b2(void)
{
    switch (W_060C54D8) {
    case 1:
        FUN_060ac6cc();
        W_060C54D8 = 0;
        break;
    case 2:
        FUN_060ac84c((u16 *)P_060C2614, (const u16 *)P_060C2618,
                     (u32)W_060C54CC << 2);
        FUN_060ac84c((u16 *)P_060C261C, (const u16 *)P_060C2620,
                     (u32)W_060C54CE << 2);
        FUN_060ac6cc();
        W_060C54D8 = 0;
        break;
    }
    FUN_060ac8cc();
}

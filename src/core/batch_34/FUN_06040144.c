/* ROM 0x06040144 */
// @func 0x06040144 DECOMPILED
#include "sh2.h"

/* Scrolls a text/UI box by `amount` pixels in steps of up to 2 pixels per
 * frame. Updates the Y-coordinate and remaining height of each active entry
 * in the 8-byte-stride table at 0x060A5E0C, recycling entries that scroll off
 * onto the byte stack at (*(u8 **)0x060A6958), and yields via FUN_06005b24
 * and FUN_0603f634 after each step. */
extern void FUN_06005b24(void);
extern void FUN_0603f634(u8 *ctx);

#define G_CANCEL_060A48F9 (*(volatile s8 *)0x060A48F9)
#define G_FREEPTR_060A6958 (*(u8 * volatile *)0x060A6958)
#define G_ENTRIES_060A5E0C ((u8 *)0x060A5E0C)

void FUN_06040144(u8 *ctx, s16 amount)
{
    s16  val;
    s16  step;
    s16  rem;
    u8  *ptr;
    u8   id;
    u8  *entry;
    u8  *dst;
    s16  count;

    val = (s16)(*(s16 *)(ctx + 22) - amount);
    *(s16 *)(ctx + 22) = val;
    if (val < 0) {
        *(s16 *)(ctx + 22) = 0;
    }

    while (amount > 0) {
        if (G_CANCEL_060A48F9 != 0) {
            break;
        }
        if (*(s8 *)(ctx + 3) != 0) {
            break;
        }

        step = (amount > 2) ? 2 : amount;
        ptr = ctx + 35;
        rem = *(s16 *)(ctx + 28);

        while (rem != 0) {
            id = *ptr++;
            entry = G_ENTRIES_060A5E0C + ((s32)id * 8);
            val = (s16)(*(s16 *)(entry + 6) - step);
            *(s16 *)(entry + 6) = val;
            rem--;

            if (val < 0) {
                dst = G_FREEPTR_060A6958;
                G_FREEPTR_060A6958 = dst + 1;
                *dst = id;

                count = (s16)(*(s16 *)(ctx + 28) - 1);
                *(s16 *)(ctx + 28) = count;
                *(--ptr) = *(u8 *)(ctx + 35 + count);
            } else {
                *(s16 *)(entry + 2) = (s16)(*(s16 *)(entry + 2) - step);
            }
        }

        FUN_06005b24();
        FUN_0603f634(ctx);
        amount = (s16)(amount - 2);
    }
}

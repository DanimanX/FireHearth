/* ROM 0x060418AC */
// @func 0x060418AC DECOMPILED
#include "sh2.h"

/* Opens one entry of the 24-byte record table at 0x060A6C10.
 *
 * The index is scaled by 24 (shll, add, shll2, shll) and truncated to a byte
 * by extu.b before being added to the table base.  Byte +4 of the record
 * becomes 5 when the word at +20 is non-zero and 1 when it is zero; then
 * FUN_06041916 is called with the four register arguments plus the
 * zero/sign-extended 5th argument (a stack halfword read at 10(r15), i.e.
 * the low half of the first pushed word - the caller at 0x0603A15E pushes
 * 208 there), and its result is this function's return value.  Finally the
 * 6th argument (the second pushed word, read at 12(r15) after the push is
 * popped) is stored at record+16. */
extern s32 FUN_06041916(u32 index, u32 a2, u32 a3, u32 a4, s32 a5);

#define G_060A6C10 0x060A6C10u

s32 FUN_060418ac(u32 index, u32 a2, u32 a3, u32 a4, s16 a5, u32 a6)
{
    u8 *record = (u8 *)(G_060A6C10 + (u8)(24 * index));
    s32 result;

    if (*(u32 *)(record + 20) != 0)
        *(u8 *)(record + 4) = 5;
    else
        *(u8 *)(record + 4) = 1;

    result = FUN_06041916(index, a2, a3, a4, (s32)a5);
    *(u32 *)(record + 16) = a6;
    return result;
}

/* ROM 0x060088C4 */
// @func 0x060088C4 DECOMPILED
#include "sh2.h"

#define TBL_0606C9D0 0x0606C9D0u
#define NO_HIT_06057CA8 0x06057CA8u

/* Linear search over 24-byte records: the first word of each record is its
 * id (positive) and 0 (or a negative value: `cmp/pl`) terminates the table.
 * Returns the record address, or the constant 0x06057CA8 when nothing
 * matches. The id word is loaded twice per iteration (test, then compare), so
 * the table is read through a volatile pointer. */
u32 FUN_060088c4(s16 id)
{
    const volatile s16 *rec = (const volatile s16 *)TBL_0606C9D0;

    while (*rec > 0) {
        if (*rec == id)
            return (u32)rec;
        rec += 12;                       /* 24 bytes per record */
    }
    return NO_HIT_06057CA8;
}

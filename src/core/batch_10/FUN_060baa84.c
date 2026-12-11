/* ROM 0x060BAA84 */
// @func 0x060BAA84 DECOMPILED
#include "sh2.h"

struct handler_rec_060baa84 {
    u32 pad;
    void (*fn)(u32 *);
    u32 pad2[2];
};

#define TBL_060C5930 ((const struct handler_rec_060baa84 *)0x060C5930)

void FUN_060baa84(u32 obj)
{
    u32 *inner = (u32 *)(obj + 12);
    u32 state = inner[7];

    TBL_060C5930[state].fn(inner);
}

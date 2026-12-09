/* ROM 0x060BC778 */
// @func 0x060BC778 DECOMPILED
#include "sh2.h"

extern s32 FUN_060b273c(s32 cached_value);
extern s32 FUN_060bd8ba(void);

/* Pointer to the high work RAM block held in the literal pool. */
#define G_060C47F8 (*(u32 *)0x060C47F8)

/* Offset of the cached value inside the high work RAM block. */
#define WORK_RAM_CACHED_VALUE(base) (*(s32 *)((u8 *)(base) + 52))

/* Reads the cached value from the high work RAM block.  When it is already
   -1 the call is refused with -7.  Otherwise the cached value is handed to
   FUN_060b273c; a zero answer invalidates the cache (stores -1) and the
   work continues through FUN_060bd8ba, any other answer fails with -10. */
s32 FUN_060bc778(void)
{
    u32 *work_ram;
    s32 cached_value;
    s32 query_result;

    work_ram = (u32 *)G_060C47F8;
    cached_value = WORK_RAM_CACHED_VALUE(work_ram);

    if (cached_value == -1)
        return -7;

    query_result = FUN_060b273c(cached_value);

    if (query_result == 0) {
        WORK_RAM_CACHED_VALUE(G_060C47F8) = -1;
        return FUN_060bd8ba();
    }

    return -10;
}

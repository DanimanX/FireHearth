/* ROM 0x0600B5AEA */
// @func 0x060B5AEA DECOMPILED
#include "sh2.h"

/* Probes the stream object: gfs_get_file_info(object, 0, 0, 0, &word) fills a
 * stack word through the pointer that is pushed as its fifth argument (the
 * listing builds an 8-byte frame whose +4 slot holds object+12 and passes
 * the frame base).  The routine then requires word at object+12+80 (= +92)
 * to be 4, then FUN_060baa6a(object) to be non-zero, and finally bit 6 of the
 * returned word to be set; every other outcome returns 0, the full match
 * returns 1. */
extern void gfs_get_file_info(u32 *obj, u32 a, u32 b, u32 c, u32 *out);
extern s32  FUN_060baa6a(u32 *obj);

s32 FUN_060b5aea(u32 *obj)
{
    u32 word;

    gfs_get_file_info(obj, 0, 0, 0, &word);

    if (*(const volatile u32 *)((u8 *)obj + 92) != 4)
        return 0;
    if (FUN_060baa6a(obj) == 0)
        return 1;
    if ((word & 64) == 0)
        return 0;
    return 1;
}

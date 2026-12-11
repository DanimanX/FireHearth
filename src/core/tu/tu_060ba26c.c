/* Translation unit tu_060ba26c (0x060BA26C..0x060BA2DC, 112 bytes)
 *
 * 24-byte table name search and 12-byte record stride calculation.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060ba2c8 (16B) matches retail size, registers, and instructions,
 *     differing only in the order of `shll2 r0` vs `mov r4,r3`.
 *   - FUN_060ba26c (92B retail, 86B SHC 5.0r32) matches control flow, pool
 *     target (0x0605638C), and `and`/`tst` flag check; SHC 5.0r32 folds the
 *     initial `0 < count` check into `cmp/pl` and uses `bf` instead of
 *     `bt/bra/nop`.
 */
#include "sh2.h"

extern void mkr_strncmp(void);

typedef struct {
    u8 pad[11];
    u8 flags;
    u8 name[12];
} Entry_060ba26c;

#define CALL_0605638C ((s32 (*)(const void *, const void *, s32))(void *)mkr_strncmp)

/* ROM 0x060BA26C */
// @func 0x060BA26C DECOMPILED
s32 FUN_060ba26c(Entry_060ba26c *table, const void *name, s32 count)
{
    s32 i = 0;

    if (i < count) {
        do {
            u32 flag;

            if (CALL_0605638C(name, table->name, 12) == 0) {
                return i;
            }
            flag = table->flags & 1;
            if (flag != 0) {
                break;
            }
            i++;
            table++;
        } while (i < count);
    }

    return -1;
}

/* ROM 0x060BA2C8 */
// @func 0x060BA2C8 DECOMPILED
u32 FUN_060ba2c8(u32 index, u32 offset)
{
    return (index << 2) + (index << 3) + offset;
}

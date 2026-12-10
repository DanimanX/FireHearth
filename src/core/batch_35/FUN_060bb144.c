/* ROM 0x060BB144 */
// @func 0x060BB144 DECOMPILED
#include "sh2.h"

typedef s32 (*transfer_check_fn)(void);

#define G_060C5984 (*(transfer_check_fn *)0x060C5984)
#define G_060C5960 ((u32)0x060C5960)

/* Checks transfer completion for a GFS transfer descriptor.  Mode 4 returns 1
 * immediately; destinations in Low Work RAM (0x00200000..0x002FFFFF) or
 * CS0/A-bus (0x02000000..0x058FFFFF) dispatch through 0x060C5984; otherwise
 * dispatches through the 12-byte-strided table at 0x060C5960 indexed by mode. */
s32 FUN_060bb144(u8 *tr)
{
    s32 mode;
    u32 dst;
    u32 addr;
    transfer_check_fn fn;

    mode = *(s32 *)(tr + 56);
    dst = **(u32 **)(tr + 16);
    if (mode == 4) {
        return 1;
    }

    addr = dst & 0x0FFFFFFFu;
    if ((addr >= 0x00200000u && addr < 0x00300000u) ||
        (addr >= 0x02000000u && addr < 0x05900000u)) {
        return G_060C5984();
    }

    fn = *(transfer_check_fn *)(G_060C5960 + (s32)(s8)((s8)mode * 12));
    return fn();
}

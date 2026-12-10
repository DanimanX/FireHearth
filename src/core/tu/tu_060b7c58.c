/* Translation unit tu_060b7c58 (0x060B7C58..0x060B7CA4, 76 bytes)
 *
 * Sega CD / GFS error handler globals (0x060C5570, 0x060C5574, 0x060C5578)
 * and callback dispatch, sharing a literal pool at 0x060B7C98..0x060B7CA4.
 */
#include "sh2.h"

#define G_060C5570 (*(volatile u32 *)0x060C5570)
#define G_060C5574 (*(volatile u32 *)0x060C5574)
#define G_060C5578 (*(volatile u32 *)0x060C5578)

/* ROM 0x060B7C58 */
// @func 0x060B7C58 DECOMPILED
void FUN_060b7c58(void)
{
    G_060C5570 = 0;
    G_060C5574 = 0;
    G_060C5578 = 0;
}

/* ROM 0x060B7C68 */
// @func 0x060B7C68 DECOMPILED
void FUN_060b7c68(u32 arg)
{
    void (*fn)(u32, u32);
    G_060C5570 = arg;
    fn = (void (*)(u32, u32))G_060C5574;
    if (fn != 0)
        fn(G_060C5578, arg);
}

/* ROM 0x060B7C90 (unlisted in symbols.txt) */
u32 FUN_060b7c90(void)
{
    return G_060C5570;
}

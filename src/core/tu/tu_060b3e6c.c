/* Translation unit tu_060b3e6c (0x060B3E6C..0x060B3FC0, 340 bytes)
 *
 * Cinepak / playback wrapper helpers (FUN_060b3e6c, FUN_060b3e80).
 */
#include "sh2.h"

#define G_060C46C4 (*(u32 *)0x060C46C4)

#define CALL_060B7CE4 ((void (*)(void))0x060B7CE4)
#define CALL_060B7D22 ((void (*)(void))0x060B7D22)

/* ROM 0x060B3E6C */
// @func 0x060B3E6C DECOMPILED
u32 FUN_060b3e6c(void)
{
    G_060C46C4 = 0;
    CALL_060B7CE4();
    return 1;
}

/* ROM 0x060B3E80 */
// @func 0x060B3E80 DECOMPILED
void FUN_060b3e80(void)
{
    CALL_060B7D22();
}

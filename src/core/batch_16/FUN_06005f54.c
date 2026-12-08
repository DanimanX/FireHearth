/* ROM 0x06005F54 */
// @func 0x06005F54 DECOMPILED
#include "sh2.h"

/* Copies the parameter block at 0x06083F54 into the runtime cells at
 * 0x060BFBBC.  Every source address is a resolved pool literal, and the
 * r3/r2/r1 register churn between loads is just the compiler reusing
 * scratch registers, so this is a plain sequence of loads and stores:
 *
 *   pool[0x06006054] = 0x06083F54 -> 0x060BFBBC (mov.w)
 *   pool[0x06006058] = 0x060BFBBC
 *   pool[0x0600605C] = 0x06083F56 -> 0x060BFBC0 (mov.w)
 *   pool[0x06006060] = 0x060BFBC0
 *   pool[0x06006064] = 0x06083F58 -> 0x060BFBBE (mov.w)
 *   pool[0x06006068] = 0x060BFBBE
 *   pool[0x0600606C] = 0x06083F5A -> 0x060BFBC2 (mov.w)
 *   pool[0x06006070] = 0x060BFBC2
 *   pool[0x06006074] = 0x06083F5C -> 0x060BFBC4 (mov.w)
 *   pool[0x06006078] = 0x060BFBC4
 *   pool[0x0600607C] = 0x06083F5E -> 0x060BFBC6 (mov.w)
 *   pool[0x06006080] = 0x060BFBC6
 *   pool[0x06006084] = 0x06083F60 -> 0x060BFBC8 (mov.w)
 *   pool[0x06006088] = 0x060BFBC8
 *   pool[0x0600608C] = 0x06083F62 -> 0x060BFBCA (mov.w)
 *   pool[0x06006090] = 0x060BFBCA
 *   pool[0x06006094] = 0x06083F64 -> 0x060BFC31 (mov.b)
 *   pool[0x06006098] = 0x060BFC31
 *   pool[0x0600609C] = 0x06083F65 -> 0x060BFC32 (mov.b)
 *   pool[0x060060A0] = 0x060BFC32
 *   pool[0x060060A4] = 0x06083F66 -> 0x060BFC33 (mov.b)
 *   pool[0x060060A8] = 0x060BFC33
 *   pool[0x060060AC] = 0x06083F67 -> 0x060BFC49 (mov.b, rts delay slot)
 *
 * r0/r4-r7 are never read (no argument), r0 is never written (void). */
#define G_060BFBBC (*(u16 *)0x060BFBBC)
#define G_060BFBBE (*(u16 *)0x060BFBBE)
#define G_060BFBC0 (*(u16 *)0x060BFBC0)
#define G_060BFBC2 (*(u16 *)0x060BFBC2)
#define G_060BFBC4 (*(u16 *)0x060BFBC4)
#define G_060BFBC6 (*(u16 *)0x060BFBC6)
#define G_060BFBC8 (*(u16 *)0x060BFBC8)
#define G_060BFBCA (*(u16 *)0x060BFBCA)
#define G_060BFC31 (*(u8 *)0x060BFC31)
#define G_060BFC32 (*(u8 *)0x060BFC32)
#define G_060BFC33 (*(u8 *)0x060BFC33)
#define G_060BFC49 (*(u8 *)0x060BFC49)

void FUN_06005f54(void)
{
    G_060BFBBC = sh2_rd16(0x06083F54);
    G_060BFBC0 = sh2_rd16(0x06083F56);
    G_060BFBBE = sh2_rd16(0x06083F58);
    G_060BFBC2 = sh2_rd16(0x06083F5A);
    G_060BFBC4 = sh2_rd16(0x06083F5C);
    G_060BFBC6 = sh2_rd16(0x06083F5E);
    G_060BFBC8 = sh2_rd16(0x06083F60);
    G_060BFBCA = sh2_rd16(0x06083F62);
    G_060BFC31 = sh2_rd8(0x06083F64);
    G_060BFC32 = sh2_rd8(0x06083F65);
    G_060BFC33 = sh2_rd8(0x06083F66);
    G_060BFC49 = sh2_rd8(0x06083F67);
}

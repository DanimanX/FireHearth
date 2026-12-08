/* ROM 0x06005E66 */
// @func 0x06005E66 DECOMPILED
#include "sh2.h"

/* Copies a work-RAM record field by field: eight words from 0x060BFBBC and
 * four bytes from 0x060BFC31 into 0x06083F54.  The source order is
 * 0x060BFBBC, 0x060BFBC0, 0x060BFBBE, 0x060BFBC2 .. 0x060BFBCA (pairs
 * (0,1), (2,0), (2,2) ... of the same 12-byte block), i.e. not the linear
 * order, so the stores are written out individually rather than as a copy.
 * Every load is `mov.w` / `mov.b` and every store the same width, hence the
 * u16/u8 accesses; the last store sits in the `rts` delay slot and is no
 * different from the others otherwise. */
#define G_060BFBBC (*(volatile u16 *)0x060BFBBC)
#define G_060BFBBE (*(volatile u16 *)0x060BFBBE)
#define G_060BFBC0 (*(volatile u16 *)0x060BFBC0)
#define G_060BFBC2 (*(volatile u16 *)0x060BFBC2)
#define G_060BFBC4 (*(volatile u16 *)0x060BFBC4)
#define G_060BFBC6 (*(volatile u16 *)0x060BFBC6)
#define G_060BFBC8 (*(volatile u16 *)0x060BFBC8)
#define G_060BFBCA (*(volatile u16 *)0x060BFBCA)
#define G_060BFC31 (*(volatile u8 *)0x060BFC31)
#define G_060BFC32 (*(volatile u8 *)0x060BFC32)
#define G_060BFC33 (*(volatile u8 *)0x060BFC33)
#define G_060BFC49 (*(volatile u8 *)0x060BFC49)

#define G_06083F54 (*(volatile u16 *)0x06083F54)
#define G_06083F56 (*(volatile u16 *)0x06083F56)
#define G_06083F58 (*(volatile u16 *)0x06083F58)
#define G_06083F5A (*(volatile u16 *)0x06083F5A)
#define G_06083F5C (*(volatile u16 *)0x06083F5C)
#define G_06083F5E (*(volatile u16 *)0x06083F5E)
#define G_06083F60 (*(volatile u16 *)0x06083F60)
#define G_06083F62 (*(volatile u16 *)0x06083F62)
#define G_06083F64 (*(volatile u8 *)0x06083F64)
#define G_06083F65 (*(volatile u8 *)0x06083F65)
#define G_06083F66 (*(volatile u8 *)0x06083F66)
#define G_06083F67 (*(volatile u8 *)0x06083F67)

void FUN_06005e66(void)
{
    G_06083F54 = G_060BFBBC;
    G_06083F56 = G_060BFBC0;
    G_06083F58 = G_060BFBBE;
    G_06083F5A = G_060BFBC2;
    G_06083F5C = G_060BFBC4;
    G_06083F5E = G_060BFBC6;
    G_06083F60 = G_060BFBC8;
    G_06083F62 = G_060BFBCA;

    G_06083F64 = G_060BFC31;
    G_06083F65 = G_060BFC32;
    G_06083F66 = G_060BFC33;
    G_06083F67 = G_060BFC49;
}

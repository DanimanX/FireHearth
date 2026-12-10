/* Translation unit tu_060b7ce4 (0x060B7CE4..0x060B7DA4, 192 bytes)
 *
 * Sega CD library init and event-dispatch helpers sharing the 15-word
 * literal pool at 0x060B7D68..0x060B7DA4 (exact 192B TU size under SHC 5.0).
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060b7ce4 (62B): DECOMPILED (68% of 31 insns; tail-call jmp and
 *     FUN_060564ac C ABI vs SHC built-in $strcpy r0/r1 ABI)
 *   - FUN_060b7d22 (70B): DECOMPILED (87% of 35 insns; SHC 5.0 emits tst
 *     instead of and+tst and tail-call jmp to FUN_060564ac)
 */
#include "sh2.h"

#define G_060C556C (*(u32 *)0x060C556C)
#define G_060C4754 (*(u32 *)0x060C4754)
#define G_060C47D8 (*(u32 *)0x060C47D8)
#define G_060C47DC (*(u32 *)0x060C47DC)
#define G_060C47E0 (*(u32 *)0x060C47E0)

extern void FUN_060b996c(void);
extern void FUN_060be504(void);
extern void FUN_060b7cae(void);
extern void FUN_060b7c58(void);
extern void FUN_060b7f8e(u32 spot);
extern u8 *FUN_060564ac(u8 *dst, u8 *src);

/* ROM 0x060B7CE4 */
// @func 0x060B7CE4 DECOMPILED
void FUN_060b7ce4(void)
{
    G_060C556C = 0;
    G_060C4754 = 0;
    G_060C47D8 = 0;
    G_060C47DC = 0;
    G_060C47E0 = 0;

    FUN_060b996c();
    FUN_060be504();
    FUN_060b7cae();
    FUN_060b7c58();

    FUN_060564ac((u8 *)0x060C554C, (u8 *)0x060C58D4);
}

/* ROM 0x060B7D22 */
// @func 0x060B7D22 DECOMPILED
void FUN_060b7d22(void)
{
    u32 *p = (u32 *)0x060C567C;
    u32 spot = 0x060C4758;

    for (; p < (u32 *)0x060C56FC; p++, spot += 4) {
        if ((*p & G_060C556C) != 0)
            FUN_060b7f8e(spot);
    }

    G_060C556C = 0;
    FUN_060564ac((u8 *)0x060C554C, (u8 *)0x060C58F0);
}

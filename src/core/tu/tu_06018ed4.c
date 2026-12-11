/* Translation unit tu_06018ed4 (0x06018ED4..0x06018FF0, 284 bytes)
 *
 * Per-frame mode/input handler (FUN_06018ed4) and 3-slot chain teardown +
 * flag clearer (FUN_06018f3a), sharing a 15-word literal pool at
 * 0x06018FB4..0x06018FF0.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_06018ed4 (102B): retail uses PC-relative `bsr 0x06018E5A` and tail
 *     `bra 0x060190E0` (0 extra pool words), whereas a standalone TU emits
 *     `mov.l`/`jsr` and `mov.l`/`jmp` (+4B code, +2 pool words), shifting all
 *     subsequent pool displacements.
 *   - FUN_06018f3a (122B): retail emits unrotated bottom-tested loops (`bra`
 *     to condition) and loads 0x0609AB0E separately from the pool; SHC with
 *     `-speed` rotates the loops and derives 0x0609AB0E via `add #8` from
 *     0x0609AB06.
 */
#include "sh2.h"

extern void FUN_06018e5a(void);
extern void FUN_0601d1e4(void);
extern void FUN_060190e0(void);
extern void FUN_06007eb6(void);
extern void FUN_06007e92(void);
extern void FUN_06007ffc(void);

typedef struct Node_06018f3a {
    u32 f00;
    struct Node_06018f3a *next;
} Node_06018f3a;

#define G_060BFBCC (*(s16 *)0x060BFBCC)
#define G_060A4928 (*(u32 *)0x060A4928)
#define G_060BFC30 (*(s8 *)0x060BFC30)
#define G_060A4818 (*(u16 *)0x060A4818)
#define G_060BFBCA (*(u16 *)0x060BFBCA)
#define G_060BFBC8 (*(u16 *)0x060BFBC8)
#define G_0605DBA8 ((s16 *)0x0605DBA8)
#define G_0609AB06 (*(u8 *)0x0609AB06)
#define G_0609AB07 (*(u8 *)0x0609AB07)
#define G_0609AB08 (*(u8 *)0x0609AB08)
#define G_0609AB0E (*(u16 *)0x0609AB0E)

#define CALL_06018E5A ((s32 (*)(s32))(void *)FUN_06018e5a)
#define CALL_0601D1E4 ((s8 (*)(s32, s32))(void *)FUN_0601d1e4)
#define CALL_060190E0 ((void (*)(void))(void *)FUN_060190e0)
#define CALL_06007EB6 ((Node_06018f3a *(*)(s32, s32, s32))(void *)FUN_06007eb6)
#define CALL_06007E92 ((Node_06018f3a *(*)(s32, s32, Node_06018f3a *))(void *)FUN_06007e92)
#define CALL_06007FFC ((void (*)(Node_06018f3a *))(void *)FUN_06007ffc)

/* ROM 0x06018ED4 */
// @func 0x06018ED4 DECOMPILED
void FUN_06018ed4(void)
{
    s32 mode = G_060BFBCC;

    if (mode == 1 || mode == 51)
        return;
    if (CALL_06018E5A(mode) == 0 && G_060A4928 == 0)
        return;
    if (G_060A4818 & G_060BFBCA)
        G_060BFC30 = CALL_0601D1E4(G_060BFC30, 1);
    if (G_060A4818 & G_060BFBC8)
        G_060BFC30 = CALL_0601D1E4(G_060BFC30, -1);
    CALL_060190E0();
}

/* ROM 0x06018F3A */
// @func 0x06018F3A DECOMPILED
void FUN_06018f3a(void)
{
    s16 *s;
    Node_06018f3a *p;

    for (s = G_0605DBA8; s < G_0605DBA8 + 3; s++) {
        for (p = CALL_06007EB6(*s, 0, 0); p != 0; p = CALL_06007E92(*s, 0, p->next)) {
            CALL_06007FFC(p);
            if (p->next == 0)
                break;
        }
    }

    G_0609AB06 = 0;
    G_0609AB07 = 0;
    G_0609AB08 = 0;
    G_0609AB0E = 0;
}

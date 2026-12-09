/* ROM 0x060287A0 */
// @func 0x060287A0 DECOMPILED
#include "sh2.h"

extern s32 FUN_06019a5a(s32);
extern void FUN_06006938(s32);
extern s32 FUN_06055958(s32, s32);
extern s32 FUN_06055ab4(s32, s32);
extern s32 FUN_06006830(s32, s32);

#define G_060A1744 (*(s32 *)0x060A1744)
#define G_060A1748 (*(s32 *)0x060A1748)
#define G_060BFBCC (*(u16 *)0x060BFBCC)
#define G_0609CCC0 ((u8 *)0x0609CCC0)
#define G_0609BF70 (*(s32 *)0x0609BF70)
#define G_0609BF74 (*(s32 *)0x0609BF74)

s32 FUN_060287a0(s32 input_id)
{
    s32 resolved_id;
    s32 result;

    resolved_id = input_id;
    if (resolved_id != -1) {
        resolved_id = FUN_06019a5a(resolved_id);
    }

    if (resolved_id == -1) {
        return resolved_id;
    }

    if (G_060A1744 == resolved_id) {
        return resolved_id;
    }

    if (G_060A1744 != -1) {
        FUN_06006938(G_060A1748);
    }

    G_060A1744 = resolved_id;

    G_0609CCC0[0] = 83;
    FUN_06055958(G_060BFBCC, 10);
    G_0609CCC0[1] = 10 + 48;
    FUN_06055958(G_060BFBCC, 10);
    G_0609CCC0[2] = 10 + 48;
    G_0609CCC0[3] = 95;
    FUN_06055958(resolved_id, 10);
    G_0609CCC0[4] = 10 + 48;
    FUN_06055ab4(resolved_id, 10);
    G_0609CCC0[5] = 10 + 48;
    G_0609CCC0[6] = 46;
    G_0609CCC0[7] = 67;
    G_0609CCC0[8] = 85;
    G_0609CCC0[9] = 84;
    G_0609CCC0[10] = 0;

    G_0609BF70 = 0;
    G_0609BF74 = 0;
    result = FUN_06006830(0, 0);
    G_0609BF70 = result;
    G_0609BF74 = result;
    G_060A1748 = result;

    return result;
}

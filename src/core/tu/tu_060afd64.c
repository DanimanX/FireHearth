/* Translation unit tu_060afd64 (0x060AFD64..0x060AFED8, 372 bytes)
 *
 * VDP1 command buffer flush and command emit helpers
 * (FUN_060afd64, FUN_060afdce).
 */
#include "sh2.h"

extern void FUN_060a9b60(void);
extern void FUN_060a9c90(void);
extern void FUN_060b770c(void);
extern void FUN_06042e00(void);
extern void FUN_06042e04(void);
extern void FUN_060b769c(void);

#define CALL_060A9B60 ((void (*)(u32, u32, u32))(void *)FUN_060a9b60)
#define CALL_060A9C90 ((void (*)(void))(void *)FUN_060a9c90)
#define CALL_060B770C ((void (*)(void))(void *)FUN_060b770c)
#define CALL_06042E00 ((void (*)(u32, u32, u32))(void *)FUN_06042e00)
#define CALL_06042E04 ((void (*)(void))(void *)FUN_06042e04)
#define CALL_060B769C ((void (*)(u32))(void *)FUN_060b769c)

typedef struct {
    u16 f00;
    u16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    u16 f0a;
    s16 f0c;
    s16 f0e;
    u8  pad10[16];
} Cmd32_060afd64;

#define G_060C4668 (*(s32 *)0x060C4668)
#define G_060C466C (*(s32 *)0x060C466C)
#define G_060C4670 (*(Cmd32_060afd64 **)0x060C4670)
#define G_060C3BF8 (*(s32 *)0x060C3BF8)
#define G_060C3BEC (*(s32 *)0x060C3BEC)
#define G_060C3C60 (*(u32 *)0x060C3C60)
#define G_060C3C08 (*(u32 *)0x060C3C08)
#define G_060C3C1C (*(u16 *)0x060C3C1C)
#define G_060C3BF4 (*(s32 *)0x060C3BF4)
#define G_060C3BD4 (*(s32 *)0x060C3BD4)
#define G_060C3BD8 (*(s32 *)0x060C3BD8)

#define BUF_060C3C66 0x060C3C66u

/* ROM 0x060AFD64 */
// @func 0x060AFD64 DECOMPILED
void FUN_060afd64(void)
{
    s32 cnt = G_060C4668;

    if (cnt != 0) {
        CALL_060A9B60(G_060C3C08 + (u32)(G_060C466C * 32), BUF_060C3C66,
                      (u32)(cnt * 32));
        CALL_060A9C90();
    }

    if (G_060C3BF8 != 0) {
        CALL_060B770C();
        G_060C3C60 = G_060C3C08 + (u32)(G_060C3BEC * 32);
        G_060C4668 = 0;
        G_060C466C = G_060C3BEC;
        G_060C4670 = (Cmd32_060afd64 *)BUF_060C3C66;
    }
}

/* ROM 0x060AFDCE */
// @func 0x060AFDCE DECOMPILED
void FUN_060afdce(u32 param_a, s16 *param_b)
{
    Cmd32_060afd64 *cmd;
    s16 v;

    if (G_060C3BEC >= (s32)G_060C3C1C) {
        CALL_06042E00(0x060C58B4u, 0x060C5830u, 0x060C581Cu);
        CALL_06042E04();
    }

    if (G_060C3BF4 != 0) {
        CALL_060B769C(param_a);
    }

    if (G_060C4668 >= 80) {
        CALL_060A9B60(G_060C3C08 + (u32)(G_060C466C * 32), BUF_060C3C66,
                      0x0A00u);
        CALL_060A9C90();
        G_060C466C += 80;
        G_060C4668 = 0;
        G_060C4670 = (Cmd32_060afd64 *)BUF_060C3C66;
    }

    cmd = G_060C4670++;
    G_060C4668++;
    G_060C3BEC++;

    cmd->f00 = 10;
    v = param_b[0];
    cmd->f0c = v;
    G_060C3BD4 = v;
    v = param_b[1];
    cmd->f0e = v;
    G_060C3BD8 = v;
}

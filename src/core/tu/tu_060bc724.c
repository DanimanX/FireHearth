/* Translation unit tu_060bc724 (0x060BC724..0x060BC818, 244 bytes) */
#include "sh2.h"

extern void FUN_060bd1b0(void);
extern void FUN_060b273c(void);
extern void FUN_060bd8ba(void);
extern void FUN_060bd240(void);

typedef struct {
    u8 pad000[0x34];
    s32 f34;
    u8 pad038[0x2F0];
    s32 f328;
    u32 f32c;
    u32 f330;
    u32 f334;
    s32 f338;
    u32 f33c;
    u32 f340;
    u32 f344;
} CtlBlock_060bc724;

#define G_CTL (*(CtlBlock_060bc724 * volatile *)0x060C47F8)

#define CALL_060BD1B0 ((void (*)(u32 *))(void *)FUN_060bd1b0)
#define CALL_060B273C ((s32 (*)(void))(void *)FUN_060b273c)
#define CALL_060BD8BA ((void (*)(void))(void *)FUN_060bd8ba)
#define CALL_060BD240 ((void (*)(u32 *))(void *)FUN_060bd240)

/* ROM 0x060BC724 */
// @func 0x060BC724 DECOMPILED
s32 FUN_060bc724(u32 a, u32 b, u32 c)
{
    u32 local;

    if (G_CTL->f328 != 0)
        return -1;
    if (G_CTL->f34 != -1)
        return -5;

    G_CTL->f34 = (s32)a;
    G_CTL->f328 = 1;
    G_CTL->f32c = a;
    G_CTL->f330 = b;
    G_CTL->f334 = c;

    CALL_060BD1B0(&local);
    return 0;
}

/* ROM 0x060BC778 */
// @func 0x060BC778 DECOMPILED
s32 FUN_060bc778(void)
{
    s32 res;

    if (G_CTL->f34 == -1)
        return -7;

    res = CALL_060B273C();
    G_CTL->f34 = -1;
    if (res != 0)
        return -10;

    CALL_060BD8BA();
    return 0;
}

/* ROM 0x060BC7BE */
// @func 0x060BC7BE DECOMPILED
s32 FUN_060bc7be(u32 a, u32 b, u32 c)
{
    u32 local;

    if (G_CTL->f338 != 0)
        return -1;
    if (G_CTL->f34 == (s32)a)
        return -5;

    G_CTL->f338 = 1;
    G_CTL->f33c = a;
    G_CTL->f340 = b;
    G_CTL->f344 = c;

    CALL_060BD240(&local);
    return 0;
}

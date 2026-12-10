/* Translation unit tu_06031064 (0x06031064..0x06031220, 444 bytes)
 *
 * Backup RAM (BUP) wrapper routines and unlisted format helper (0x06031104)
 * sharing the 8-word literal pool at 0x06031200..0x06031220.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - smpc_bup_init (118B): PARTIAL 85%
 *   - FUN_060310da (42B):  PARTIAL 65%
 *   - FUN_06031104 (156B): unlisted BUP_Format retry helper
 *   - FUN_060311a0 (12B):  MATCHING (byte-identical)
 *   - FUN_060311ac (26B):  CLOSE 100% (all 12 insns and pool displacements
 *     identical; only r2 vs r3 for the 0x060A49BC store address)
 *   - FUN_060311c6 (6B):   MATCHING (byte-identical)
 *   - FUN_060311cc (52B):  DIFFERS 46% (shared epilogue keeps TU literal-pool
 *     alignment exact despite extern jsr instead of bsr to FUN_060315e0)
 */
#include "sh2.h"

extern s32 FUN_060315e0(s32 a, s32 b);

typedef struct {
    u16 unit_id;
    u16 partition;
} BupConfig;

#define SMPC_SF     (*(volatile u8 *)0x20100063)
#define SMPC_COMREG (*(volatile u8 *)0x2010001F)
#define G_06000354  (*(volatile u32 *)0x06000354)
#define G_06000358  (*(volatile u32 *)0x06000358)
#define G_060A49B0  ((BupConfig *)0x060A49B0)
#define G_060A49BC  (*(u32 *)0x060A49BC)

/* ROM 0x06031064 */
// @func 0x06031064 DECOMPILED
u32 smpc_bup_init(void)
{
    u32 flags;
    s32 i;

    while ((SMPC_SF & 1) == 1)
        ;
    SMPC_SF = 1;
    SMPC_COMREG = 26;
    while ((SMPC_SF & 1) != 0)
        ;
    ((void (*)(u32, u32, BupConfig *))G_06000358)(0x00200000, 0x00204000, G_060A49B0);
    flags = 0;
    for (i = 0; i < 2; i++) {
        if (G_060A49B0[i].unit_id != 0)
            flags |= i;
    }
    while ((SMPC_SF & 1) == 1)
        ;
    SMPC_SF = 1;
    SMPC_COMREG = 25;
    while ((SMPC_SF & 1) != 0)
        ;
    return flags;
}

/* ROM 0x060310DA */
// @func 0x060310DA DECOMPILED
s32 FUN_060310da(void)
{
    u8 buf[24];
    s32 (*fn)(u32, s32, u8 *);

    fn = (s32 (*)(u32, s32, u8 *))(*(volatile u32 *)(G_06000354 + 12));
    if (fn(G_060A49BC, 0, buf) == 2)
        return -1;
    return 0;
}

/* ROM 0x06031104 (unlisted in symbols.txt; BUP_Format wrapper with retries) */
s32 FUN_06031104(void)
{
    volatile s32 retry;
    s32 r;

    while ((SMPC_SF & 1) == 1)
        ;
    SMPC_SF = 1;
    SMPC_COMREG = 26;
    while ((SMPC_SF & 1) != 0)
        ;

    for (retry = 0; retry < 4; retry++) {
        r = ((s32 (*)(u32))(*(volatile u32 *)(G_06000354 + 8)))(G_060A49BC);
        if (r == 0) {
            while ((SMPC_SF & 1) == 1)
                ;
            SMPC_SF = 1;
            SMPC_COMREG = 25;
            while ((SMPC_SF & 1) != 0)
                ;
            return (s32)G_060A49BC;
        }
        r = FUN_060315e0(r, 4);
        if (r != -11)
            break;
    }

    while ((SMPC_SF & 1) == 1)
        ;
    SMPC_SF = 1;
    SMPC_COMREG = 25;
    while ((SMPC_SF & 1) != 0)
        ;
    return r;
}

/* ROM 0x060311A0 */
// @func 0x060311A0 MATCHING
u32 FUN_060311a0(u32 i)
{
    return G_060A49B0[i].unit_id;
}

/* ROM 0x060311AC */
// @func 0x060311AC DECOMPILED
s32 FUN_060311ac(u32 idx)
{
    if (G_060A49B0[idx].unit_id == 0)
        return -1;

    G_060A49BC = idx;
    return (s32)idx;
}

/* ROM 0x060311C6 */
// @func 0x060311C6 MATCHING
u32 FUN_060311c6(void)
{
    return G_060A49BC;
}

/* ROM 0x060311CC */
// @func 0x060311CC DECOMPILED
s32 FUN_060311cc(u32 arg)
{
    u32 stat[6];
    s32 r;

    r = ((s32 (*)(u32, u32, void *))(*(volatile u32 *)(G_06000354 + 12)))
            (G_060A49BC, arg, stat);

    if (r != 0)
        r = FUN_060315e0(r, 0);
    else
        r = (s32)stat[5];
    return r;
}

/* Translation unit tu_060060e0 (0x060060E0..0x060064AC, 972 bytes)
 *
 * Screen fade dispatch group installers, callback trampolines, color-offset
 * wrapper, and fade state machine / V-blank helpers (exact retail pool
 * alignment at 0x060062E0):
 *   - FUN_060060e0 (38B): DECOMPILED (CLOSE 100% of 18 insns; exact pool
 *                         offsets, 1-slot scratch register swap r2/r3)
 *   - FUN_06006106 (38B): DECOMPILED (CLOSE 100% of 18 insns; exact pool
 *                         offsets, 1-slot scratch register swap r2/r3)
 *   - FUN_0600612c  (8B): MATCHING   (8 bytes byte-identical under SHC 5.0r32)
 *   - FUN_06006134  (8B): MATCHING   (8 bytes byte-identical under SHC 5.0r32)
 *   - FUN_0600613c  (8B): MATCHING   (8 bytes byte-identical under SHC 5.0r32)
 *   - FUN_06006144  (8B): MATCHING   (8 bytes byte-identical under SHC 5.0r32)
 *   - FUN_06006166 (44B): MATCHING   (44 bytes byte-identical under SHC 5.0r32)
 */
#include "sh2.h"

extern void FUN_060aeeb0(void);
extern void FUN_060b1bbc(void);
extern void FUN_060b1ba8(void);
extern void vdp2_enable_display(void);
extern void vdp2_disable_display(void);
extern void FUN_0602a670(void);
extern void FUN_06004a20(void);
extern void FUN_06004a64(void);

#define G_06083F28 (*(u32 *)0x06083F28)
#define G_06083F2C (*(u32 *)0x06083F2C)
#define G_06083F30 (*(u32 *)0x06083F30)
#define G_06083F34 (*(u32 *)0x06083F34)
#define G_06083F38 (*(u32 *)0x06083F38)
#define G_06083F3C (*(s32 *)0x06083F3C)
#define G_06083F68 (*(u8  *)0x06083F68)
#define G_06083F69 (*(u8  *)0x06083F69)
#define G_06083F6C (*(s32 *)0x06083F6C)
#define G_06083F70 (*(s32 *)0x06083F70)
#define G_06083F74 (*(u16 *)0x06083F74)
#define G_06083F76 (*(u16 *)0x06083F76)
#define G_06083F78 (*(u16 *)0x06083F78)
#define G_060A1418 (*(u16 *)0x060A1418)
#define G_060A1420 (*(s32 *)0x060A1420)
#define G_060A142C (*(u16 *)0x060A142C)
#define G_06057AF0 (*(u16 **)0x06057AF0)
#define G_06057AF4 (*(u16 **)0x06057AF4)

#define CALL_060AEEB0 ((void (*)(s32, s32, s16, s16, s16))(void *)FUN_060aeeb0)
#define CALL_06006166 ((void (*)(s16, s16, s16))(void *)FUN_06006166)
#define CALL_060B1BBC ((s32  (*)(s32))(void *)FUN_060b1bbc)
#define CALL_060B1BA8 ((s32  (*)(s32, s32))(void *)FUN_060b1ba8)
#define CALL_06004AF6 ((void (*)(void))(void *)vdp2_enable_display)
#define CALL_06004B74 ((void (*)(void))(void *)vdp2_disable_display)
#define CALL_0602A670 ((void (*)(void))(void *)FUN_0602a670)
#define CALL_06004A20 ((void (*)(void))(void *)FUN_06004a20)
#define CALL_06004A64 ((void (*)(void))(void *)FUN_06004a64)

static void FUN_0600614c(void);
static void FUN_06006154(void);
static u32  FUN_0600615c(void);
void FUN_06006166(s16 a, s16 b, s16 c);
void FUN_06006192(s32 a, s32 b, s32 c);
static void FUN_060061ba(void);

/* ROM 0x060060E0 */
// @func 0x060060E0 DECOMPILED
void FUN_060060e0(u32 handler, u32 a1, u32 a2)
{
    if (handler == 0) {
        G_06083F28 = (u32)FUN_0600614c;
        G_06083F30 = (u32)FUN_0600615c;
        G_06083F38 = (u32)FUN_060061ba;
    } else {
        G_06083F28 = handler;
        G_06083F30 = a1;
        G_06083F38 = a2;
    }
}

/* ROM 0x06006106 */
// @func 0x06006106 DECOMPILED
void FUN_06006106(u32 handler, u32 a1, u32 a2)
{
    if (handler == 0) {
        G_06083F2C = (u32)FUN_06006154;
        G_06083F34 = (u32)FUN_0600615c;
        G_06083F38 = (u32)FUN_060061ba;
    } else {
        G_06083F2C = handler;
        G_06083F34 = a1;
        G_06083F38 = a2;
    }
}

/* ROM 0x0600612C */
// @func 0x0600612C MATCHING
void FUN_0600612c(void)
{
    ((void (*)(void))G_06083F28)();
}

/* ROM 0x06006134 */
// @func 0x06006134 MATCHING
void FUN_06006134(void)
{
    ((void (*)(void))G_06083F2C)();
}

/* ROM 0x0600613C */
// @func 0x0600613C MATCHING
u32 FUN_0600613c(void)
{
    return ((u32 (*)(void))G_06083F30)();
}

/* ROM 0x06006144 */
// @func 0x06006144 MATCHING
u32 FUN_06006144(void)
{
    return ((u32 (*)(void))G_06083F34)();
}

/* ROM 0x0600614C (unlisted helper in retail TU) */
static void FUN_0600614c(void)
{
    G_060A1420 = 1;
}

/* ROM 0x06006154 (unlisted helper in retail TU) */
static void FUN_06006154(void)
{
    G_060A1420 = 2;
}

/* ROM 0x0600615C (unlisted helper in retail TU) */
static u32 FUN_0600615c(void)
{
    return G_060A1420 == 0;
}

/* ROM 0x06006166 */
// @func 0x06006166 MATCHING
void FUN_06006166(s16 a, s16 b, s16 c)
{
    CALL_060AEEB0(0, 0x0000FF3C, a, b, c);
}

/* ROM 0x06006192 (unlisted helper in retail TU) */
void FUN_06006192(s32 a, s32 b, s32 c)
{
    FUN_06006166((s16)((u32)(a + 0x8000) >> 16),
                 (s16)((u32)(b + 0x8000) >> 16),
                 (s16)((u32)(c + 0x8000) >> 16));
}

/* ROM 0x060061BA (unlisted helper in retail TU) */
static void FUN_060061ba(void)
{
    s32 step = G_06083F6C;

    switch (G_060A1420) {
    case 0:
        break;
    case 1:
        G_06083F3C = 0;
        G_060A1420 = 5;
        break;
    case 5:
        if (G_06083F3C-- > 0)
            break;
        G_06083F3C = 15;
        G_06083F6C = CALL_060B1BA8(0x00FF0000, CALL_060B1BBC(15));
        G_060A1420 = 3;
        CALL_06004AF6();
        break;
    case 2:
        G_06083F3C = -15;
        G_060A1420 = 6;
        break;
    case 6:
        if (G_06083F3C-- > 0)
            break;
        G_06083F3C = 15;
        G_06083F6C = CALL_060B1BA8((s32)0xFF010000, CALL_060B1BBC(15));
        G_060A1420 = 4;
        break;
    case 3:
        if (G_06083F68 == 0) {
            if ((G_06083F70 += step) >= 0) {
                CALL_06006166(0, 0, 0);
                G_06083F70 = 0;
                G_060A1420 = 0;
                G_06083F3C = 0;
            } else {
                FUN_06006192(G_06083F70, G_06083F70, G_06083F70);
            }
        } else {
            if ((G_06083F70 -= step) <= 0) {
                CALL_06006166(0, 0, 0);
                G_06083F70 = 0;
                G_060A1420 = 0;
                G_06083F3C = 0;
            } else {
                FUN_06006192(G_06083F70, G_06083F70, G_06083F70);
            }
        }
        break;
    case 4:
        if (G_06083F68 == 0) {
            if ((G_06083F70 += step) <= (s32)0xFF010000) {
                CALL_06006166(-255, -255, -255);
                G_06083F70 = (s32)0xFF010000;
                G_060A1420 = 0;
                G_06083F3C = 0;
                CALL_06004B74();
            } else {
                FUN_06006192(G_06083F70, G_06083F70, G_06083F70);
            }
        } else {
            if ((G_06083F70 -= step) >= (s32)(255.0 * 65536.0)) {
                CALL_06006166(255, 255, 255);
                G_06083F70 = (s32)(255.0 * 65536.0);
                G_060A1420 = 0;
                G_06083F3C = 0;
            } else {
                FUN_06006192(G_06083F70, G_06083F70, G_06083F70);
            }
        }
        break;
    }
}

/* ROM 0x06006412 (unlisted helper in retail TU) */
void FUN_06006412(void)
{
    void (*fn)(void) = (void (*)(void))G_06083F38;
    if (fn != 0 && G_06083F69 == 0) {
        fn();
    }
    CALL_0602A670();
    CALL_06004A20();
}

/* ROM 0x06006438 (unlisted helper in retail TU) */
void FUN_06006438(void)
{
    CALL_06004A64();
}

/* ROM 0x0600643E (unlisted helper in retail TU) */
void FUN_0600643e(void)
{
    G_06083F74 = *G_06057AF0;
    G_06083F76 = G_060A142C;
    G_06083F78 = G_060A1418;
    G_06083F74 = *G_06057AF4;
}

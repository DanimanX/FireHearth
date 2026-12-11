/* Translation unit tu_06030dd4 (0x06030DD4..0x06031064, 656 bytes)
 *
 * Distorted sprite quad draw helper, scroll/wipe state accessors, and
 * three-layer scroll/wipe animation step routines.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_06030dd4 (154B): DECOMPILED (80%)
 *   - FUN_06030e6e  (16B): MATCHING   (16 bytes byte-identical under SHC 5.0r32)
 *   - FUN_06030e7e  (10B): MATCHING   (10 bytes byte-identical under SHC 5.0r32)
 *   - FUN_06030e88  (16B): DECOMPILED (CLOSE 100% of 8 insns; same-TU bsr
 *                                      FUN_06030f88 displacement only)
 *   - FUN_06030e98  (10B): MATCHING   (10 bytes byte-identical under SHC 5.0r32)
 *   - FUN_06030ea2  (56B): DECOMPILED (59%; SHC folds adjacent fixed-address
 *                                      stores via add #6,rN)
 *   - FUN_06030eda (104B): DECOMPILED (85%)
 *   - FUN_06030f88  (54B): DECOMPILED (78%)
 *   - FUN_06030fbe (116B): DECOMPILED (68%)
 */
#include "sh2.h"

extern void FUN_0600ada4(void);
extern void FUN_060b0940(void);
extern void FUN_06030744(void);
extern void FUN_060307aa(void);
extern void FUN_060308a6(void);

typedef struct {
    s16 x;
    s16 y;
} XyInt;

#define CALL_0600ADA4 ((s16 (*)(s16))(void *)FUN_0600ada4)
#define CALL_060B0940 ((void (*)(s16, s16, s16, u32, s16, XyInt *, u32))(void *)FUN_060b0940)
#define CALL_06030744 ((void (*)(s16, s16))(void *)FUN_06030744)
#define CALL_060307AA ((void (*)(s16, s16))(void *)FUN_060307aa)
#define CALL_060308A6 ((void (*)(s16, s16))(void *)FUN_060308a6)

#define G_060A48E0 (*(XyInt *)0x060A48E0)
#define G_060A48E4 (*(XyInt *)0x060A48E4)
#define G_060A48E8 (*(XyInt *)0x060A48E8)
#define G_060A48EC (*(s16 *)0x060A48EC)

#define G_060A499C (*(s16 *)0x060A499C)
#define G_060A499E (*(s16 *)0x060A499E)
#define G_060A49A0 (*(s16 *)0x060A49A0)
#define G_060A49A2 (*(s16 *)0x060A49A2)
#define G_060A49A4 (*(s16 *)0x060A49A4)
#define G_060A49A6 (*(s16 *)0x060A49A6)
#define G_060A49A8 (*(s16 *)0x060A49A8)
#define G_060A49AA (*(s16 *)0x060A49AA)
#define G_060A49AC (*(s16 *)0x060A49AC)

void FUN_06030ea2(void);
void FUN_06030f88(void);

/* ROM 0x06030DD4 */
// @func 0x06030DD4 DECOMPILED
void FUN_06030dd4(s16 x, s16 y, s16 dx_top, s16 dx_bot, s16 width_unit, s16 char_idx)
{
    XyInt pts[4];
    s16 h;
    s16 x_right;
    s16 y_bot;

    h = CALL_0600ADA4((s16)(G_060A48EC + char_idx));
    x_right = (s16)(x + (width_unit << 2));
    y_bot = (s16)(y + h - 1);

    pts[0].x = (s16)(x + dx_top);
    pts[0].y = y;
    pts[1].x = (s16)(x_right + dx_top - 1);
    pts[1].y = y;
    pts[2].x = (s16)(x_right + dx_bot - 1);
    pts[2].y = y_bot;
    pts[3].x = (s16)(x + dx_bot);
    pts[3].y = y_bot;

    CALL_060B0940(0x03BF, 0, 0x0080, 0x0000FFFF, (s16)(G_060A48EC + char_idx), pts, 0x0000FFFF);
}

/* ROM 0x06030E6E */
// @func 0x06030E6E MATCHING
void FUN_06030e6e(void)
{
    FUN_06030ea2();
    G_060A49AC = 1;
}

/* ROM 0x06030E7E */
// @func 0x06030E7E MATCHING
s32 FUN_06030e7e(void)
{
    return G_060A49AC == 2;
}

/* ROM 0x06030E88 */
// @func 0x06030E88 DECOMPILED
void FUN_06030e88(void)
{
    FUN_06030f88();
    G_060A49AC = 3;
}

/* ROM 0x06030E98 */
// @func 0x06030E98 MATCHING
s32 FUN_06030e98(void)
{
    return G_060A49AC == 0;
}

/* ROM 0x06030EA2 */
// @func 0x06030EA2 DECOMPILED
void FUN_06030ea2(void)
{
    G_060A49A0 = G_060A48E4.x;
    G_060A49A2 = G_060A48E4.y;
    G_060A49A4 = G_060A48E0.x;
    G_060A49A6 = G_060A48E0.y;
    G_060A49A8 = G_060A48E8.x;
    G_060A49AA = G_060A48E8.y;
    G_060A499E = 2;
    G_060A499C = 0;
}

/* ROM 0x06030EDA */
// @func 0x06030EDA DECOMPILED
s32 FUN_06030eda(void)
{
    if (G_060A48E4.x - G_060A49A0 >= 160) {
        return 1;
    }

    G_060A499C = (s16)(G_060A499C + G_060A499E);
    G_060A49A0 = (s16)(G_060A49A0 - G_060A499C);
    G_060A49A4 = (s16)(G_060A49A4 - G_060A499C);
    G_060A49A8 = (s16)(G_060A49A8 + G_060A499C);

    CALL_06030744(G_060A49A0, G_060A49A2);
    CALL_060307AA(G_060A49A4, G_060A49A6);
    CALL_060308A6(G_060A49A8, G_060A49AA);

    return 0;
}

/* ROM 0x06030F88 */
// @func 0x06030F88 DECOMPILED
void FUN_06030f88(void)
{
    G_060A49A0 = (s16)(G_060A48E4.x - 160);
    G_060A49A2 = G_060A48E4.y;
    G_060A49A4 = (s16)(G_060A48E0.x - 160);
    G_060A49A6 = G_060A48E0.y;
    G_060A49A8 = (s16)(G_060A48E8.x + 160);
    G_060A49AA = G_060A48E8.y;
}

/* ROM 0x06030FBE */
// @func 0x06030FBE DECOMPILED
s32 FUN_06030fbe(void)
{
    s32 ret;

    if (G_060A49A0 >= G_060A48E4.x) {
        ret = 1;
    } else {
        G_060A499C = (s16)(G_060A499C - G_060A499E);
        if (G_060A499C <= 0) {
            G_060A499C = 1;
        }
        ret = 0;
        G_060A49A0 = (s16)(G_060A49A0 + G_060A499C);
        G_060A49A4 = (s16)(G_060A49A4 + G_060A499C);
        G_060A49A8 = (s16)(G_060A49A8 - G_060A499C);
    }

    CALL_06030744(G_060A49A0, G_060A49A2);
    CALL_060307AA(G_060A49A4, G_060A49A6);
    CALL_060308A6(G_060A49A8, G_060A49AA);

    return ret;
}

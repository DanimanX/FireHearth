/* Translation unit tu_060194b0 (0x060194B0..0x06019624, 372 bytes)
 *
 * Pad input update/masking, pad state clear, and 32-byte VRAM/palette block
 * copy (includes unlisted helper FUN_0601958a at 0x0601958A).
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060194b0 (206B): PARTIAL (85% of 102 insns; SHC folds constant
 *     addresses 0x060A4816 = 0x060A4818 - 2 and 0x060BFC4A + {7,17,27};
 *     case 2 shares clear_pad with case 1 to preserve 2-mod-4 alignment).
 *   - FUN_0601957e (12B): CLOSE (100% of 6 insns).
 *   - FUN_0601959e (82B): PARTIAL (87% of 41 insns; 2x-unrolled 16-word
 *     copy loop is byte-identical to retail).
 */
#include "sh2.h"

extern void FUN_0600613c(void);
extern void FUN_06007ba2(void);

#define CALL_0600613C ((s32 (*)(void))(void *)FUN_0600613c)
#define CALL_06007BA2 ((u16 *(*)(s32))(void *)FUN_06007ba2)

#define G_060A4854 (*(s16 *)0x060A4854)
#define G_060A4818 (*(u16 *)0x060A4818)
#define G_060A4816 (*(u16 *)0x060A4816)
#define G_060A4928 (*(u32 *)0x060A4928)
#define G_060A13D2 (*(u16 *)0x060A13D2)
#define G_060A13D0 (*(u16 *)0x060A13D0)
#define G_0609AB09 (*(s8 *)0x0609AB09)
#define G_060BFC4A ((s8 *)0x060BFC4A)
#define G_060BFC30 (*(s8 *)0x060BFC30)
#define G_0609AAA4 ((u8 *)0x0609AAA4)
#define G_0605A6E6 ((s8 *)0x0605A6E6)

/* ROM 0x060194B0 */
// @func 0x060194B0 DECOMPILED
void FUN_060194b0(void)
{
    s16 ovr;
    s8 *tbl;

    if (CALL_0600613C() == 0 && G_060A4854 >= 0) {
        return;
    }

    ovr = G_060A4854;
    if (ovr != 0) {
        G_060A4818 = (u16)ovr ^ G_060A4816;
        G_060A4816 = (u16)G_060A4854;
    } else if (G_060A4928 == 0) {
        G_060A4818 = G_060A13D2;
        G_060A4816 = G_060A13D0;

        if (G_0609AB09 != 0) {
            tbl = G_060BFC4A;
            switch (G_060BFC30) {
            case 0:
                switch (tbl[7]) {
                case 0:
                    G_060A4818 &= 0x0F;
                    G_060A4816 &= 0x0F;
                    break;
                case 1:
                case 2:
                    G_060A4816 = 0;
                    G_060A4818 = 0;
                    break;
                }
                break;
            case 1:
                switch (tbl[17]) {
                case 0:
                    G_060A4818 &= 0x0F;
                    G_060A4816 &= 0x0F;
                    break;
                case 1:
                case 2:
                clear_pad:
                    G_060A4816 = 0;
                    G_060A4818 = 0;
                    break;
                }
                break;
            case 2:
                switch (tbl[27]) {
                case 0:
                case 1:
                    goto clear_pad;
                case 2:
                    G_060A4818 &= 0x0F;
                    G_060A4816 &= 0x0F;
                    break;
                }
                break;
            }
        }
    }
}

/* ROM 0x0601957E */
// @func 0x0601957E DECOMPILED
void FUN_0601957e(void)
{
    G_060A4816 = 0;
    G_060A4818 = 0;
}

/* ROM 0x0601958A (unlisted in symbols.txt) */
u32 FUN_0601958a(s32 index)
{
    return *(u32 *)(G_0609AAA4 + (s8)(index * 36));
}

/* ROM 0x0601959E */
// @func 0x0601959E DECOMPILED
void FUN_0601959e(s32 index)
{
    u16 *src = *(u16 **)(G_0609AAA4 + (s8)(index * 36));
    u16 *dst = CALL_06007BA2(G_0605A6E6[(s8)(index * 6)] * 16);
    s32 i;

    for (i = 0; i < 16; i++) {
        *dst++ = *src++;
    }
}

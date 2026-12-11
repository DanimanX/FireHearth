/* ROM 0x060AD1C8 */
// @func 0x060AD1C8 DECOMPILED
#include "sh2.h"

/* Configures VDP2 color calculation enable bits in the CCCTL shadow register
 * (0x060C3534) and color calculation ratios in the sprite (0x060C3546..0x060C354C)
 * and scroll/RBG0 (0x060C354E..0x060C3552) shadow registers for the surface
 * bitmask in `surfaces`, marking the corresponding VDP2 dirty bits at 0x060C3568.
 * If `rate` < 32, enables color calculation and sets the ratio; otherwise
 * disables color calculation for the selected surfaces. */
typedef struct {
    u32 bit31 : 1;
    u32 pad0  : 2;
    u32 bit28 : 1;
    u32 bit27 : 1;
    u32 pad1  : 27;
} Reg060C3568;

typedef struct {
    u16 w0;
    u16 w2;
    u16 w4;
    u16 w6;
    u16 w8;
    u16 w10;
    u16 ccctl;
    u16 w14;
} Vdp2ShadowRegs;

void FUN_060ad1c8(u32 surfaces, u8 rate)
{
    volatile Vdp2ShadowRegs *vdp2;
    volatile u16 *ccr_sp;
    volatile u16 *ccr_nbg;
    volatile Reg060C3568 *dirty;

    vdp2 = (volatile Vdp2ShadowRegs *)0x060C3528;
    ccr_sp = (volatile u16 *)0x060C3546;
    ccr_nbg = (volatile u16 *)0x060C354E;
    dirty = (volatile Reg060C3568 *)0x060C3568;

    dirty->bit31 = 1;
    vdp2->ccctl = (u16)(vdp2->ccctl & 0xFDFFU);
    dirty->bit31 = 1;
    vdp2->ccctl = (u16)(vdp2->ccctl & 0xFEFFU);

    if (surfaces & 0x0100UL) {
        if (rate < 32) {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)((vdp2->ccctl & 0xFFBFU) | 0x0040U);
            dirty->bit28 = 1;
            ccr_sp[0] = (u16)((ccr_sp[0] & 0xFF00U) | (u16)rate);
        } else {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)(vdp2->ccctl & 0xFFBFU);
        }
    }

    if (surfaces & 0x0200UL) {
        if (rate < 32) {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)((vdp2->ccctl & 0xFFBFU) | 0x0040U);
            dirty->bit28 = 1;
            ccr_sp[0] = (u16)((ccr_sp[0] & 0x00FFU) | ((u16)rate << 8));
        } else {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)(vdp2->ccctl & 0xFFBFU);
        }
    }

    if (surfaces & 0x0400UL) {
        if (rate < 32) {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)((vdp2->ccctl & 0xFFBFU) | 0x0040U);
            dirty->bit28 = 1;
            ccr_sp[1] = (u16)((ccr_sp[1] & 0xFF00U) | (u16)rate);
        } else {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)(vdp2->ccctl & 0xFFBFU);
        }
    }

    if (surfaces & 0x0800UL) {
        if (rate < 32) {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)((vdp2->ccctl & 0xFFBFU) | 0x0040U);
            dirty->bit28 = 1;
            ccr_sp[1] = (u16)((ccr_sp[1] & 0x00FFU) | ((u16)rate << 8));
        } else {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)(vdp2->ccctl & 0xFFBFU);
        }
    }

    if (surfaces & 0x1000UL) {
        if (rate < 32) {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)((vdp2->ccctl & 0xFFBFU) | 0x0040U);
            dirty->bit28 = 1;
            ccr_sp[2] = (u16)((ccr_sp[2] & 0xFF00U) | (u16)rate);
        } else {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)(vdp2->ccctl & 0xFFBFU);
        }
    }

    if (surfaces & 0x2000UL) {
        if (rate < 32) {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)((vdp2->ccctl & 0xFFBFU) | 0x0040U);
            dirty->bit28 = 1;
            ccr_sp[2] = (u16)((ccr_sp[2] & 0x00FFU) | ((u16)rate << 8));
        } else {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)(vdp2->ccctl & 0xFFBFU);
        }
    }

    if (surfaces & 0x4000UL) {
        if (rate < 32) {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)((vdp2->ccctl & 0xFFBFU) | 0x0040U);
            dirty->bit28 = 1;
            ccr_sp[3] = (u16)((ccr_sp[3] & 0xFF00U) | (u16)rate);
        } else {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)(vdp2->ccctl & 0xFFBFU);
        }
    }

    if (surfaces & 0x8000UL) {
        if (rate < 32) {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)((vdp2->ccctl & 0xFFBFU) | 0x0040U);
            dirty->bit28 = 1;
            ccr_sp[3] = (u16)((ccr_sp[3] & 0x00FFU) | ((u16)rate << 8));
        } else {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)(vdp2->ccctl & 0xFFBFU);
        }
    }

    if ((surfaces & 0x0004UL) || (surfaces & 0x0002UL)) {
        if (rate < 32) {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)((vdp2->ccctl & 0xFFFEU) | 0x0001U);
            dirty->bit27 = 1;
            ccr_nbg[0] = (u16)((ccr_nbg[0] & 0xFF00U) | (u16)rate);
        } else {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)(vdp2->ccctl & 0xFFFEU);
        }
    }

    if ((surfaces & 0x0008UL) || (surfaces & 0x0080UL)) {
        if (rate < 32) {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)((vdp2->ccctl & 0xFFFDU) | 0x0002U);
            dirty->bit27 = 1;
            ccr_nbg[0] = (u16)((ccr_nbg[0] & 0x00FFU) | ((u16)rate << 8));
        } else {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)(vdp2->ccctl & 0xFFFDU);
        }
    }

    if (surfaces & 0x0010UL) {
        if (rate < 32) {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)((vdp2->ccctl & 0xFFFBU) | 0x0004U);
            dirty->bit27 = 1;
            ccr_nbg[1] = (u16)((ccr_nbg[1] & 0xFF00U) | (u16)rate);
        } else {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)(vdp2->ccctl & 0xFFFBU);
        }
    }

    if (surfaces & 0x0020UL) {
        if (rate < 32) {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)((vdp2->ccctl & 0xFFF7U) | 0x0008U);
            dirty->bit27 = 1;
            ccr_nbg[1] = (u16)((ccr_nbg[1] & 0x00FFU) | ((u16)rate << 8));
        } else {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)(vdp2->ccctl & 0xFFF7U);
        }
    }

    if (surfaces & 0x0001UL) {
        if (rate < 32) {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)((vdp2->ccctl & 0xFFEFU) | 0x0010U);
            dirty->bit27 = 1;
            ccr_nbg[2] = (u16)rate;
        } else {
            dirty->bit31 = 1;
            vdp2->ccctl = (u16)(vdp2->ccctl & 0xFFEFU);
        }
    }
}

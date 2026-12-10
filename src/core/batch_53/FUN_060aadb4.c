/* ROM 0x060AADB4 */
// @func 0x060AADB4 DECOMPILED
#include "sh2.h"

extern s32 FUN_060ad176(void);

void FUN_060aadb4(u8 *cfg)
{
    u32 *coeff_addr;
    u16 *ramcontrl;
    u16 *k_contrl;
    s32 *coeff_off;
    u8 count;
    u8 first_bank;
    u16 val;

    coeff_addr = (u32 *)0x060C34E8;
    ramcontrl = (u16 *)0x060C263A; /* 0x060C262C + 14 */
    k_contrl = (u16 *)0x060C26E2;  /* 0x060C26DC + 6 */
    coeff_off = (s32 *)0x060C34F0;

    coeff_addr[0] = 0;
    coeff_addr[1] = 0;

    coeff_off[0] = *(s32 *)(cfg + 0);
    coeff_off[1] = *(s32 *)(cfg + 4);

    *ramcontrl &= 0x7FFFU;

    if (cfg[8] == 1) {
        *ramcontrl |= 0x0100U;
    } else {
        *ramcontrl &= 0xFEFFU;
    }

    if (cfg[9] == 1) {
        *ramcontrl |= 0x0200U;
    } else {
        *ramcontrl &= 0xFDFFU;
    }

    count = 0;
    first_bank = 0;

    /* Bank A0 */
    if (cfg[10] < 4) {
        *ramcontrl = (u16)((*ramcontrl & 0xFFFCU) | (u16)cfg[10]);
        if (cfg[10] == 1) {
            if (coeff_off[0] != 0) {
                *ramcontrl &= 0xFFFCU;
            } else {
                first_bank = 1;
            }
            *k_contrl &= 0xFF00U;
            coeff_addr[0] = (u32)coeff_off[0] + 0x25E00000U;
            count = 1;
        }
    } else if (cfg[10] == 4) {
        *k_contrl &= 0x00FFU;
        coeff_addr[1] = (u32)coeff_off[1] + 0x25E00000U;
    }

    /* Bank A1 */
    if (cfg[11] < 4) {
        *ramcontrl = (u16)((*ramcontrl & 0xFFF3U) | ((u16)cfg[11] << 2));
        if (cfg[11] == 1) {
            if (count == 0) {
                if (coeff_off[0] != 0) {
                    *ramcontrl &= 0xFFF3U;
                } else {
                    first_bank = 2;
                }
                *k_contrl &= 0xFF00U;
                *k_contrl |= 0x0001U;
                coeff_addr[0] = (u32)coeff_off[0] + 0x25E20000U;
                count = 1;
            } else {
                if (coeff_off[1] != 0) {
                    *ramcontrl &= 0xFFF3U;
                }
                *k_contrl &= 0x00FFU;
                *k_contrl |= 0x0100U;
                coeff_addr[1] = (u32)coeff_off[1] + 0x25E20000U;
                count++;
            }
        }
    } else if (cfg[11] == 4) {
        *k_contrl &= 0x00FFU;
        *k_contrl |= 0x0100U;
        coeff_addr[1] = (u32)coeff_off[1] + 0x25E20000U;
    }

    /* Bank B0 */
    if (cfg[12] < 4) {
        *ramcontrl = (u16)((*ramcontrl & 0xFFCFU) | ((u16)cfg[12] << 4));
        if (cfg[12] == 1) {
            if (count == 0) {
                if (coeff_off[0] != 0) {
                    *ramcontrl &= 0xFFCFU;
                } else {
                    first_bank = 3;
                }
                *k_contrl &= 0xFF00U;
                *k_contrl |= 0x0002U;
                coeff_addr[0] = (u32)coeff_off[0] + 0x25E40000U;
                count = 1;
            } else {
                if (coeff_off[1] != 0) {
                    *ramcontrl &= 0xFFCFU;
                }
                *k_contrl &= 0x00FFU;
                *k_contrl |= 0x0200U;
                count++;
                coeff_addr[1] = (u32)coeff_off[1] + 0x25E40000U;
            }
        }
    } else if (cfg[12] == 4) {
        if (coeff_off[1] != 0) {
            *k_contrl &= 0x00FFU;
            *k_contrl |= 0x0200U;
            coeff_addr[1] = (u32)coeff_off[1] + 0x25E40000U;
        }
    }

    /* Bank B1 */
    if (cfg[13] < 4) {
        *ramcontrl = (u16)((*ramcontrl & 0xFF3FU) | ((u16)cfg[13] << 6));
        if (cfg[13] == 1) {
            if (count == 0) {
                if (coeff_off[0] != 0) {
                    *ramcontrl &= 0xFF3FU;
                } else {
                    first_bank = 4;
                }
                *k_contrl &= 0xFF00U;
                *k_contrl |= 0x0003U;
                coeff_addr[0] = (u32)coeff_off[0] + 0x25E60000U;
            } else {
                if (coeff_off[1] != 0) {
                    *ramcontrl &= 0xFF3FU;
                }
                *k_contrl &= 0x00FFU;
                *k_contrl |= 0x0300U;
                coeff_addr[1] = (u32)coeff_off[1] + 0x25E60000U;
            }
        }
    } else if (cfg[13] == 4) {
        if (coeff_off[1] != 0) {
            *k_contrl &= 0x00FFU;
            *k_contrl |= 0x0300U;
            coeff_addr[1] = (u32)coeff_off[1] + 0x25E60000U;
        }
    }

    if (coeff_addr[1] != 0) {
        return;
    }

    if (cfg[14] == 1 && coeff_addr[0] == 0 && FUN_060ad176() == 1) {
        *ramcontrl |= 0x8000U;
        coeff_addr[0] = 0x25F00800U;
        return;
    }

    if (coeff_addr[0] != 0 && *(u8 *)0x060C34FD != 0) {
        if (coeff_off[1] == 0) {
            coeff_off[1] = coeff_off[0] + 1024;
        }
        if (coeff_off[0] == 0) {
            coeff_off[0] = -1;
        }
        coeff_addr[1] = (u32)coeff_off[1] + coeff_addr[0];
        val = *k_contrl;
        *k_contrl = (u16)((val & 0x00FFU) | (val << 8));
        switch (first_bank) {
        case 1:
            *ramcontrl &= 0xFFFCU;
            break;
        case 2:
            *ramcontrl &= 0xFFF3U;
            break;
        case 3:
            *ramcontrl &= 0xFFCFU;
            break;
        case 4:
            *ramcontrl &= 0xFF3FU;
            break;
        default:
            break;
        }
        return;
    }

    if (coeff_addr[0] == 0) {
        if (coeff_off[0] != 0 && *(u8 *)0x060C34FC != 0) {
            *k_contrl &= 0xFF00U;
            *k_contrl |= (u16)(coeff_off[0] / 0x20000);
            coeff_addr[0] = (u32)coeff_off[0] + 0x25E00000U;
        }
        if (coeff_off[1] != 0 && *(u8 *)0x060C34FD != 0) {
            *k_contrl &= 0x00FFU;
            *k_contrl |= (u16)((u16)(coeff_off[1] / 0x20000) << 8);
            coeff_addr[1] = (u32)coeff_off[1] + 0x25E00000U;
        }
    }
}

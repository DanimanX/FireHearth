/* ROM 0x060AABDC */
// @func 0x060AABDC DECOMPILED
#include "sh2.h"

typedef void (*sys_chgsysck_fn)(u32);

void FUN_060aabdc(u8 interlace, u8 vres, u8 hres)
{
    volatile u16 *disp_x;
    volatile u16 *disp_y;
    volatile u16 *tvmd;
    sys_chgsysck_fn *chgsysck;
    u32 cur_clk;

    disp_x = (volatile u16 *)0x060C54DA;
    disp_y = (volatile u16 *)0x060C54DC;
    tvmd = (volatile u16 *)0x060C262C;
    chgsysck = (sys_chgsysck_fn *)0x06000320;
    cur_clk = *(volatile u32 *)0x06000324;

    *tvmd = (u16)(*tvmd & 0xFFCF);
    switch (vres) {
    case 0:
        *disp_y = 224;
        break;
    case 1:
        *disp_y = 240;
        *tvmd = (u16)(*tvmd | 0x0010);
        break;
    case 2:
        *disp_y = 256;
        *tvmd = (u16)(*tvmd | 0x0020);
        break;
    default:
        break;
    }

    *tvmd = (u16)(*tvmd & 0xFF3F);
    switch (interlace) {
    case 0:
        break;
    case 2:
        *tvmd = (u16)(*tvmd | 0x0080);
        break;
    case 3:
        *disp_y = (u16)(*disp_y + *disp_y);
        *tvmd = (u16)(*tvmd | 0x00C0);
        break;
    default:
        break;
    }

    *tvmd = (u16)(*tvmd & 0xFFF0);
    switch (hres) {
    case 0:
        if (cur_clk != 0) {
            (*chgsysck)(0);
        }
        *disp_x = 320;
        break;
    case 1:
        if (cur_clk != 1) {
            (*chgsysck)(1);
        }
        *disp_x = 352;
        *tvmd = (u16)(*tvmd | 1);
        break;
    case 2:
        if (cur_clk != 0) {
            (*chgsysck)(0);
        }
        *disp_x = 640;
        *tvmd = (u16)(*tvmd | 2);
        break;
    case 3:
        if (cur_clk != 1) {
            (*chgsysck)(1);
        }
        *disp_x = 704;
        *tvmd = (u16)(*tvmd | 3);
        break;
    case 4:
        if (cur_clk != 0) {
            (*chgsysck)(0);
        }
        *disp_x = 320;
        *disp_y = 480;
        *tvmd = (u16)(*tvmd | 4);
        break;
    case 5:
        if (cur_clk != 1) {
            (*chgsysck)(1);
        }
        *disp_x = 352;
        *disp_y = 480;
        *tvmd = (u16)(*tvmd | 5);
        break;
    case 6:
        if (cur_clk != 0) {
            (*chgsysck)(0);
        }
        *disp_x = 640;
        *disp_y = 480;
        *tvmd = (u16)(*tvmd | 6);
        break;
    case 7:
        if (cur_clk != 1) {
            (*chgsysck)(1);
        }
        *disp_x = 704;
        *disp_y = 480;
        *tvmd = (u16)(*tvmd | 7);
        break;
    default:
        break;
    }

    if (*(volatile u16 *)0x060C54D8 == 0) {
        *(volatile u16 *)0x060C54D8 = 1;
    }
}

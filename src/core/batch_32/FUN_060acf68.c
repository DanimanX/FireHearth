/* ROM 0x060ACF68 */
// @func 0x060ACF68 DECOMPILED
#include "sh2.h"

#define BASE_A ((volatile u16 *)0x060C3540)
#define BASE_B ((volatile u16 *)0x060C3538)

u8 FUN_060acf68(u32 channel)
{
    switch (channel) {
    case 0x0100:
        return (u8)(BASE_B[0] & 7);
    case 0x0200:
        return (u8)((BASE_B[0] & 0x0700) >> 8);
    case 0x0400:
        return (u8)(BASE_B[1] & 7);
    case 0x0800:
        return (u8)((BASE_B[1] & 0x0700) >> 8);
    case 0x1000:
        return (u8)(BASE_B[2] & 7);
    case 0x2000:
        return (u8)((BASE_B[2] & 0x0700) >> 8);
    case 0x4000:
        return (u8)(BASE_B[3] & 7);
    case 0x8000:
        return (u8)((BASE_B[3] & 0x0700) >> 8);
    case 2:
    case 4:
        return (u8)(BASE_A[0] & 7);
    case 8:
    case 0x0080:
        return (u8)((BASE_A[0] & 0x0700) >> 8);
    case 16:
        return (u8)(BASE_A[1] & 7);
    case 32:
        return (u8)((BASE_A[1] & 0x0700) >> 8);
    case 1:
        return (u8)(BASE_A[2] & 7);
    }
}

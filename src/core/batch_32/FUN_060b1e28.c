/* ROM 0x060B1E28 */
// @func 0x060B1E28 DECOMPILED
#include "sh2.h"

static const u32 ATAN_TBL_060B1F08[92] = {
    0x00000000u, 0x00394A3Au, 0x00000477u, 0x0039414Bu,
    0x000008F0u, 0x00392F70u, 0x00000D6Au, 0x003914ADu,
    0x000011E6u, 0x0038F10Cu, 0x00001665u, 0x0038C498u,
    0x00001AE8u, 0x00388F5Fu, 0x00001F6Eu, 0x00385170u,
    0x000023FAu, 0x00380AE0u, 0x0000288Bu, 0x0037BBC4u,
    0x00002D23u, 0x00376435u, 0x000031C2u, 0x0037044Fu,
    0x0000366Au, 0x00369C2Fu, 0x00003B1Au, 0x00362BF6u,
    0x00003FD3u, 0x0035B3C7u, 0x00004498u, 0x003533C7u,
    0x00004968u, 0x0034AC1Eu, 0x00004E44u, 0x00341CF7u,
    0x0000532Du, 0x0033867Eu, 0x00005825u, 0x0032E8E2u,
    0x00005D2Du, 0x00324454u, 0x00006244u, 0x00319908u,
    0x0000676Eu, 0x0030E733u, 0x00006CAAu, 0x00302F0Cu,
    0x000071FAu, 0x002F70CDu, 0x0000775Fu, 0x002EACB2u,
    0x00007CDCu, 0x002DE2F7u, 0x00008270u, 0x002D13DBu,
    0x0000881Eu, 0x002C3F9Fu, 0x00008DE7u, 0x002B6686u,
    0x000093CDu, 0x002A88D2u, 0x000099D2u, 0x0029A6C9u,
    0x00009FF7u, 0x0028C0B2u, 0x0000A63Fu, 0x0027D6D3u,
    0x0000ACACu, 0x0026E978u, 0x0000B340u, 0x0025F8E8u,
    0x0000B9FEu, 0x0025056Fu, 0x0000C0E8u, 0x00240F5Au,
    0x0000C802u, 0x002316F5u, 0x0000CF4Eu, 0x00221C8Du,
    0x0000D6CFu, 0x00212071u, 0x0000DE89u, 0x002022EEu,
    0x0000E680u, 0x001F2455u, 0x0000EEB9u, 0x001E24F5u,
    0x0000F737u, 0x001D251Du, 0x00010000u, 0x001C251Du
};

#define HIGH_WORK_RAM ATAN_TBL_060B1F08
#define MASK_0x7FFF0000 ((u32)0x7FFF0000)
#define SCRATCH_ADDR ((u32 *)0xFFFFFF00)
#define BIOS_ONE ((u32)0x00010000)
#define CONST_0x00B40000 ((u32)0x00B40000)
#define CONST_0xFF4C0000 ((u32)0xFF4C0000)

/* Binary search in HIGH_WORK_RAM table, then fixed-point multiply and scale result. */
s32 FUN_060b1e28(s32 arg_r4, s32 arg_r5)
{
    s32 abs_r5;
    s32 abs_r4;
    s32 table_base;
    s32 threshold;
    s32 lo;
    s32 hi;
    s32 mid;
    s32 table_val;
    s32 diff;
    s32 product;
    s32 result;
    s32 i;

    abs_r5 = arg_r5;
    if (abs_r5 < 0)
        abs_r5 = -abs_r5;

    abs_r4 = arg_r4;
    if (abs_r4 < 0)
        abs_r4 = -abs_r4;

    if (abs_r5 < 65) {
        threshold = MASK_0x7FFF0000;
    } else {
        *(u32 *)SCRATCH_ADDR = (u32)abs_r5;
        *(u32 *)(SCRATCH_ADDR + 16) = (s16)(abs_r4 >> 16);
        *(u32 *)(SCRATCH_ADDR + 20) = abs_r4 << 16;
        threshold = *(u32 *)(SCRATCH_ADDR + 20);
    }

    lo = 0;
    hi = 45;

    while (1) {
        mid = lo + hi;
        mid >>= 1;

        table_val = (s32)HIGH_WORK_RAM[mid * 2];

        if (threshold > table_val) {
            lo = mid;
        } else {
            hi = mid;
            if (threshold >= (s32)HIGH_WORK_RAM[(mid + 1) * 2]) {
                lo = mid + 1;
            } else {
                break;
            }
        }

        if (hi <= lo)
            break;
        hi = lo;
    }

    diff = threshold - (s32)HIGH_WORK_RAM[mid * 2];
    product = diff * (s32)HIGH_WORK_RAM[mid * 2 + 1];

    result = BIOS_ONE;
    if (product > (s32)BIOS_ONE)
        result = BIOS_ONE;

    result += (mid << 16);
    if (abs_r4 < 0)
        result = -result;

    if (abs_r5 < 0) {
        if (abs_r4 < 0) {
            result = CONST_0xFF4C0000 - result;
        } else {
            result = CONST_0x00B40000 - result;
        }
    }

    return result;
}

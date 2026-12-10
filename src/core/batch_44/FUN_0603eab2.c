/* ROM 0x0603EAB2 */
// @func 0x0603EAB2 DECOMPILED
#include "sh2.h"

extern u32       FUN_060304a2(void);
extern u32       FUN_0603049c(void);
extern const u8 *FUN_06031654(u16 slot);
extern s32       FUN_06031220(const u8 *filename, const u8 *comment, u32 data_ptr, u32 data_size, u8 mode);
extern void      FUN_06031462(const u8 *filename);
extern void      FUN_0602c84c(s32 a, s32 b, s32 c);

#define G_060A4D00 (*(volatile s16 *)0x060A4D00)
#define G_0607442E (*(volatile u16 *)0x0607442E)
#define G_060A49FC ((volatile s8 *)0x060A49FC)
#define G_060A4A5F ((volatile s8 *)0x060A4A5F)
#define G_RTC_PTR  (*(volatile u8 * volatile *)0x060C0C80)
#define G_060BFBCC (*(volatile s16 *)0x060BFBCC)
#define G_060BFBB4 (*(volatile s32 *)0x060BFBB4)
#define G_060A4D1D (*(volatile u8  *)0x060A4D1D)

void FUN_0603eab2(void)
{
    u8 comment[12];
    u8 dt[5];
    volatile u8 *rtc;
    s8 entry;
    u16 slot;
    u8 b6;
    u8 b5;
    u8 b;
    s16 stage;
    u32 data_size;
    u32 data_ptr;
    const u8 *fname;

    entry = G_060A49FC[(s32)G_060A4D00 + (s32)G_0607442E];
    if (entry == -1) {
        for (slot = 0; slot < 99; slot++) {
            if (G_060A4A5F[(u32)slot << 1] != 1) {
                break;
            }
        }
    } else {
        slot = (u16)(s16)entry;
    }

    rtc = G_RTC_PTR;
    b6 = rtc[6];
    b5 = rtc[5];
    dt[0] = (u8)((((u32)(b6 >> 4)) * 232U) + (((u32)(b6 & 0x0FU)) * 100U)
                 + (((u32)(b5 >> 4)) * 10U) + (u32)(b5 & 0x0FU) + 68U);
    dt[1] = (u8)(rtc[4] & 0x0FU);
    b = rtc[3];
    dt[2] = (u8)(((b >> 4) * 10) + (b & 0x0FU));
    b = rtc[2];
    dt[3] = (u8)(((b >> 4) * 10) + (b & 0x0FU));
    b = rtc[1];
    dt[4] = (u8)(((b >> 4) * 10) + (b & 0x0FU));

    if (dt[3] > 10) {
        comment[0] = (u8)(((s32)dt[3] / 10) + '0');
        comment[1] = (u8)(((s32)dt[3] % 10) + '0');
    } else {
        comment[0] = (u8)(((s32)dt[3] % 10) + '0');
        comment[1] = ':';
    }
    comment[2] = (u8)(((s32)dt[4] / 10) + '0');
    comment[3] = (u8)(((s32)dt[4] % 10) + '0');

    stage = G_060BFBCC;
    comment[4] = (u8)((stage / 2) + 'A');
    comment[5] = (u8)(((s32)dt[1] / 10) + '0');
    comment[6] = (u8)(((s32)dt[1] % 10) + '0');
    if (stage & 1) {
        comment[7] = '/';
    } else {
        comment[7] = '-';
    }
    comment[8] = (u8)(((s32)dt[2] / 10) + '0');
    comment[9] = (u8)(((s32)dt[2] % 10) + '0');
    comment[10] = 0;

    G_060BFBB4 = (s32)G_060BFBCC;
    data_size = FUN_060304a2();
    data_size -= FUN_0603049c();
    data_ptr = FUN_0603049c();

    fname = FUN_06031654(slot);
    if (FUN_06031220(fname, comment, data_ptr, data_size, 1) < 0) {
        FUN_06031462(FUN_06031654(slot));
        FUN_06031220(FUN_06031654(slot), comment, data_ptr, data_size, 0);
    }

    FUN_0602c84c(0, 3, 0);
    FUN_0602c84c(0, 5, 1);
    G_060A4D1D = 0;
}

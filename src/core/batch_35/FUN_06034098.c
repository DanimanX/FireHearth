/* ROM 0x06034098 */
// @func 0x06034098 DECOMPILED
#include "sh2.h"

extern void FUN_060afb14(s32 arg0);
extern void FUN_060b0514(s32 a0, s32 a1, s32 a2, u32 a3, s32 char_no, s16 *xy, u32 a6);
extern void FUN_060afbd8(void);
extern void FUN_060aeb48(void);

#define G_06074430 (*(volatile u16 *)0x06074430)
#define G_0607AF8C (*(volatile u8  *)0x0607AF8C)
#define G_060A6CE8 ((volatile u32  *)0x060A6CE8)
#define G_060A49C0 (*(volatile s16 *)0x060A49C0)
#define G_060A49EC (*(volatile s16 *)0x060A49EC)

/* Draws three sprite command entries for the sound test screen between
 * SPR_2OpenCommand/CloseCommand and SCL_DisplayFrame, logging trace markers
 * to the debug ring buffer at 0x060A6CE8. */
void FUN_06034098(void)
{
    s16 xy[2];

    G_06074430 = 1464;
    G_060A6CE8[G_0607AF8C++] = 0x000205B8u;
    G_060A6CE8[G_0607AF8C++] = 0x000205B9u;

    FUN_060afb14(0);

    xy[0] = 0;
    xy[1] = 0;
    FUN_060b0514(959, 0, 160, 0xFFFFu, 0, xy, 0xFFFFu);

    xy[0] = 80;
    xy[1] = 80;
    FUN_060b0514(959, 0, 160, 0xFFFFu, (s32)G_060A49C0 + 36, xy, 0xFFFFu);

    xy[0] = 80;
    xy[1] = 112;
    FUN_060b0514(959, 0, 160, 0xFFFFu, (s32)G_060A49C0 + (s32)G_060A49EC + 37, xy, 0xFFFFu);

    FUN_060afbd8();
    FUN_060aeb48();

    G_06074430 = 1484;
    G_060A6CE8[G_0607AF8C++] = 0x000205CCu;
}

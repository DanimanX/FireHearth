/* ROM 0x0600EA06 */
// @func 0x0600EA06 DECOMPILED
#include "sh2.h"

#define G_060BFBCC (*(volatile s16 *)0x060BFBCCu)
#define G_060A4836 (*(volatile s16 *)0x060A4836u)
#define G_060BFC30 (*(volatile u8  *)0x060BFC30u)

extern u8 *FUN_06007ccc(u32 callback, s32 arg1);
extern void FUN_0600b07c(u8 *dst, s32 a1, s32 a2, s32 a3, u32 a4);
extern void FUN_06019624(s32 idx);
extern void FUN_0601d1c6(s32 idx);
extern void FUN_06017054(s32 arg0);
extern void FUN_060190e0(void);

/* Spawns and initializes three entity objects (slots 0..2) and refreshes state. */
void FUN_0600ea06(void)
{
    s32 i;
    u8 *obj;
    u8 *entry;
    u8 saved;

    obj = (u8 *)0;
    for (i = 0; i < 3; i++) {
        switch (i) {
        case 0:
            obj = FUN_06007ccc(0x06015998u, 0);
            FUN_0600b07c(obj + 20, 1, 0, 0, 0x0605A6F6u);
            break;
        case 1:
        case 2:
            obj = FUN_06007ccc(0x06018824u, 0);
            FUN_0600b07c(obj + 20, 256, 0, 0, 0u);
            FUN_06019624(i);
            if (G_060BFBCC == 1) {
                FUN_0600b07c(obj + 20, 256, 0, 0, 0u);
                *(volatile u16 *)(obj + 0x80) |= 1u;
                *(volatile u16 *)(obj + 0x80) |= 4u;
            }
            break;
        default:
            break;
        }

        obj[0xA2] = 32u;
        obj[0xA3] = 32u;
        obj[0xA4] = 0u;
        obj[0x98] = (u8)0xF8u;
        *(volatile u32 *)(obj + 0xC8) = 0x0600AE74u;
        *(volatile u32 *)(obj + 0xC4) = 0x0601B758u;
        *(volatile u32 *)(obj + 64) = *(volatile u32 *)(0x0605A6B8u + (u32)i * 4u);

        entry = (u8 *)(0x0609AA90u + (s32)(s8)(i * 36));
        *(volatile u32 *)(obj + 68) = *(volatile u32 *)(entry + 8);
        *(volatile s16 *)(obj + 0x84) = (s16)(*(volatile s16 *)(0x0605A6E4u + (s32)(s8)(i * 6)) + G_060A4836);
        *(volatile u32 *)(obj + 0xBC) = *(volatile u32 *)(entry + 16);
        obj[0x87] = 0u;
        obj[0x86] = 0u;
        *(volatile s16 *)(obj + 20) = (s16)i;
        *(volatile s16 *)(obj + 22) = (s16)i;
        obj[0xFA] = (u8)i;
        obj[0xFB] = (u8)i;

        *(volatile u32 *)(0x060A481Cu + (u32)i * 4u) = (u32)obj;
        *(volatile u32 *)(0x060A4828u + (u32)i * 4u) = (u32)obj;
        FUN_0601d1c6(i);
    }

    FUN_06017054(0);
    saved = G_060BFC30;
    G_060BFC30 = 0u;
    FUN_060190e0();
    G_060BFC30 = saved;
    FUN_060190e0();
}

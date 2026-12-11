/* Translation unit tu_06052f70 (0x06052F70..0x060542C4) */
#include "sh2.h"

extern u8 *FUN_06007f60(void);
extern void FUN_0600affc(u8 *sub, void *data);
extern void FUN_0600b006(u8 *sub, void *data);
extern void FUN_0600b07c(u8 *sub, s32 arg1, s32 arg2, void *arg3, void *arg4);
extern void FUN_0600c484(u8 *obj, s16 param, u32 flags);
extern void FUN_06007bac(void);

/* @func 0x06052F70 DECOMPILED */
void FUN_06052f70(u8 *parent, s16 type)
{
    u8 *obj;
    const s16 *param_table;

    obj = FUN_06007f60();
    *(u32 *)(obj + 0) = 0x06052F0Eu;
    *(u32 *)(obj + 28) = *(u32 *)(parent + 28);
    *(u32 *)(obj + 32) = *(u32 *)(parent + 32);
    *(u32 *)(obj + 36) = *(u32 *)(parent + 36);
    *(u8 *)(obj + 24) = (u8)type;
    *(u32 *)(obj + 236) = (u32)parent;

    FUN_0600affc(obj + 20, (void *)0x0608320Cu);
    FUN_0600b006(obj + 20, (void *)0x0608323Cu);

    switch (type) {
    case 4:
        FUN_0600b07c(obj + 20, 512, 0, (void *)0x06083292u, (void *)0x06083292u);
        break;
    case 5:
        FUN_0600b07c(obj + 20, 512, 0, (void *)0x06083272u, (void *)0x06083272u);
        break;
    case 6:
        FUN_0600b07c(obj + 20, 512, 0, (void *)0x060832A2u, (void *)0x060832A2u);
        break;
    case 7:
        FUN_0600b07c(obj + 20, 512, 0, (void *)0x06083282u, (void *)0x06083282u);
        break;
    }

    param_table = (const s16 *)0x06058150u;
    FUN_0600c484(obj, param_table[type], 0x00020000u);
}

/* @func 0x0605300E DECOMPILED */
void FUN_0605300e(u8 *obj, s16 *table)
{
    s16 cnt;
    s16 val;
    s16 idx;
    u16 *src;
    u16 *dst;
    s32 i;

    cnt = *(s16 *)(obj + 258);
    *(s16 *)(obj + 258) = (s16)(cnt - 1);
    if (cnt > 0) {
        return;
    }

    *(u16 *)(obj + 258) = *(u16 *)(obj + 256);

    val = table[*(u16 *)(obj + 242)];
    if (val == -2) {
        val = table[0];
        *(u16 *)(obj + 242) = 1;
    } else if (val == -1) {
        return;
    } else {
        *(u16 *)(obj + 242) = (u16)(*(u16 *)(obj + 242) + 1);
    }

    if (val == 64) {
        src = *(u16 **)(obj + 248);
        idx = 0;
    } else {
        src = *(u16 **)(obj + 244);
        idx = (s16)((val - 80) * 16);
    }

    dst = *(u16 **)(obj + 252);
    for (i = 0; i < 16; i++) {
        *dst++ = src[idx++];
    }

    FUN_06007bac();
}

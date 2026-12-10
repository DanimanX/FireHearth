/* ROM 0x06052F70 */
// @func 0x06052F70 DECOMPILED
#include "sh2.h"

extern u8 *FUN_06007f60(void);
extern void FUN_0600affc(u8 *sub, void *data);
extern void FUN_0600b006(u8 *sub, void *data);
extern void FUN_0600b07c(u8 *sub, s32 arg1, s32 arg2, void *arg3, void *arg4);
extern void FUN_0600c484(u8 *obj, s16 param, u32 flags);

/* Spawns and initializes a child object copying position (offsets 28..36)
 * from parent, binding its update handler (0x06052F0E) and variant-specific
 * data tables for types 4..7, then tail-calling FUN_0600c484. */
void FUN_06052f70(u8 *parent, s16 type)
{
    u8 *obj;
    void *tbl;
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

    tbl = (void *)0;
    if (type == 4) {
        tbl = (void *)0x06083292u;
    } else if (type == 5) {
        tbl = (void *)0x06083272u;
    } else if (type == 6) {
        tbl = (void *)0x060832A2u;
    } else if (type == 7) {
        tbl = (void *)0x06083282u;
    }

    if (tbl != (void *)0) {
        FUN_0600b07c(obj + 20, 512, 0, tbl, tbl);
    }

    param_table = (const s16 *)0x06058150u;
    FUN_0600c484(obj, param_table[type], 0x00020000u);
}

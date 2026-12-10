/* Translation unit tu_0604104c (0x0604104C..0x06041174, 296 bytes) */
#include "sh2.h"

typedef struct {
    u32 f00;
    u8  pad0[2];
    s16 f06;
    s16 f08;
    s16 f0a;
    u8  pad1[2];
    s16 f0e;
    s16 f10;
    s16 f12;
    u8  pad2[132];
    u32 f98;
    u8  pad3[4];
} Entry_0604104c;

#define G_060A6968 ((u8 *)0x060A6968)
#define G_060A6B4C (*(u32 *)0x060A6B4C)
#define G_060A6B50 ((void *)0x060A6B50)
#define G_060BFBB8 (*(s8 *)0x060BFBB8)
#define G_060A13D0 (*(u16 *)0x060A13D0)

extern u32 FUN_06007ba2(s32 id);
extern void FUN_06055f78(void *dst, u32 src, s32 size);
extern void FUN_06007ac8(s32 dst_id, s32 count, u32 src);
extern void FUN_06005b24(void);

/* ROM 0x0604104C */
// @func 0x0604104C DECOMPILED
void FUN_0604104c(u8 *base, u8 slot, u8 idx, u32 param4)
{
    u32 table_addr;
    s32 bank;
    Entry_0604104c *entry;

    table_addr = *(u32 *)(base + 8) + (u32)base;
    bank = 0;
    if (slot >= 3) {
        slot -= 3;
        bank = 1;
    }

    entry = (Entry_0604104c *)(G_060A6968 + (s16)((s32)slot * 160));
    entry->f00 = table_addr;
    entry->f06 = idx;
    entry->f0a = -1;
    entry->f0e = 1;
    entry->f08 = -1;
    entry->f10 = 1;
    entry->f12 = (s16)bank;
    entry->f98 = param4;

    if (G_060A6B4C == 0) {
        G_060A6B4C = 1;
        FUN_06055f78(G_060A6B50, FUN_06007ba2(0x0340), 0x00C0);
    }

    FUN_06007ac8(((s32)slot << 5) + 0x0340, 32,
                 table_addr + (u32)idx * 76 + 12);
}

/* ROM 0x060410E8 */
// @func 0x060410E8 DECOMPILED
void FUN_060410e8(u8 slot)
{
    Entry_0604104c *entry;
    u32 active;

    entry = (Entry_0604104c *)(G_060A6968 + (s16)((s32)slot * 160));
    active = entry->f00;
    if (G_060BFBB8 == 0) {
        if (active != 0) {
            goto test1;
            do {
                FUN_06005b24();
            test1:;
            } while (entry->f0e > 0);
        }
    } else {
        if (active != 0) {
            goto test2;
            do {
                FUN_06005b24();
            test2:;
            } while (entry->f0e > 0 && (~G_060A13D0 & 0x70) != 0);
        }
    }
}

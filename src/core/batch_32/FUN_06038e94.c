/* ROM 0x06038E94 */
// @func 0x06038E94 DECOMPILED
#include "sh2.h"

#define G_060A4930 (*(s8 *)0x060A4930)
#define G_060A481C (*(s32 **)0x060A481C)
#define G_060A9018 ((const u32 *)0x060A9018)
#define G_06074798 ((const s16 *)0x06074798)
#define G_060A4854 (*(u16 *)0x060A4854)
#define FUN_0600c34e ((u16 (*)(s32, s32, s32, s32))0x0600C34E)
#define G_06058160 ((const s8 *)0x06058160)

typedef struct {
    u16 v[4];
} local_tbl_t;

typedef struct {
    s16 x;
    s16 y;
} pt_t;

s32 FUN_06038e94(void)
{
    local_tbl_t local;
    const pt_t *pt;
    s32 x;
    s32 y;
    s32 dx;
    s32 dy;
    s32 limit;
    s32 angle;

    limit = 0x00020000;
    local = *(const local_tbl_t *)0x060A9018;

    pt = &((const pt_t *)0x06074798)[G_060A4930];
    x = (s32)pt->x << 16;
    y = (s32)pt->y << 16;

    dx = x - G_060A481C[7];
    dy = y - G_060A481C[8];

    if (((dx >= 0 ? dx : (G_060A481C[7] - x)) <= limit) &&
        ((dy >= 0 ? dy : (G_060A481C[8] - y)) <= limit)) {
        G_060A481C[7] = x;
        G_060A481C[8] = y;
        G_060A4854 = 0;
        G_060A4854 |= 0x8000;
        return 1;
    }

    angle = (s32)FUN_0600c34e(x, y, G_060A481C[7], G_060A481C[8]);
    angle = (angle + 0x2000) & 0x0000C000;
    G_060A4854 = local.v[G_06058160[angle >> 13]];
    return 0;
}

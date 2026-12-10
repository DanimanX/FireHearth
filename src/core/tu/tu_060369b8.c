/* Translation unit tu_060369b8 (0x060369B8..0x06036B54, 412 bytes)
 *
 * Sprite/palette asset loader and VRAM/CRAM upload helpers:
 * FUN_060369b8, FUN_06036a86, and FUN_06036aae.
 */
#include "sh2.h"

typedef struct {
    u8  pad00[48];
    s32 off30;
    s32 len34;
    u8  pad38[8];
    s32 off40;
    s32 len44;
} AssetHdr_369b8;

extern void FUN_060aca88(s32 a, s32 b, s32 c);
extern void FUN_060af984(void);
extern void FUN_060afb14(s32 arg);
extern void FUN_060afbd8(void);
extern void FUN_060aeb48(void);
extern s32 *FUN_06036e8c(void *name, s32 arg1);
extern void FUN_06007ac8(s32 a, s32 b, void *src);
extern void FUN_060af756(s16 char_no, s16 mode, s16 color, s16 w, s16 h, void *src);
extern void mkr_free(void *ptr);
extern void FUN_06055f78(u32 dst, void *src, s32 len);
extern u32  mkr_malloc(s32 size, s32 arg);

/* ROM 0x060369B8 */
// @func 0x060369B8 DECOMPILED
void FUN_060369b8(void)
{
    s32 *base;
    s32 *p;
    s16 i;

    FUN_060aca88(3, 0, 0);
    FUN_060af984();
    FUN_060afb14(0);
    FUN_060afbd8();
    FUN_060aeb48();
    FUN_060aeb48();

    base = FUN_06036e8c((void *)0x060A8EA0, 0);
    FUN_06007ac8(0, 16, (u8 *)base + ((base[0] >> 2) << 2) + 16);

    p = base;
    for (i = 0; i < 178; i++) {
        u8 *entry = (u8 *)base + ((*p++ >> 2) << 2);
        FUN_060af756(i, 0, 0x5000,
                     *(s16 *)(entry + 4),
                     *(s16 *)(entry + 6),
                     entry + *(s32 *)(entry + 8));
    }

    mkr_free(base);
}

/* ROM 0x06036A86 */
// @func 0x06036A86 DECOMPILED
s32 FUN_06036a86(AssetHdr_369b8 *obj, u32 vram_off)
{
    s32 len = obj->len34 - 16;

    FUN_06055f78(vram_off + 0x25E00000U, (u8 *)obj + obj->off30 + 16, len);
    return len;
}

/* ROM 0x06036AAE */
// @func 0x06036AAE DECOMPILED
u32 FUN_06036aae(AssetHdr_369b8 *p, s32 mode)
{
    s32 q = p->len44 - 16;
    u32 r;

    if (mode == 0x0401 || mode == 0x0601) {
        r = mkr_malloc(q, 0);
        FUN_06055f78(r, (u8 *)p + p->off40 + 16, p->len44 - 16);
    } else {
        r = 0x25F00000U + mode;
        FUN_06007ac8(mode >> 1, q >> 1, (u8 *)p + p->off40 + 16);
    }
    return r;
}

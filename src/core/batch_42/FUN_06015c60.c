/* ROM 0x06015C60 */
// @func 0x06015C60 DECOMPILED
#include "sh2.h"

/* Checks five packed status words at 0x0609AB14 and, if all are active/valid,
 * copies 24 bytes (obj+28..obj+51) plus byte obj+25 to 0x060A486C. */
void FUN_06015c60(u32 obj)
{
    s8 state;
    u32 base;
    u32 v24;
    u32 v0;
    u32 v8;
    u32 v12;
    u32 v20;
    u8 f24;
    u8 l24;
    u8 f0;
    u8 l0;
    u8 f8;
    u8 l8;
    u8 f12;
    u8 l12;
    u8 f20;
    u8 l20;
    s8 idx;
    s8 off;
    u32 dst;

    state = *(s8 *)(obj + 12);
    if (state == 14 || state == 10) {
        return;
    }
    if (*(s8 *)0x0609AB05 == 1) {
        return;
    }

    base = 0x0609AB14;
    v24 = *(u32 *)(base + 24);
    f24 = (u8)((v24 >> 20) & 3);
    l24 = (u8)(v24 & 127);

    v0 = *(u32 *)(base + 0);
    f0 = (u8)((v0 >> 20) & 3);
    l0 = (u8)(v0 & 127);

    v8 = *(u32 *)(base + 8);
    f8 = (u8)((v8 >> 20) & 3);
    l8 = (u8)(v8 & 127);

    v12 = *(u32 *)(base + 12);
    f12 = (u8)((v12 >> 20) & 3);
    l12 = (u8)(v12 & 127);

    v20 = *(u32 *)(base + 20);
    f20 = (u8)((v20 >> 20) & 3);
    l20 = (u8)(v20 & 127);

    if (f24 != 0 || l24 == 127) {
        return;
    }
    if (f0 != 0 || l0 == 127) {
        return;
    }
    if (f8 != 0 || l8 == 127) {
        return;
    }
    if (f12 != 0 || l12 == 127) {
        return;
    }
    if (f20 != 0 || l20 == 127) {
        return;
    }

    dst = 0x060A486C;
    idx = *(s8 *)(obj + 251);
    off = (s8)((idx * 5) * 2);
    if ((*(s8 *)(0x060BFC4F + (s32)off) & 1) == 0) {
        if (l0 == 8 || l8 == 8 || l12 == 8 || l20 == 8) {
            return;
        }
    }

    *(u32 *)(dst + 0) = *(u32 *)(obj + 28);
    *(u32 *)(dst + 4) = *(u32 *)(obj + 32);
    *(u32 *)(dst + 8) = *(u32 *)(obj + 36);
    *(u32 *)(dst + 12) = *(u32 *)(obj + 40);
    *(u32 *)(dst + 16) = *(u32 *)(obj + 44);
    *(u32 *)(dst + 20) = *(u32 *)(obj + 48);
    *(s8 *)(dst + 24) = *(s8 *)(obj + 25);
}

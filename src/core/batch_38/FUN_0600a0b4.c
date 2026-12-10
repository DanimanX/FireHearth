/* ROM 0x0600A0B4 */
// @func 0x0600A0B4 DECOMPILED
#include "sh2.h"

extern s32 FUN_060084ce(u32 obj);
extern s32 FUN_060098c4(s32 val);
extern u32 FUN_06005308(u32 fn, s32 arg1);
extern void FUN_06055f78(u32 dst, u32 src, s32 len);
extern u32 FUN_060097d8(s32 idx);
extern void FUN_0600b07c(u32 ptr, s32 a, s32 b, s32 c, s32 d);
extern void FUN_0600cdc4(s16 *p2, s16 *p0, s16 *p3, s16 *p1, u32 ent);

/* Two-phase handler for obj (phase byte at +16): phase 0 spawns a child
 * entity cloned from obj + 20, configures its fields from FUN_060097d8 and
 * FUN_0600cdc4, saves and zeroes obj's velocity (+100/+104 -> +120/+124),
 * and advances phase to 1; phase 1 waits until *(s8 *)(obj + 17) becomes
 * non-zero, clears it, and returns 0. */
s32 FUN_0600a0b4(u32 obj)
{
    s16 loc0;
    s16 loc1;
    s16 loc2;
    s16 loc3;
    s32 val;
    s8 state;
    s8 type;
    u32 ent;
    u32 info;
    s8 b;

    val = FUN_060084ce(obj);
    state = *(s8 *)(obj + 16);

    if (state == 0) {
        type = (s8)FUN_060098c4(val);
        ent = FUN_06005308(*(u32 *)(0x06057DF0 + ((s32)type << 2)), 2);
        FUN_06055f78(ent + 20, obj + 20, 284);

        *(s8 *)(ent + 12) = 0;
        *(s8 *)(ent + 14) = 0;
        *(s8 *)(ent + 13) = 0;
        *(s8 *)(ent + 17) = 0;
        *(s8 *)(ent + 16) = 0;
        *(s16 *)(ent + 18) = 0;

        info = FUN_060097d8((s32)type + 4);
        *(s16 *)(ent + 20) = *(s16 *)(info + 0);
        *(u32 *)(ent + 68) = *(u32 *)(info + 8);
        *(u32 *)(ent + 64) = 0;
        *(s16 *)(ent + 82) = -3;
        *(s16 *)(ent + 132) = *(s16 *)(info + 12);
        b = *(s8 *)(info + 16);
        *(s8 *)(ent + 135) = b;
        *(s8 *)(ent + 134) = b;
        *(u32 *)(ent + 192) = info;

        FUN_0600b07c(ent + 20, 8, 0, 0, 0);
        *(s16 *)(ent + 128) = 12;

        FUN_0600cdc4(&loc2, &loc0, &loc3, &loc1, ent);
        *(s32 *)(ent + 32) = ((s32)loc0 + (s32)loc1) << 15;
        *(s8 *)(ent + 153) = 1;
        *(u32 *)(ent + 236) = obj;

        *(u32 *)(obj + 120) = *(u32 *)(obj + 100);
        *(u32 *)(obj + 124) = *(u32 *)(obj + 104);
        *(u32 *)(obj + 100) = 0;
        *(u32 *)(obj + 104) = 0;
        *(s8 *)(obj + 16) = (s8)(*(s8 *)(obj + 16) + 1);
        return 1;
    }

    if (state == 1) {
        if (*(s8 *)(obj + 17) != 0) {
            *(s8 *)(obj + 17) = 0;
            return 0;
        }
    }

    return 1;
}

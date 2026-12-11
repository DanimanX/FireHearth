/* Translation unit tu_0601d082 (0x0601D070..0x0601D198, 296 bytes)
 *
 * Party/status record field updaters on the 10-byte table at 0x060BFC4A
 * (includes unlisted wrappers FUN_0601d070 at 0x0601D070 and FUN_0601d126
 * at 0x0601D126).
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_0601d082 (36B): MATCHING (byte-identical).
 *   - FUN_0601d0a6 (18B): MATCHING (byte-identical).
 *   - FUN_0601d0b8 (110B): DECOMPILED (82%; extern call to FUN_0601d1c6 uses
 *     jsr @r2 instead of same-TU bsr).
 *   - FUN_0601d138 (66B): DECOMPILED (CLOSE 100%; 65/66B identical, +1 pool
 *     slot from extern FUN_0601d1c6).
 */
#include "sh2.h"

extern void FUN_0601d1c6(void);

typedef struct {
    s8 f0;
    s8 f1;
    s8 f2;
    s8 f3;
    s8 f4;
    u8 pad[5];
} Slot_0601d082;

typedef struct {
    u8 pad0[0x89];
    s8 f89;
    u8 pad1[0xFB - 0x8A];
    s8 ffb;
} Actor_0601d082;

#define G_060A481C ((Actor_0601d082 **)0x060A481C)
#define G_060A4828 ((Actor_0601d082 **)0x060A4828)
#define G_060BFC4A ((s8 *)0x060BFC4A)
#define G_060A48CA (*(s16 *)0x060A48CA)
#define G_060A48CC (*(s16 *)0x060A48CC)
#define G_060A48CE (*(s16 *)0x060A48CE)

#define CALL_0601D1C6 ((void (*)(s32))(void *)FUN_0601d1c6)

s32 FUN_0601d082(s32 delta, s32 index);
s32 FUN_0601d0b8(s32 delta, s32 index);
s32 FUN_0601d138(s32 delta, s32 index);

/* ROM 0x0601D070 (unlisted in symbols.txt) */
s32 FUN_0601d070(s32 value, s32 index)
{
    return FUN_0601d082(value, G_060A481C[index]->ffb);
}

/* ROM 0x0601D082 */
// @func 0x0601D082 MATCHING
s32 FUN_0601d082(s32 delta, s32 index)
{
    Slot_0601d082 *p = (Slot_0601d082 *)(G_060BFC4A + (s8)(index * 10));
    s8 v;

    v = p->f3;
    v += delta;
    p->f3 = v;
    G_060A48CC = v;
    return v;
}

/* ROM 0x0601D0A6 */
// @func 0x0601D0A6 MATCHING
s32 FUN_0601d0a6(s32 value, s32 index)
{
    return FUN_0601d0b8(value, G_060A481C[index]->ffb);
}

/* ROM 0x0601D0B8 */
// @func 0x0601D0B8 DECOMPILED
s32 FUN_0601d0b8(s32 delta, s32 index)
{
    Slot_0601d082 *p0 = (Slot_0601d082 *)(G_060BFC4A + (s8)(index * 10));
    Slot_0601d082 * volatile p = p0;
    s8 v = p0->f2;
    s8 hi = p->f1;

    v += delta;
    if (v <= 0) {
        v = 0;
    } else if (v >= hi) {
        v = hi;
    }
    p->f2 = v;
    if (G_060A4828[index] != 0) {
        CALL_0601D1C6(index);
        G_060A4828[index]->f89 = v;
    }
    G_060A48CA = v;
    return v;
}

/* ROM 0x0601D126 (unlisted in symbols.txt) */
s32 FUN_0601d126(s32 value, s32 index)
{
    return FUN_0601d138(value, G_060A481C[index]->ffb);
}

/* ROM 0x0601D138 */
// @func 0x0601D138 DECOMPILED
s32 FUN_0601d138(s32 delta, s32 index)
{
    Slot_0601d082 *p0 = (Slot_0601d082 *)(G_060BFC4A + (s8)(index * 10));
    Slot_0601d082 * volatile p = p0;
    s8 v = p0->f4;
    s8 hi = p->f3;

    v += delta;
    if (v <= 0) {
        v = 0;
    } else if (v >= hi) {
        v = hi;
    }
    p->f4 = v;
    G_060A48CE = v;
    return v;
}

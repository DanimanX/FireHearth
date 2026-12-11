/* Translation unit tu_0601b5fc (0x0601B5FC..0x0601B7B0, 436 bytes)
 *
 * 3-state palette flash effect driver, active object ring sweep, and 36-byte
 * record array setter.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_0601b5fc (244B): DECOMPILED (PARTIAL 86% of 122 insns; SHC 5.0 merges
 *                          the two identical timer=60/state++ arms in case 1
 *                          and moves the mid-function pool at 0x0601B66A to
 *                          function end; case 0, case 2, and unrolled 16-word
 *                          fill loop match retail instruction-for-instruction)
 *   - FUN_0601b6fa  (94B): DECOMPILED (PARTIAL 92% of 47 insns; extern call to
 *                          FUN_0601b7c2 uses jsr @r12 instead of retail's bsr)
 *   - FUN_0601b758  (20B): unlisted gap helper (tail-calls FUN_0602bace)
 *   - FUN_0601b76c  (18B): DECOMPILED (CLOSE 100%: 9/9 insns, 17/18 bytes; only
 *                          the PC-relative mov.l displacement for 0x0609AB2C
 *                          differs (d0 09 vs d0 0f) because SHC 5.0 flushes
 *                          FUN_0601b5fc's pool after FUN_0601b5fc rather than
 *                          at the end of the TU)
 */
#include "sh2.h"

extern u16 *FUN_06007ba2(s32 offset);
extern void FUN_06007bac(void);
extern u32  FUN_0600b344(void *p);
extern void FUN_0601959e(s8 id);
extern void FUN_0601b7c2(void *p);
extern void FUN_0602bace(void *p);

#define G_060A4928 (*(u32 *)0x060A4928)
#define G_0609AC3C (*(s8 *)0x0609AC3C)
#define G_060A144C (*(u32 *)0x060A144C)
#define G_060A1448 (*(u32 *)0x060A1448)
#define G_060A48F2 (*(u8 *)0x060A48F2)
#define G_0605A6E6 ((const s8 *)0x0605A6E6)
#define G_060A1368 ((RingHead_0601b6fa *)0x060A1368)
#define G_0609AB2C 0x0609AB2Cu

typedef struct {
    u8  pad0[92];
    s16 flags;
} Sub_0601b5fc;

typedef struct {
    u8            pad0[17];
    s8            state;
    s16           timer;
    u8            pad1[92];
    Sub_0601b5fc *sub;
    u8            pad2[135];
    s8            id;
} Obj_0601b5fc;

typedef struct RingNode_0601b6fa {
    u32                       f00;
    struct RingNode_0601b6fa *next;
    u8                        pad0[7];
    s8                        idx;
    u8                        pad1[4];
    u8                        body[72];
    s16                       state;
} RingNode_0601b6fa;

typedef struct {
    u32                f00;
    RingNode_0601b6fa *head;
    u8                 pad[12];
} RingHead_0601b6fa;

/* ROM 0x0601B5FC */
// @func 0x0601B5FC DECOMPILED
s32 FUN_0601b5fc(Obj_0601b5fc *obj)
{
    s32 ret = 0;
    s32 pal_idx;
    u16 *dst;
    s32 i;

    switch (obj->state) {
    case 0:
        ret = 0;
        break;
    case 1:
        if ((obj->sub->flags & 0x0600) != 0) {
            obj->timer = 60;
            obj->state++;
            ret = 1;
        } else if (G_060A4928 != 0 || G_0609AC3C != 0) {
            obj->timer = 60;
            obj->state++;
            ret = 1;
        } else {
            obj->state = 0;
            ret = 0;
        }
        break;
    case 2:
        if (--obj->timer > 0) {
            if ((G_060A144C & 3) == 0) {
                pal_idx = G_0605A6E6[(s8)(obj->id * 6)];
                if ((G_060A1448 & 1) != 0) {
                    dst = FUN_06007ba2(pal_idx << 4);
                    for (i = 0; i < 16; i++) {
                        *dst++ = 0x7FFF;
                    }
                } else {
                    FUN_0601959e(obj->id);
                }
                FUN_06007bac();
            }
            ret = 1;
        } else {
            FUN_0601959e(obj->id);
            FUN_06007bac();
            obj->state = 0;
            ret = 0;
        }
        break;
    }

    return ret;
}

/* ROM 0x0601B6FA */
// @func 0x0601B6FA DECOMPILED
void FUN_0601b6fa(void)
{
    RingNode_0601b6fa *entry;

    if (G_060A48F2 != 0u)
        return;

    entry = G_060A1368[0].head;
    goto next;
    do {
        if (FUN_0600b344(entry->body) != 0u) {
            s32 state = entry->state;

            if (state != 0 && state != 2 && state != 4)
                FUN_0601b7c2(entry->body);
        }
    next:
        entry = entry->next;
    } while (entry != ((RingHead_0601b6fa *)((u8 *)G_060A1368 + (s8)(entry->idx * 20)))->head);
}

/* ROM 0x0601B758 */
void FUN_0601b758(u8 *obj)
{
    if ((*(u16 *)(obj + 108) & 8u) == 0u) {
        FUN_0602bace(obj);
    }
}

/* ROM 0x0601B76C */
// @func 0x0601B76C DECOMPILED
void FUN_0601b76c(u32 value, u32 index)
{
    *(u32 *)(G_0609AB2C + (s32)(s8)(index * 36u)) = value;
}

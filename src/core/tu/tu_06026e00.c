/* Translation unit tu_06026e00 (0x06026E00..0x06026FFC, 508 bytes)
 *
 * Buffered/memory stream helpers: read bytes, close stream, read big-endian
 * 1/2/4-byte integer with byte counter, skip/seek to offset, and parse
 * 4+3 table header sizes/offsets starting at offset 28.
 *
 * Note: all 5 functions call external routines (FUN_06026d64, FUN_06026dac,
 * FUN_06055f78, FUN_06006952, FUN_06006938), so verify_func.py cannot mark
 * them MATCHING due to unrelocated external call slots.
 */
#include "sh2.h"

#define G_0609BF70 (*(u32 *)0x0609BF70)
#define G_0609BF74 (*(u32 *)0x0609BF74)
#define A_0609BF1C ((u32 *)0x0609BF1C)
#define A_0609BF30 ((u32 *)0x0609BF30)
#define A_0609BF44 ((u32 *)0x0609BF44)
#define A_0609BF50 ((u32 *)0x0609BF50)

typedef struct {
    u8 *ptr;
    s32 avail;
} StreamState;

extern s16 FUN_06026d64(StreamState *p);
extern void FUN_06055f78(void *dst, void *src, s32 len);
extern s32 FUN_06006952(StreamState *p, void *dst, s32 len);
extern void FUN_06006938(StreamState *p);
extern void FUN_06026dac(StreamState *p, void *dst, s32 len);

/* ROM 0x06026E00 */
// @func 0x06026E00 DECOMPILED
s32 FUN_06026e00(StreamState *p, void *dst, s32 amount)
{
    if (FUN_06026d64(p) != 0) {
        if (amount > p->avail) {
            amount = p->avail;
        }
        FUN_06055f78(dst, p->ptr, amount);
        p->avail -= amount;
        p->ptr += amount;
        return amount;
    }
    return FUN_06006952(p, dst, amount);
}

/* ROM 0x06026E60 */
// @func 0x06026E60 DECOMPILED
void FUN_06026e60(StreamState *p)
{
    if (FUN_06026d64(p) == 0) {
        FUN_06006938(p);
    }
}

/* ROM 0x06026E82 */
// @func 0x06026E82 DECOMPILED
u32 FUN_06026e82(StreamState *p, u32 n)
{
    union {
        u32 l;
        u16 w;
        u8 b;
    } out;
    u32 ret;

    G_0609BF70 += n;
    FUN_06006952(p, &out, (s32)n);
    if (n == 2) {
        ret = out.w;
    } else if (n == 4) {
        ret = out.l;
    } else {
        ret = out.b;
    }
    return ret;
}

/* ROM 0x06026ECA */
// @func 0x06026ECA DECOMPILED
void FUN_06026eca(StreamState *p, u32 offset)
{
    u32 scratch;
    s32 count;

    count = (s32)(offset + G_0609BF74 - G_0609BF70);
    if (count < 0) {
        for (;;) {
        }
    }
    while (count > 0) {
        count--;
        FUN_06026dac(p, &scratch, 1);
    }
}

/* ROM 0x06026EFE */
// @func 0x06026EFE DECOMPILED
void FUN_06026efe(StreamState *base)
{
    u32 acc;
    s16 i;

    acc = 28;
    for (i = 0; i < 4; i++) {
        FUN_06026dac(base, &A_0609BF1C[i], 4);
        A_0609BF30[i] = acc;
        acc += A_0609BF1C[i];
    }
    for (i = 0; i < 3; i++) {
        FUN_06026dac(base, &A_0609BF44[i], 4);
        A_0609BF50[i] = acc;
        acc += A_0609BF44[i];
    }
}

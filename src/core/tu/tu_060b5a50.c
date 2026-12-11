/* Translation unit tu_060b5a50 (0x060B5A50..0x060B5E9C, 1100 bytes) */
#include "sh2.h"

extern void FUN_060b55e4(u32 *obj);
extern void FUN_060b54b6(u32 *p);
extern void FUN_060bbcac(u32 *o);
extern void gfs_get_file_info(u32 *obj, u32 a, u32 b, u32 c, u32 *out);
extern s32  FUN_060baa6a(u32 *obj);
extern s32 FUN_060b553a(s32 value);
extern u32 __get_sr(void);
extern void __set_sr(u32 v);
extern u32 get_sr(void);   /* SH-2: stc sr,r0 */
extern void set_sr(u32 v); /* SH-2: ldc r4,sr */

#define G_060B5C5C (*(u16 *)0x060B5C5C)
#define G_060B5D28 (*(u16 *)0x060B5D28)
#define G_060B5D2C (*(u32 *)0x060B5D2C)
#define G_060B5D30 (*(u32 *)0x060B5D30)
#define G_060B5D34 (*(u32 *)0x060B5D34)
#define G_060B5D38 (*(u32 *)0x060B5D38)
#define G_060B5D3C (*(u32 *)0x060B5D3C)
#define G_060B5D40 (*(u32 *)0x060B5D40)
#define G_060B5D44 (*(u32 *)0x060B5D44)
#define G_060B5D48 (*(u32 *)0x060B5D48)

struct B5AE2Inner {
    u32 pad[19];
    u32 val;
};

struct B5AE2Outer {
    u32 pad[3];
    struct B5AE2Inner inner;
};

/* @func 0x060B5A50 DECOMPILED */
/* Nine-argument getter: copies selected fields of the record at `obj` into
 * whichever output pointers are non-NULL (every one of them is tested with
 * `tst / bt` before the store):
 *
 *   r5  -> *(u32 *)(obj + 0)
 *   r6  -> *(u32 *)(obj + 4)
 *   r7  -> *(u32 *)(obj + 16)
 *   arg5 (stack @+0)  -> *(u32 *)(obj + 20)
 *   arg6 (stack @+4)  -> *(u32 *)(obj + 16) - *(u32 *)(obj + 24)
 *   arg7 (stack @+8)  -> (u32)*(u8 *)(obj + 14)      -- `mov.b` + `extu.b`
 *   arg8 (stack @+12) -> (u32)*(u8 *)(obj + 15)
 *
 * The values are stored as words (`mov.l rX,@rY`) even for the two byte
 * fields.  Called by FUN_060b4ae8 in this directory with the first three
 * pointers NULL and the role of arg8 taken by a local status word. */
void FUN_060b5a50(u8 *obj, u32 *r5, u32 *r6, u32 *r7,
                  u32 *arg5, u32 *arg6, u32 *arg7, u32 *arg8)
{
    if (r5 != 0)
        *r5 = *(volatile u32 *)(obj + 0);
    if (r6 != 0)
        *r6 = *(volatile u32 *)(obj + 4);
    if (r7 != 0)
        *r7 = *(volatile u32 *)(obj + 16);
    if (arg5 != 0)
        *arg5 = *(volatile u32 *)(obj + 20);
    if (arg6 != 0)
        *arg6 = *(volatile u32 *)(obj + 16) - *(volatile u32 *)(obj + 24);
    if (arg7 != 0)
        *arg7 = (u32)*(volatile u8 *)(obj + 14);
    if (arg8 != 0)
        *arg8 = (u32)*(volatile u8 *)(obj + 15);
}

/* @func 0x060b5aa8 DECOMPILED */
/* Destructor for one object: returns immediately for NULL, otherwise calls
 * FUN_060b55e4(obj) and FUN_060b54b6(obj) (r4 = obj in both `bsr` delay
 * slots) and finally tail-jumps (`jmp @r3`) to FUN_060bbcac(obj + 40).
 * The pointer handed to the last call is staged in the 4-byte frame by
 * `mov r14,r4` / `add #12,r4` / `mov r4,r3` / `add #28,r3`. */
void FUN_060b5aa8(u32 *obj)
{
    if (obj != 0) {
        u8 *p;
        FUN_060b55e4(obj);
        FUN_060b54b6(obj);
        p = (u8 *)obj + 12;
        FUN_060bbcac((u32 *)(p + 28));
    }
}

/* @func 0x060B5AE2 MATCHING */
/* Reads field +0x4C (76) from the embedded substruct at +0x0C (12) of the
 * argument (`add #12,r4`, `mov #76,r0`, `rts`, `mov.l @(r0,r4),r0`). */
u32 FUN_060b5ae2(struct B5AE2Outer *obj)
{
    struct B5AE2Inner *inner = &obj->inner;
    return inner->val;
}

/* @func 0x060B5AEA DECOMPILED */
/* Probes the stream object: gfs_get_file_info(object, 0, 0, 0, &word) fills a
 * stack word through the pointer that is pushed as its fifth argument (the
 * listing builds an 8-byte frame whose +4 slot holds object+12 and passes
 * the frame base).  The routine then requires word at object+12+80 (= +92)
 * to be 4, then FUN_060baa6a(object) to be non-zero, and finally bit 6 of the
 * returned word to be set; every other outcome returns 0, the full match
 * returns 1. */
s32 FUN_060b5aea(u32 *obj)
{
    u32 word;

    gfs_get_file_info(obj, 0, 0, 0, &word);

    if (*(const volatile u32 *)((u8 *)obj + 92) != 4)
        return 0;
    if (FUN_060baa6a(obj) == 0)
        return 1;
    if ((word & 64) == 0)
        return 0;
    return 1;
}

/* @func 0x060B5B3E DECOMPILED */
/* Maps the incoming code onto a status value, writes that value into the
   object's status field at offset 8 and reports it through FUN_060b553a.
   Code 3 is only accepted when FUN_060b5ae2 confirms the object; an unknown
   code just marks the object with status 1 and returns 0. */
s32 FUN_060b5b3e(u32 *object, s32 code)
{
    s32 *status_field = (s32 *)((u8 *)object + 8);

    switch (code) {
    case 3:
        if (FUN_060b5ae2((struct B5AE2Outer *)object) == 1) {
            *status_field = -24;
            return FUN_060b553a(-24);
        }
        break;
    case 5:
        *status_field = -23;
        return FUN_060b553a(-23);
    case 6:
        *status_field = -2;
        return FUN_060b553a(-2);
    case 7:
        *status_field = -20;
        return FUN_060b553a(-20);
    case 8:
        *status_field = -1;
        return FUN_060b553a(-1);
    case 9:
        *status_field = -25;
        return FUN_060b553a(-25);
    default:
        *status_field = 1;
        break;
    }

    return 0;
}

/* @func 0x060B5BC4 DECOMPILED */
/* Programs one channel of the SCU DMA block at 0x25FE0000.
 *
 * Evidence:
 *   The channel stride is `arg2 * 32` (`shll2`, `shll2`, `shll`, built in r3
 *   for the first two stores and in r6 for the rest).
 *   `mov #1,r6` / `mov.l @(36,r4),r3` / `and r6,r3` / `cmp/eq r6,r3` gates the
 *   store of src[0] on bit 0 of the word at src+36; the same with 2 gates
 *   src[1].
 *   The register addresses come from four pool longwords: 0x060B5C60 =
 *   0x25FE0000, 0x060B5C64 = 0x25FE0004, 0x060B5C68 = 0x25FE0008, followed by
 *   `add #4,r0` -> 0x25FE000C and `add #8,r0` -> 0x25FE0014.
 *   The values are src[2]; src[3] | src[4]; and
 *   `(src[6] << 16) | src[5] | (src[7] << 8) | src[8]` (shll16 / or / shll8 /
 *   or / or), whose store sits in the rts delay slot. */
void FUN_060b5bc4(const u32 *src, u32 chan)
{
    u32 off = chan * 32;
    u32 v;

    if ((src[9] & 1) == 1)
        *(vu32 *)(0x25FE0000 + off) = src[0];

    if ((src[9] & 2) == 2)
        *(vu32 *)(0x25FE0004 + off) = src[1];

    *(vu32 *)(0x25FE0008 + off) = src[2];
    *(vu32 *)(0x25FE000C + off) = src[3] | src[4];

    v = (src[6] << 16) | src[5] | (src[7] << 8) | src[8];
    *(vu32 *)(0x25FE0014 + off) = v;
}

/* @func 0x060B5C24 DECOMPILED */
/* Selects a handler table and a parameter value based on the object type,
   then calls three functions to process the object and store results. */
void FUN_060b5c24(u32 *object)
{
    u32 object_type;
    u32 *handler_table;
    u32 param_value;
    u32 saved_sr;
    u32 *dest_addr;
    u32 result;

    saved_sr = __get_sr();
    object_type = (saved_sr >> 2) & 0xF;
    __set_sr((saved_sr & G_060B5C5C) | 0xF0);

    handler_table = 0;
    param_value = 0;

    if (object_type == 0) {
        handler_table = (u32 *)0x060B5D4C;
    } else if (object_type == 1) {
        handler_table = (u32 *)0x060B5DBC;
        param_value = 75;
    } else if (object_type == 2) {
        handler_table = (u32 *)0x060B5E2C;
        param_value = 73;
    }

    dest_addr = (u32 *)((u32)object * 4);

    /* First call: process object with param_value */
    result = ((u32 (*)(u32, u32))(*(u32 *)G_060B5D30))(
        G_060B5D2C + (u32)object * 4, param_value);
    *(u32 *)dest_addr = result;

    /* Second call: process object with param_value */
    result = ((u32 (*)(u32, u32))(*(u32 *)G_060B5D38))(
        G_060B5D34 + (u32)object * 4, param_value);
    *(u32 *)dest_addr = result;

    /* Set a flag byte to 1 at table_base + object_index */
    *(u8 *)(G_060B5D3C + (u32)object) = 1;

    /* Third call: notify with param_value */
    ((void (*)(u32))(*(u32 *)G_060B5D40))(param_value);

    /* Fourth call: notify with 0 */
    ((void (*)(u32))(*(u32 *)G_060B5D44))(0);

    /* Store the mask value at an offset into a global table */
    *(u16 *)(G_060B5D48 + ((u32)object << 5)) = G_060B5D28;

    __set_sr((saved_sr & 0xF0) | (saved_sr & 0xF));
}

/* @func 0x060B5CF4 DECOMPILED */
/* Widens a byte from a work-RAM table into a word, with interrupts masked.
 *   imask = (SR >> 4) & 15;            (`stc sr` / `shlr2` twice / `and #15`)
 *   SR = (SR & 0xFF0F) | 0xF0;         (pool word 0x060B5D2A = 0xFF0F,
 *                                       `or #240`, `ldc r0,sr`)
 *   r5 = arg2 + 0x060C46E8;            (pool 0x060B5D3C; the @(R0,Rn) form is
 *                                       unscaled, so this is a byte index)
 *   *(u32 *)arg1 = (u8)*(u8 *)r5;      (`mov.b @r5,r3` / `extu.b` / store)
 *   SR = (SR & 0xFF0F) | (imask << 4);
 *   `rts` with a `nop` delay slot: no return value.
 * sh2.h has no control-register accessors, so the SR read/write uses extern
 * helpers (`get_sr`/`set_sr` for `stc sr,r0` / `ldc r4,sr`) for clean C89
 * compatibility across SHC and GCC. */
void FUN_060b5cf4(u32 *out, u32 idx)
{
    u32 imask, sr;

    sr = get_sr(); /* stc sr,r0 */
    imask = (sr >> 4) & 15;
    sr = get_sr(); /* stc sr,r0 */
    sr = (sr & 0xFF0F) | 0xF0;
    set_sr(sr); /* ldc r4,sr */

    *out = *(u8 *)(0x060C46E8 + idx);

    sr = get_sr(); /* stc sr,r0 */
    sr = (sr & 0xFF0F) | (imask << 4);
    set_sr(sr); /* ldc r4,sr */
}

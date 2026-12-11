/* Translation unit tu_060b5a50 (0x060B5A50..0x060B5E9C, 1100 bytes) */
#include "sh2.h"

#ifdef __HITACHI__
#include <machine.h>
#else
extern int  get_imask(void);
extern void set_imask(int mask);
#endif

extern void FUN_060b55e4(u32 *obj);
extern void FUN_060b54b6(u32 *p);
extern void FUN_060bbcac(u32 *o);
extern void gfs_get_file_info(u32 *obj, u32 a, u32 b, u32 c, u32 *out);
extern s32  FUN_060baa6a(u32 *obj);
extern s32 FUN_060b553a(s32 value);
extern u32 get_sr(void);   /* SH-2: stc sr,r0 */
extern void set_sr(u32 v); /* SH-2: ldc r4,sr */

struct B5AE2Inner {
    u32 pad[19];
    u32 val;
    u32 state;
};

struct B5AE2Outer {
    u32 pad0[2];
    s32 status;
    struct B5AE2Inner inner;
};

struct B5A50Obj {
    u32 f00;
    u32 f04;
    u32 f08;
    u16 f0c;
    u8  f0e;
    u8  f0f;
    u32 f10;
    u32 f14;
    u32 f18;
};

struct ScuDmaCh {
    vu32 r0;
    vu32 r4;
    vu32 r8;
    vu32 rc;
    vu32 r10;
    vu32 r14;
    vu32 r18;
    vu32 r1c;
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
void FUN_060b5a50(struct B5A50Obj *obj, u32 *r5, u32 *r6, u32 *r7,
                  u32 *arg5, u32 *arg6, u32 *arg7, u32 *arg8)
{
    if (r5 != 0)
        *r5 = obj->f00;
    if (r6 != 0)
        *r6 = obj->f04;
    if (r7 != 0)
        *r7 = obj->f10;
    if (arg5 != 0)
        *arg5 = obj->f14;
    if (arg6 != 0)
        *arg6 = obj->f10 - obj->f18;
    if (arg7 != 0)
        *arg7 = (u32)obj->f0e;
    if (arg8 != 0)
        *arg8 = (u32)obj->f0f;
}

/* @func 0x060b5aa8 DECOMPILED */
/* Destructor for one object: returns immediately for NULL, otherwise calls
 * FUN_060b55e4(obj) and FUN_060b54b6(obj) (r4 = obj in both `bsr` delay
 * slots) and finally tail-jumps (`jmp @r3`) to FUN_060bbcac(obj + 40).
 * The pointer handed to the last call is staged in the 4-byte frame by
 * `mov r14,r4` / `add #12,r4` / `mov r4,r3` / `add #28,r3`. */
void FUN_060b5aa8(struct B5AE2Outer *obj)
{
    if (obj != 0) {
        u8 *p;
        FUN_060b55e4((u32 *)obj);
        FUN_060b54b6((u32 *)obj);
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
s32 FUN_060b5aea(struct B5AE2Outer *obj)
{
    u32 word;
    struct B5AE2Inner *inner = &obj->inner;

    gfs_get_file_info((u32 *)obj, 0, 0, 0, &word);

    if (inner->state != 4)
        return 0;
    if (FUN_060baa6a((u32 *)obj) == 0)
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
s32 FUN_060b5b3e(struct B5AE2Outer *object, s32 code)
{
    switch (code) {
    case 3:
        if (FUN_060b5ae2(object) == 1) {
            object->status = -24;
            return FUN_060b553a(-24);
        }
        break;
    case 5:
        object->status = -23;
        return FUN_060b553a(-23);
    case 6:
        object->status = -2;
        return FUN_060b553a(-2);
    case 7:
        object->status = -20;
        return FUN_060b553a(-20);
    case 8:
        object->status = -1;
        return FUN_060b553a(-1);
    case 9:
        object->status = -25;
        return FUN_060b553a(-25);
    default:
        object->status = 1;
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

static void scu_dma_end_common(u32 ch, u32 vec)
{
    int imask = get_imask();
    set_imask(15);
    ((volatile u8 *)0x060C46E8)[ch] = 0;
    (*(void (**)(u32, u32))0x06000300)(vec, ((u32 *)0x060C46D0)[ch]);
    (*(void (**)(u32, u32))0x06000310)(vec, ((u32 *)0x060C46DC)[ch]);
    ((volatile u8 *)0x060C46E8)[ch] = 0;
    set_imask(imask);
}

static void scu_dma_end_ch0(void) { scu_dma_end_common(0, 75); }
static void scu_dma_end_ch1(void) { scu_dma_end_common(1, 74); }
static void scu_dma_end_ch2(void) { scu_dma_end_common(2, 73); }

/* @func 0x060B5C24 DECOMPILED */
/* Selects a handler table and a parameter value based on the object type,
   then calls three functions to process the object and store results. */
void FUN_060b5c24(u32 ch)
{
    void (*handler_table)(void) = scu_dma_end_ch0;
    u32 param_value = 75;
    int imask;

    imask = get_imask();
    set_imask(15);

    switch (ch) {
    case 0:
        handler_table = scu_dma_end_ch0;
        param_value = 75;
        break;
    case 1:
        handler_table = scu_dma_end_ch1;
        param_value = 74;
        break;
    case 2:
        handler_table = scu_dma_end_ch2;
        param_value = 73;
        break;
    }

    ((u32 *)0x060C46D0)[ch] = (*(u32 (**)(u32))0x06000304)(param_value);
    ((u32 *)0x060C46DC)[ch] = (*(u32 (**)(u32))0x06000314)(param_value);
    ((u8 *)0x060C46E8)[ch] = 1;
    (*(void (**)(u32, void (*)(void)))0x06000300)(param_value, handler_table);
    (*(void (**)(u32, u32))0x06000310)(param_value, 0);
    *(vu32 *)(0x25FE0010 + ch * 32) = 0x101;

    set_imask(imask);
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

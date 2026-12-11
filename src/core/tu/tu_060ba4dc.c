/* Translation unit tu_060ba4dc (0x060BA4DC..0x060BAACC, 1520 bytes) */
#include "sh2.h"

extern s32 FUN_06055fbc(s32, s32, u32);
extern s32 FUN_060b4c60(s32, s32, s32, s32);
extern s32 FUN_06055f78(s32, s32, u32);

typedef struct {
    u32 f00;
    u32 f04;
    u8 f08;
    u8 f09;
    u8 f0a;
    u8 f0b;
    u8 pad[13];
    u8 f19;
} Rec060baa2e;

struct handler_rec_060baa84 {
    s32 (*fn0)(u32 *, u32, u32);
    void *(*fn)(u32 *, s32);
    s32 (*fn2)(u32, u32 *);
    u32 pad2;
};

#define TBL_060C5930 ((const struct handler_rec_060baa84 *)0x060C5930)
#define TAB_060C5930 ((void *const *)0x060C5930)

typedef s32 (*Handler_060baaa4)(u32 a0, u32 *ctx);

/* @func 0x060BA4DC DECOMPILED */
s32 FUN_060ba4dc(s32 *pDescriptor, s32 param5, s32 param6)
{
    s32 r;
    s32 offset;
    u32 chunk;
    u32 totalSize = (u32)param6;

    if (pDescriptor[0] == 0) {
        FUN_06055fbc(param5, 0, totalSize);
        return 0;
    }

    offset = pDescriptor[2];
    if (offset == -1 || offset >= 0x800) {
        r = FUN_060b4c60(pDescriptor[0], 1, pDescriptor[1], 0x800);
        if (r == 0x800) {
            pDescriptor[2] = 0;
        } else if (r < 0) {
            return r;
        } else {
            return -1;
        }
    }

    offset = pDescriptor[2];
    chunk = (u32)(0x800 - offset);
    if (chunk >= totalSize) {
        chunk = totalSize;
    }

    FUN_06055f78(param5, pDescriptor[1] + offset, chunk);
    pDescriptor[2] += (s32)chunk;
    if (chunk >= totalSize) {
        return 0;
    }

    totalSize -= chunk;
    r = FUN_060b4c60(pDescriptor[0], 1, pDescriptor[1], 0x800);
    if (r == 0x800) {
        FUN_06055f78(param5 + (s32)chunk, pDescriptor[1], totalSize);
        pDescriptor[2] = (s32)totalSize;
        return 0;
    } else if (r < 0) {
        return r;
    } else {
        return -1;
    }
}

/* @func 0x060BA5B0 DECOMPILED */
/* Reads one signed byte from handle `h` through FUN_060ba4dc(), stores the
 * returned byte count at *out and returns the sign-extended byte. */
s32 FUN_060ba5b0(s32 *h, u32 *out)
{
    s8 val;

    *out = (u32)FUN_060ba4dc(h, (s32)&val, 1);
    return val;
}

/* @func 0x060BA5CC DECOMPILED */
/* Halfword variant of FUN_060ba5b0: width 2, result sign-extended with
 * `mov.w` from the stack local. */
s32 FUN_060ba5cc(s32 *h, u32 *out)
{
    s16 val;

    *out = (u32)FUN_060ba4dc(h, (s32)&val, 2);
    return val;
}

/* @func 0x060BA5EC DECOMPILED */
/* Reads the two halfwords of a record with FUN_060ba4dc (12-byte frame, the
 * second output buffer at frame +8, the first at frame +0; r6 is the constant 2
 * and r4 the record pointer) and stores each return code through `err`:
 *
 *   r = FUN_060ba4dc(a, &hi, 2);  *err = r;  if (r != 0) return 0;
 *   r = FUN_060ba4dc(a, &lo, 2);  *err = r;  if (r != 0) return 0;
 *   return (s16)lo;                       (`mov.w` from the frame slot
 *                                          sign-extends, hence the signed
 *                                          return value)
 * The return code stores are `mov.l r0,@r14`, so `err` is a long pointer. */
s32 FUN_060ba5ec(s32 *a, u32 *err)
{
    s16 hi;
    s16 lo;

    *err = (u32)FUN_060ba4dc(a, (s32)&hi, 2);
    if (*err != 0)
        return 0;

    *err = (u32)FUN_060ba4dc(a, (s32)&lo, 2);
    if (*err != 0)
        return 0;

    return lo;
}

/* @func 0x060BA630 DECOMPILED */
/* Attaches a 4-byte record to the object and returns the record value.
 * The 12-byte frame keeps the argument at sp+4; the first lookup writes four
 * bytes to sp+8, the second writes four bytes to sp+0 (with the argument
 * reloaded from sp+4 in the jsr delay slot).  Both calls use size 4
 * (`mov #4,r6`).  A non-null result of either call returns 0; only when the
 * second lookup also reports success is the word at sp+0 returned. */
u32 FUN_060ba630(s32 *a, u32 *out)
{
    u32 hi;
    u32 lo;

    *out = (u32)FUN_060ba4dc(a, (s32)&hi, 4);
    if (*out != 0)
        return 0;

    *out = (u32)FUN_060ba4dc(a, (s32)&lo, 4);
    if (*out != 0)
        return 0;

    return lo;
}

/* @func 0x060BA674 DECOMPILED */
/* Word variant of FUN_060ba5b0: width 4, result reloaded with `mov.l` from
 * the stack local. */
u32 FUN_060ba674(s32 *h, u32 *out)
{
    u32 val;

    *out = (u32)FUN_060ba4dc(h, (s32)&val, 4);
    return val;
}

/* @func 0x060BA690 DECOMPILED */
/* Pumps one step of a byte-stream reader.
 *
 *   ctx[3]++ / ctx[4] is the position/limit pair, ctx[0] the source handle,
 *   ctx[1] the buffer, ctx[2] a word cleared when the stream ends, and *status
 *   the error word.
 *
 *   c = (u8)FUN_060ba5b0(ctx);      -- returns the next pending byte
 *   if (*status != 0) return 0;
 *   if (c != 0) return c;
 *   ctx[3] += 1;
 *   if (ctx[3] >= ctx[4]) return c;             -- `cmp/ge r3,r2` / `bf`
 *   r = FUN_060b4c60(ctx[0], ctx[1], 1, 0x800);
 *   if (r == 0x800) {                           -- end of stream
 *       ctx[2] = 0;
 *       c = (u8)FUN_060ba5b0(ctx);
 *       if (*status != 0) return 0;
 *       return c;
 *   }
 *   if (r < 0) *status = -1; else *status = r;
 *   return 0;
 *
 * The constants come from the inline half at 0x060BA742 (0x0800) and the
 * `mov #1,r5` before the call; ctx fields are word accesses at +0, +4, +8,
 * +12 and +16, hence the u32 array. */
s32 FUN_060ba690(s32 *ctx, s32 *status)
{
    u8 c;
    s32 r;

    c = (u8)FUN_060ba5b0(ctx, (u32 *)status);
    if (*status != 0)
        return 0;
    if (c != 0)
        return c;
    ctx[3] += 1;
    if (ctx[3] >= ctx[4])
        return c;
    r = FUN_060b4c60(ctx[0], 1, ctx[1], 0x800);
    if (r == 0x800) {
        ctx[2] = 0;
        c = (u8)FUN_060ba5b0(ctx, (u32 *)status);
        if (*status != 0)
            return 0;
        return c;
    }
    if (r > 0)
        *status = -1;
    else
        *status = r;
    return 0;
}

/* @func 0x060BA708 DECOMPILED */
/* Parses a single ISO-9660 / CD-ROM XA directory record from a stream into
 * a 26-byte directory entry buffer:
 *   +0x00 (u32): FAD (extent LBA + 150)
 *   +0x04 (u32): file size in bytes
 *   +0x08 (u8) : directory record length
 *   +0x09 (u8) : XA attributes (masked with 0xF8, or 0x80 if ISO dir flag set)
 *   +0x0A (u8) : file unit size
 *   +0x0B (u8) : interleave gap size
 *   +0x0C (u8[12]): normalized 8.3 filename
 *   +0x19 (u8) : XA file number (0 if no XA system-use area) */
s32 FUN_060ba708(s32 *stream, u8 *rec)
{
    s32 err;
    s32 pos;
    u8 *dot_ptr;
    u8  file_flags;
    s32 i;
    s32 flen;
    s32 limit;
    s8  ch;
    u8 *dst;

    dot_ptr = (u8 *)0;

    if (*stream == 0) {
        rec[8] = 0;
        return 0;
    }

    rec[8] = (u8)FUN_060ba690(stream, &err);
    if (err != 0) {
        return err;
    }
    if (rec[8] == 0) {
        return 0;
    }

    /* Skip extended attribute record length */
    FUN_060ba5b0(stream, (u32 *)&err);
    if (err != 0) {
        return err;
    }

    /* Location of extent (LBA + 150 = FAD) */
    *(u32 *)(rec + 0) = FUN_060ba630(stream, (u32 *)&err) + 150;
    if (err != 0) {
        return err;
    }

    /* Data length */
    *(u32 *)(rec + 4) = FUN_060ba630(stream, (u32 *)&err);
    if (err != 0) {
        return err;
    }

    /* Skip 7-byte recording date and time */
    for (i = 0; i < 7; i++) {
        FUN_060ba5b0(stream, (u32 *)&err);
        if (err != 0) {
            return err;
        }
    }

    /* File flags */
    file_flags = (u8)FUN_060ba5b0(stream, (u32 *)&err);
    if (err != 0) {
        return err;
    }

    /* File unit size */
    rec[10] = (u8)FUN_060ba5b0(stream, (u32 *)&err);
    if (err != 0) {
        return err;
    }

    /* Interleave gap size */
    rec[11] = (u8)FUN_060ba5b0(stream, (u32 *)&err);
    if (err != 0) {
        return err;
    }

    /* Skip volume sequence number */
    FUN_060ba5ec(stream, (u32 *)&err);
    if (err != 0) {
        return err;
    }

    /* Length of file identifier */
    ch = (s8)FUN_060ba5b0(stream, (u32 *)&err);
    if (err != 0) {
        return err;
    }
    flen = (s32)(u8)ch;
    pos = flen + 33;

    /* Copy up to 8 characters of the base name (stopping at ';' or '.') */
    dst = rec + 12;
    i = 0;
    limit = (flen > 8) ? 8 : flen;
    while (i < limit) {
        ch = (s8)FUN_060ba5b0(stream, (u32 *)&err);
        if (err != 0) {
            return err;
        }
        i++;
        if (ch == ';') {
            break;
        }
        *dst++ = (u8)ch;
        if (ch == '.') {
            dot_ptr = dst;
            break;
        }
    }

    if (ch == ';') {
        /* Skip remaining version number bytes */
        while (i < flen) {
            FUN_060ba5b0(stream, (u32 *)&err);
            if (err != 0) {
                return err;
            }
            i++;
        }
    } else {
        /* If '.' was not yet reached, scan forward until '.' */
        if (ch != '.') {
            while (i < flen) {
                ch = (s8)FUN_060ba5b0(stream, (u32 *)&err);
                if (err != 0) {
                    return err;
                }
                i++;
                if (ch == '.') {
                    *dst++ = (u8)ch;
                    dot_ptr = dst;
                    break;
                }
            }
        }

        /* Copy extension characters up to ';' */
        while (i < flen) {
            ch = (s8)FUN_060ba5b0(stream, (u32 *)&err);
            if (err != 0) {
                return err;
            }
            i++;
            if (ch == ';') {
                while (i < flen) {
                    FUN_060ba5b0(stream, (u32 *)&err);
                    if (err != 0) {
                        return err;
                    }
                    i++;
                }
                break;
            }
            if ((s32)(dst - dot_ptr) <= 3 && (s32)(dst - (rec + 12)) < 12) {
                *dst++ = (u8)ch;
            }
        }
    }

    if ((s32)(dst - (rec + 12)) < 12) {
        *dst = 0;
    }

    /* Skip padding byte when file identifier length is even */
    if (((flen + 1) & 1) != 0) {
        FUN_060ba5b0(stream, (u32 *)&err);
        if (err != 0) {
            return err;
        }
        pos++;
    }

    /* Translate ISO-9660 special directory identifiers 0x00 -> "." and 0x01 -> ".." */
    if (rec[12] == 0) {
        rec[12] = '.';
        rec[13] = '\0';
    } else if (rec[12] == 1) {
        rec[12] = '.';
        rec[13] = '.';
        rec[14] = '\0';
    }

    /* Parse optional CD-ROM XA system use fields */
    if (pos < (s32)rec[8]) {
        FUN_060ba674(stream, (u32 *)&err);
        if (err != 0) {
            return err;
        }
        rec[9] = (u8)((u8)FUN_060ba5b0(stream, (u32 *)&err) & 0xF8);
        if (err != 0) {
            return err;
        }
        FUN_060ba5b0(stream, (u32 *)&err);
        if (err != 0) {
            return err;
        }
        FUN_060ba5cc(stream, (u32 *)&err);
        if (err != 0) {
            return err;
        }
        rec[25] = (u8)FUN_060ba5b0(stream, (u32 *)&err);
        if (err != 0) {
            return err;
        }
        for (i = pos + 9; i < (s32)rec[8]; i++) {
            FUN_060ba5b0(stream, (u32 *)&err);
            if (err != 0) {
                return err;
            }
        }
    } else {
        rec[9] = (u8)(((file_flags & 2) != 0) ? 0x80 : 0);
        rec[25] = 0;
    }

    return 0;
}

/* @func 0x060BAA2E DECOMPILED */
/* Field-wise structure copy: two leading words verbatim, then four
 * single bytes that the original permutes (src+25 -> dst+10, src+9 -> dst+11,
 * src+10 -> dst+8, src+11 -> dst+9).  The permutation is hard evidence from
 * the offsets; the meaning of the bytes is unknown. */
void FUN_060baa2e(Rec060baa2e *dst, const Rec060baa2e *src)
{
    dst->f00 = src->f00;
    dst->f04 = src->f04;
    dst->f0a = src->f19;
    dst->f0b = src->f09;
    dst->f08 = src->f0a;
    dst->f09 = src->f0b;
}

/* @func 0x060BAA6A DECOMPILED */
/* Dispatch through the handler table at 0x060C5930 (High Work RAM): entry
 * index is the word at p+0x28 (loaded as *(p+0xC+0x1C)), stride 16 bytes.
 * The selected entry is called with (p+0xC, 0xFFFF, 0) and the jump is a tail
 * call - sp is restored in the `jmp @r0` delay slot. */
s32 FUN_060baa6a(u8 *p)
{
    u32 *inner = (u32 *)(p + 12);
    u32 idx = inner[7];

    return TBL_060C5930[idx].fn0(inner, 0x0000FFFF, 0);
}

/* @func 0x060BAA84 DECOMPILED */
void *FUN_060baa84(u32 obj, s32 nsct)
{
    u32 *inner = (u32 *)(obj + 12);
    u32 state = inner[7];

    return TBL_060C5930[state].fn(inner, nsct);
}

/* @func 0x060BAAA4 DECOMPILED */
/* Tail-dispatches through entry [ *(u32 *)(a1+0x1C) ] of the table at
 * 0x060C5930, calling its +8 field with (a0, a1+0x1C).  The index is not
 * bounds-checked. */
s32 FUN_060baaa4(u32 a0, u8 *a1)
{
    u32 idx = *(u32 *)(a1 + 0x1C);

    return ((Handler_060baaa4)(*(void *const *)((const u8 *)TAB_060C5930 + idx * 16 + 8)))(a0, (u32 *)(a1 + 0x1C));
}

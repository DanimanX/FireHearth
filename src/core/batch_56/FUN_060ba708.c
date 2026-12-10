/* ROM 0x060BA708 */
// @func 0x060BA708 DECOMPILED
#include "sh2.h"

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

extern u8  FUN_060ba690(u32 *stream, s32 *err);
extern s32 FUN_060ba5b0(u32 *stream, s32 *err);
extern s32 FUN_060ba5cc(u32 *stream, s32 *err);
extern s32 FUN_060ba5ec(u32 *stream, s32 *err);
extern u32 FUN_060ba630(u32 *stream, s32 *err);
extern s32 FUN_060ba674(u32 *stream, s32 *err);

s32 FUN_060ba708(u32 *stream, u8 *rec)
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

    rec[8] = FUN_060ba690(stream, &err);
    if (err != 0) {
        return err;
    }
    if (rec[8] == 0) {
        return 0;
    }

    /* Skip extended attribute record length */
    FUN_060ba5b0(stream, &err);
    if (err != 0) {
        return err;
    }

    /* Location of extent (LBA + 150 = FAD) */
    *(u32 *)(rec + 0) = FUN_060ba630(stream, &err) + 150;
    if (err != 0) {
        return err;
    }

    /* Data length */
    *(u32 *)(rec + 4) = FUN_060ba630(stream, &err);
    if (err != 0) {
        return err;
    }

    /* Skip 7-byte recording date and time */
    for (i = 0; i < 7; i++) {
        FUN_060ba5b0(stream, &err);
        if (err != 0) {
            return err;
        }
    }

    /* File flags */
    file_flags = (u8)FUN_060ba5b0(stream, &err);
    if (err != 0) {
        return err;
    }

    /* File unit size */
    rec[10] = (u8)FUN_060ba5b0(stream, &err);
    if (err != 0) {
        return err;
    }

    /* Interleave gap size */
    rec[11] = (u8)FUN_060ba5b0(stream, &err);
    if (err != 0) {
        return err;
    }

    /* Skip volume sequence number */
    FUN_060ba5ec(stream, &err);
    if (err != 0) {
        return err;
    }

    /* Length of file identifier */
    ch = (s8)FUN_060ba5b0(stream, &err);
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
        ch = (s8)FUN_060ba5b0(stream, &err);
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
            FUN_060ba5b0(stream, &err);
            if (err != 0) {
                return err;
            }
            i++;
        }
    } else {
        /* If '.' was not yet reached, scan forward until '.' */
        if (ch != '.') {
            while (i < flen) {
                ch = (s8)FUN_060ba5b0(stream, &err);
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
            ch = (s8)FUN_060ba5b0(stream, &err);
            if (err != 0) {
                return err;
            }
            i++;
            if (ch == ';') {
                while (i < flen) {
                    FUN_060ba5b0(stream, &err);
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
        FUN_060ba5b0(stream, &err);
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
        FUN_060ba674(stream, &err);
        if (err != 0) {
            return err;
        }
        rec[9] = (u8)((u8)FUN_060ba5b0(stream, &err) & 0xF8);
        if (err != 0) {
            return err;
        }
        FUN_060ba5b0(stream, &err);
        if (err != 0) {
            return err;
        }
        FUN_060ba5cc(stream, &err);
        if (err != 0) {
            return err;
        }
        rec[25] = (u8)FUN_060ba5b0(stream, &err);
        if (err != 0) {
            return err;
        }
        for (i = pos + 9; i < (s32)rec[8]; i++) {
            FUN_060ba5b0(stream, &err);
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

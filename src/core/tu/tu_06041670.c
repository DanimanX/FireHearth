/* Translation unit tu_06041670 (0x06041670..0x06041A3C, 972 bytes)
 *
 * Window/dialog slot management (8 x 24-byte slots at 0x060A6C10..0x060A6CD0,
 * with slot 7 at 0x060A6CB8 and active flag at 0x060A6CD0).
 * Includes two unlisted retail helper functions at 0x06041698 (38B) and
 * 0x060418E6 (48B) for exact literal-pool alignment.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_06041670  (40B): MATCHING (byte-identical)
 *   - FUN_060416be   (6B): MATCHING (byte-identical)
 *   - FUN_060416c4 (442B): DECOMPILED (PARTIAL 82% of 220 insns; external
 *                          calls to 0x06041572/0x0604154E/0x0604158A use
 *                          indirect jsr instead of retail intra-object bsr)
 *   - FUN_060418ac  (58B): DECOMPILED (PARTIAL 97%, mnem 100% of 29 insns;
 *                          r3 vs r0 for slot->f14 null check + pool offset)
 *   - FUN_06041916  (34B): DECOMPILED (CLOSE 100% of 17 insns; second pool
 *                          displacement shifted by external call literals)
 *   - FUN_06041938  (60B): DECOMPILED (CLOSE 100% of 30 insns; second pool
 *                          displacement shifted by external call literals)
 *   - FUN_06041974  (68B): DECOMPILED (PARTIAL 94% of 34 insns; reloads
 *                          slot->f14 before f03 store)
 *   - FUN_060419b8  (52B): DECOMPILED (PARTIAL 96% of 26 insns; reloads
 *                          slot->f14 in jsr delay slot instead of nop)
 *   - FUN_060419ec  (40B): DECOMPILED (PARTIAL 70% of 20 insns; external
 *                          calls to 0x06041A3C/0x0604154E use jsr/jmp
 *                          instead of retail bsr/bra)
 */
#include "sh2.h"

extern void FUN_06005b24(void);
extern void FUN_06006b20(void);
extern void FUN_0603fede(void);
extern void FUN_06040044(void);
extern void FUN_0604010a(void);
extern void FUN_06040200(void);
extern void FUN_06040710(void);
extern void FUN_06040cca(void);
extern void FUN_0604154e(void);
extern void FUN_06041572(void);
extern void FUN_0604158a(void);
extern void FUN_06041a3c(void);

typedef struct {
    s16 x;
    s16 y;
} Point_06041670;

typedef struct {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
} Rect_06041670;

typedef struct {
    u8            pad00[3]; /* +0x00 */
    s8            f03;      /* +0x03 */
    Rect_06041670 r[2];     /* +0x04 */
    u8            pad14[14];/* +0x14 */
    u8            f22;      /* +0x22 */
} WinObj_06041670;

typedef struct {
    s16              f00; /* +0x00 */
    s16              f02; /* +0x02 */
    s8               f04; /* +0x04 */
    s8               f05; /* +0x05 */
    Point_06041670   p[2];/* +0x06 */
    s16              f0e; /* +0x0E */
    void            *f10; /* +0x10 */
    WinObj_06041670 *f14; /* +0x14 */
} Slot_06041670;

#define G_060A6C10  ((Slot_06041670 *)0x060A6C10)
#define G_060A6CB8  ((Slot_06041670 *)0x060A6CB8)
#define G_060A6CD0  (*(s8 *)0x060A6CD0)
#define G_060A1454  (*(s8 *)0x060A1454)
#define G_060A48F3  (*(s8 *)0x060A48F3)
#define G_060A48F9  (*(s8 *)0x060A48F9)
#define G_060A48FA  (*(s8 *)0x060A48FA)
#define G_060BFBD6  ((void *)0x060BFBD6)
#define G_060BFBCC  (*(s16 *)0x060BFBCC)

#define SLOT_AT(idx) ((Slot_06041670 *)((u8 *)0x060A6C10 + (u8)((idx) * 24)))

#define CALL_06005B24 ((void (*)(void))(void *)FUN_06005b24)
#define CALL_06006B20 ((void (*)(void *))(void *)FUN_06006b20)
#define CALL_0603FEDE ((WinObj_06041670 *(*)(s16, s16, s16, s16, s32, void *))(void *)FUN_0603fede)
#define CALL_06040044 ((void (*)(WinObj_06041670 *))(void *)FUN_06040044)
#define CALL_0604010A ((void (*)(WinObj_06041670 *))(void *)FUN_0604010a)
#define CALL_06040200 ((void (*)(WinObj_06041670 *))(void *)FUN_06040200)
#define CALL_06040710 ((void (*)(WinObj_06041670 *, s16))(void *)FUN_06040710)
#define CALL_06040CCA ((void (*)(WinObj_06041670 *, s8))(void *)FUN_06040cca)
#define CALL_0604154E ((void (*)(void))(void *)FUN_0604154e)
#define CALL_06041572 ((void (*)(Slot_06041670 *))(void *)FUN_06041572)
#define CALL_0604158A ((void (*)(s16))(void *)FUN_0604158a)
#define CALL_06041A3C ((void (*)(s32))(void *)FUN_06041a3c)

void FUN_06041916(s32 idx, s16 x0, s16 y0, s16 x1, s16 y1);
void FUN_06041974(s32 idx);

/* ROM 0x06041670 */
// @func 0x06041670 MATCHING
void FUN_06041670(s16 a, void *b)
{
    G_060A6CB8->f02 = a;
    G_060A6CB8->f04 = 0;
    G_060A6CB8->f10 = b;
    G_060A6CB8->p[0].x = 24;
    G_060A6CB8->p[0].y = 0x90;
    G_060A6CB8->p[1].x = 0x127;
    G_060A6CB8->p[1].y = 0xCF;
    G_060A6CB8->f14 = 0;
    G_060A6CD0 = 1;
}

/* Unlisted retail helper at ROM 0x06041698 */
void FUN_06041698(s16 a, void *b)
{
    G_060A6CB8->f02 = a;
    G_060A6CB8->f04 = 0;
    G_060A6CB8->f10 = b;
    G_060A6CB8->p[0].x = 24;
    G_060A6CB8->p[0].y = 0xA0;
    G_060A6CB8->p[1].x = 0x127;
    G_060A6CB8->p[1].y = 0xCF;
    G_060A6CB8->f14 = 0;
    G_060A6CB8->f05 = 0;
}

/* ROM 0x060416BE */
// @func 0x060416BE MATCHING
s32 FUN_060416be(void)
{
    return G_060A6CD0;
}

/* ROM 0x060416C4 */
// @func 0x060416C4 DECOMPILED
void FUN_060416c4(void)
{
    s32 i;
    Slot_06041670 *s = G_060A6C10;

    for (i = 0; i < 8; i++, s++) {
        if (s->f04 == 0 && s->f02 >= 0) {
            CALL_06005B24();
            G_060A1454 = 1;
            s->f14 = CALL_0603FEDE(s->p[0].x, s->p[0].y, s->p[1].x, s->p[1].y, 1, s->f10);
            CALL_06040CCA(s->f14, s->f05);
            CALL_06040710(s->f14, s->f00 = s->f02);
            CALL_06040044(s->f14);
            G_060A6CD0 = 0;
            CALL_06041572(s);
            if (G_060A48FA != 127) {
                G_060A1454 = 0;
            }
        }

        if (s->f04 > 0) {
            WinObj_06041670 *p = s->f14;
            switch (s->f04 & 0x7F) {
            case 1:
                s->f14 = CALL_0603FEDE(s->p[0].x, s->p[0].y, s->p[1].x, s->p[1].y, 2, s->f10);
                CALL_06040CCA(s->f14, s->f05);
                s->f14->f22 = 1;
                s->f04 = 3;
                break;
            case 2:
                {
                    s16 v = s->f02;
                    if (v != s->f00) {
                        if (v >= 0) {
                            p->f03 = 0;
                            s->f04 = 2;
                        } else {
                            s->f04 = 3;
                        }
                        CALL_06040200(s->f14);
                        CALL_06040710(s->f14, s->f00 = s->f02);
                        if (s->f14->f03 == 1) {
                            s->f00 = -1;
                        }
                        s->f14->f03 = 0;
                    }
                }
                break;
            case 3:
            case 4:
                break;
            case 5:
                p->r[1].x0 = p->r[0].x0 = s->p[0].x + 8;
                s->f14->r[1].y0 = s->f14->r[0].y0 = s->p[0].y + 8;
                s->f14->r[1].x1 = s->f14->r[0].x1 = s->p[1].x - 8;
                s->f14->r[1].y1 = s->f14->r[0].y1 = s->p[1].y - 8;
                break;
            }
        }

        s->f04 &= 0x7F;
    }

    if (G_060A48F3 == 2) {
        for (i = 0; i < 5; i++) {
            CALL_06005B24();
        }
        CALL_06006B20(G_060BFBD6);
        CALL_0604154E();
        CALL_0604158A(G_060BFBCC);
        G_060A48F3 = 0;
    }
}

/* ROM 0x060418AC */
// @func 0x060418AC DECOMPILED
void FUN_060418ac(s32 idx, s16 x0, s16 y0, s16 x1, s16 y1, void *data)
{
    Slot_06041670 *s = SLOT_AT(idx);

    if (s->f14 == 0) {
        s->f04 = 1;
    } else {
        s->f04 = 5;
    }
    FUN_06041916(idx, x0, y0, x1, y1);
    s->f10 = data;
}

/* Unlisted retail helper at ROM 0x060418E6 */
void FUN_060418e6(s32 idx, s16 x0, s16 y0, s16 x1, s16 y1)
{
    Slot_06041670 *s = SLOT_AT(idx);

    FUN_06041916(idx, x0, y0, x1, y1);
    s->f04 = 5;
}

/* ROM 0x06041916 */
// @func 0x06041916 DECOMPILED
void FUN_06041916(s32 idx, s16 x0, s16 y0, s16 x1, s16 y1)
{
    Slot_06041670 *s = SLOT_AT(idx);

    s->p[0].x = x0;
    s->p[0].y = y0;
    s->p[1].x = x1;
    s->p[1].y = y1;
}

/* ROM 0x06041938 */
// @func 0x06041938 DECOMPILED
void FUN_06041938(s32 idx, s16 val)
{
    Slot_06041670 *s = SLOT_AT(idx);

    if (s->f04 >= 0 && s->f00 != val) {
        FUN_06041974(idx);
        s->f02 = val;
        s->f04 = 2;
    }
}

/* ROM 0x06041974 */
// @func 0x06041974 DECOMPILED
void FUN_06041974(s32 idx)
{
    Slot_06041670 *s = SLOT_AT(idx);

    if (s->f14 != 0) {
        if (s->f04 == 2) {
            s->f14->f03 = 1;
        } else {
            s->f14->f03 = 0;
        }
        CALL_0604010A(s->f14);
        s->f04 |= 0x80;
        s->f00 = -1;
        s->f02 = -1;
    }
}

/* ROM 0x060419B8 */
// @func 0x060419B8 DECOMPILED
void FUN_060419b8(s32 idx, s8 val)
{
    Slot_06041670 *s = SLOT_AT(idx);

    if (s->f14 != 0) {
        CALL_06040CCA(s->f14, val);
    }
    s->f05 = val;
}

/* ROM 0x060419EC */
// @func 0x060419EC DECOMPILED
void FUN_060419ec(void)
{
    s32 i;

    G_060A48F9 = 1;
    for (i = 0; i < 8; i++) {
        CALL_06041A3C(i);
    }
    CALL_0604154E();
}

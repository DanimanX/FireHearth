/* Translation unit tu_0604ebc0 (0x0604EBC0..0x0604ECB0, 240 bytes)
 *
 * Palette/color-flag updater and child-element spawner.
 *
 * Note: In the retail binary, the literal pool at 0x0604EC90..0x0604ECB0 also
 * holds 1 word (0x00BC) and 3 longs (0x06009E32, 0x06007FFC, 0x0600A3AC)
 * belonging to an unindexed function immediately preceding 0x0604EBC0.
 * Because those 14 bytes precede this TU's pool entries in retail, PC-relative
 * pool displacements in FUN_0604ebc0 and FUN_0604ec3a are shifted relative to
 * a standalone 2-function TU, preventing byte-exact MATCHING here.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_0604ebc0 (122B): exact retail size and 97% instruction match
 *     (identical loop unrolling and body; only tail-call `lds.l`/`mov.l` order
 *     and pool displacements differ).
 *   - FUN_0604ec3a (86B): identical loop body; SHC hoists the initial
 *     `obj->ff5 > 0` guard instead of branching to the bottom test.
 */
#include "sh2.h"

extern void FUN_06007ac8(void);
extern void FUN_06007f60(void);

typedef struct {
    s16 f00;
    s16 f02;
    u16 *words;
} SubRec_0604ebc0;

typedef struct {
    u8 pad[20];
    SubRec_0604ebc0 *sub;
} Entry_0604ebc0;

typedef struct {
    u8 pad0[12];
    s8 f0c;
    u8 pad1[175];
    u32 fbc;
    Entry_0604ebc0 *fc0;
    u8 pad2[40];
    u16 fec;
    u8 pad3[2];
    void *ff0;
    s8 ff4;
    s8 ff5;
} Obj_0604ebc0;

#define CALL_06007AC8 ((void (*)(s32, s32, u16 *))(void *)FUN_06007ac8)
#define CALL_06007F60 ((Obj_0604ebc0 *(*)(Obj_0604ebc0 *))(void *)FUN_06007f60)

/* ROM 0x0604EBC0 */
// @func 0x0604EBC0 DECOMPILED
void FUN_0604ebc0(Obj_0604ebc0 *p)
{
    SubRec_0604ebc0 *s = p->fc0->sub;
    u16 *w;
    s32 i;

    w = s->words;
    for (i = 6; i > 0; i--)
        *w++ |= 0x8000;
    CALL_06007AC8(s->f00 << 4, s->f02, s->words);

    s++;

    w = s->words;
    for (i = 6; i > 0; i--)
        *w++ |= 0x8000;
    CALL_06007AC8(s->f00 << 4, s->f02, s->words);
}

/* ROM 0x0604EC3A */
// @func 0x0604EC3A DECOMPILED
void FUN_0604ec3a(Obj_0604ebc0 *obj)
{
    s32 i;

    for (i = 0; i < obj->ff5; i++) {
        Obj_0604ebc0 *e = CALL_06007F60(obj);

        e->f0c = 0;
        e->ff4 = obj->ff4;
        e->ff5 = 0;
        e->fec = (u16)((i + 1) * 20);
        e->ff0 = obj;
        e->fbc = 0;
    }
}

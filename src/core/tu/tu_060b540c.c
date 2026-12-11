/* Translation unit tu_060b540c (0x060B540C..0x060B5578, 364 bytes)
 *
 * Sega GFS manager helpers (libgfs, compiled in retail with older SHC 3.x):
 * directory scan, file slot allocation/free, active access teardown, and
 * error-status reporting.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060b540c  (98B): DECOMPILED (78% of 49 insns; SHC 5.0r32 inverts the
 *                          for-loop and simplifies the bit-0 test)
 *   - FUN_060b546e  (58B): DECOMPILED (53% of 29 insns; loop_cond goto avoids
 *                          SHC 5.0r32 loop inversion; inline literal pool differs)
 *   - FUN_060b54b6   (6B): MATCHING (6 bytes, byte-exact)
 *   - FUN_060b54be (124B): DECOMPILED (82% of 62 insns; SHC 5.0r32 CSEs the
 *                          0xA8/0xB4 offset loads across branches)
 *   - FUN_060b553a  (46B): DECOMPILED (87% of 23 insns; identical ops, minor
 *                          prologue/epilogue scheduling differences)
 */
#include "sh2.h"

extern u32 FUN_060ba2ee(s32 i, u32 arg);
extern u32 FUN_060ba302(s32 i, u32 arg);
extern void FUN_060bab66(void *p, s32 arg);

typedef struct {
    u32 type;
    s32 count;
    u32 arg;
} DirTbl;

typedef struct {
    u32 f00;
    void (*fn)(void *sub, s32 flag);
    u32 f08;
    u32 f0c;
} DevTblEntry;

typedef struct {
    u32 pad0[7];        /* +0x00..+0x1B */
    s32 dev_id;         /* +0x1C */
    u32 pad1[12];       /* +0x20..+0x4F */
    u32 f50;            /* +0x50 */
    u32 f54;            /* +0x54 */
    u32 f58;            /* +0x58 */
} FileSub;

typedef struct {
    u32 used;           /* +0x00 */
    u32 f04;            /* +0x04 */
    u32 f08;            /* +0x08 */
    FileSub sub;        /* +0x0C */
    u8  pad[0xA8 - 0x0C - sizeof(FileSub)];
} FileSlot;

typedef struct {
    void (*handler)(u32 context, s32 value); /* +0x00 */
    u32 context;                             /* +0x04 */
    s32 value;                               /* +0x08 */
} ErrStat;

typedef struct {
    s32 max_slots;      /* +0x00 */
    DevTblEntry tbl[10];/* +0x04..+0xA3 */
    u32 pad_a4;         /* +0xA4 */
    void *cur_file;     /* +0xA8 */
    u32 pad_ac[2];      /* +0xAC..+0xB3 */
    void *cur_trans;    /* +0xB4 */
    ErrStat err;        /* +0xB8..+0xC3 */
    u8  pad_c4[0x0C60 - 0xC4];
    FileSlot slots[1];  /* +0x0C60 */
} GfsMgr;

#define G_MGR (*(GfsMgr **)0x060C46C8)

/* ROM 0x060B540C */
// @func 0x060B540C DECOMPILED
s32 FUN_060b540c(DirTbl *p)
{
    s32 index;
    u32 r;

    for (index = 0; index < p->count; index++) {
        if (p->type == 0) {
            r = FUN_060ba2ee(index, p->arg);
        } else {
            r = FUN_060ba302(index, p->arg);
        }
        if ((r & 1) != 0) {
            break;
        }
    }

    if (index > p->count) {
        return 0;
    }
    return index + 1;
}

/* ROM 0x060B546E */
// @func 0x060B546E DECOMPILED
FileSlot *FUN_060b546e(void)
{
    FileSlot *slot;
    s32 i;

    slot = G_MGR->slots;
    i = 0;
    goto loop_cond;
    do {
        if (slot->used == 0) {
            break;
        }
        slot++;
        i++;
    loop_cond:;
    } while (i < G_MGR->max_slots);

    if (i == G_MGR->max_slots) {
        slot = (FileSlot *)0;
    } else {
        slot->used = 1;
    }
    return slot;
}

/* ROM 0x060B54B6 */
// @func 0x060B54B6 MATCHING
void FUN_060b54b6(u32 *p)
{
    *p = 0;
}

/* ROM 0x060B54BE */
// @func 0x060B54BE DECOMPILED
void FUN_060b54be(FileSlot *p)
{
    FileSub *sub = &p->sub;
    DevTblEntry *entry;

    if (G_MGR->cur_file == p || G_MGR->cur_file == (void *)0) {
        G_MGR->cur_file = (void *)0;
        entry = &G_MGR->tbl[sub->dev_id];
        entry->fn(sub, 1);
        sub->f50 = 0;
        sub->f58 = 0;
    }

    if (G_MGR->cur_trans == p) {
        G_MGR->cur_trans = (void *)0;
        FUN_060bab66(p, -1);
    }
}

/* ROM 0x060B553A */
// @func 0x060B553A DECOMPILED
s32 FUN_060b553a(s32 value)
{
    ErrStat *d = &G_MGR->err;

    d->value = value;
    if (value != 0 && d->handler != 0) {
        d->handler(d->context, value);
    }
    return value;
}

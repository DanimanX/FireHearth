/* Translation unit tu_06008cce (0x06008CCE..0x06009108, 1082 bytes) */
#include "sh2.h"

typedef struct {
    s16 id;              /* +0x00 (0) */
    s16 x;               /* +0x02 (2) */
    s16 y;               /* +0x04 (4) */
    u8 bf_type : 2;      /* +0x06 bits 7..6 */
    u8 bf_flag : 1;      /* +0x06 bit 5 */
    u8 bf2     : 2;      /* +0x06 bits 4..3 */
    u8 bf3     : 2;      /* +0x06 bits 2..1 */
    u8 bf_pad6 : 1;      /* +0x06 bit 0 */
    s8 bf4     : 5;      /* +0x07 bits 7..3 */
    u8 bf_pad7 : 3;      /* +0x07 bits 2..0 */
    s8 f08;              /* +0x08 (8) */
    s8 f09;              /* +0x09 (9) */
    s16 f0a;             /* +0x0A (10) */
} Entry8C;

typedef struct {
    u8 pad00[4];
    u32 f04;             /* +0x04 (4) */
    s8 f08;              /* +0x08 (8) */
    s8 f09;              /* +0x09 (9) */
    s8 f0a;              /* +0x0A (10) */
    s8 f0b;              /* +0x0B (11) */
    s8 f0c;              /* +0x0C (12) */
    s8 f0d;              /* +0x0D (13) */
    s8 f0e;              /* +0x0E (14) */
    s8 f0f;              /* +0x0F (15) */
    s8 f10;              /* +0x10 (16) */
    s8 f11;              /* +0x11 (17) */
    s8 f12;              /* +0x12 (18) */
    s8 f13;              /* +0x13 (19) */
    s8 f14;              /* +0x14 (20) */
} ObjDef;

typedef struct {
    u16 f00;             /* +0x00 (0) */
    s16 f02;             /* +0x02 (2) */
    const void *f04;     /* +0x04 (4) */
} PalEnt;

typedef struct {
    u8 pad00[16];
    u8 f10;              /* +0x10 (16) */
    s8 f11;              /* +0x11 (17) */
    u8 pad12;
    s8 f13;              /* +0x13 (19) */
    PalEnt *f14;         /* +0x14 (20) */
} ResDef;

typedef struct {
    u8 pad00[22];
    s16 f16;             /* +0x16 (22) */
    s8 f18;              /* +0x18 (24) */
    u8 pad19[3];
    s32 x;               /* +0x1C (28) */
    s32 y;               /* +0x20 (32) */
    u8 pad24[46];
    s16 f52;             /* +0x52 (82) */
    s8 f54;              /* +0x54 (84) */
    u8 pad55[11];
    s8 f60;              /* +0x60 (96) */
    u8 pad61[31];
    u16 flags0;          /* +0x80 (128) */
    u8 pad82[4];
    u8 f86;              /* +0x86 (134) */
    u8 f87;              /* +0x87 (135) */
    u8 pad88;
    s8 f89;              /* +0x89 (137) */
    s8 f8a;              /* +0x8A (138) */
    s8 f8b;              /* +0x8B (139) */
    s8 f8c;              /* +0x8C (140) */
    s8 f8d;              /* +0x8D (141) */
    s8 f8e;              /* +0x8E (142) */
    s8 f8f;              /* +0x8F (143) */
    s8 f90;              /* +0x90 (144) */
    s8 f91;              /* +0x91 (145) */
    u8 pad92;
    s8 f93;              /* +0x93 (147) */
    s8 f94;              /* +0x94 (148) */
    s8 f95;              /* +0x95 (149) */
    s16 f96;             /* +0x96 (150) */
    s8 f98;              /* +0x98 (152) */
    s8 f99;              /* +0x99 (153) */
    u8 pad9a[8];
    s8 fa2;              /* +0xA2 (162) */
    s8 fa3;              /* +0xA3 (163) */
    s8 fa4;              /* +0xA4 (164) */
    u8 pada5[23];
    Entry8C *fbc;        /* +0xBC (188) */
    ResDef *fc0;         /* +0xC0 (192) */
    u32 fc4;             /* +0xC4 (196) */
    u32 fc8;             /* +0xC8 (200) */
    u8 padcc[32];
    s16 fec;             /* +0xEC (236) */
    s16 fee;             /* +0xEE (238) */
    s32 ff0;             /* +0xF0 (240) */
} Actor8C;

extern void     FUN_0600801a(void);
extern s8       FUN_06027dd8(void);
extern s8       FUN_06009412(s16 x, s16 y);
extern Actor8C *FUN_06008632(Entry8C *entry);
extern ObjDef  *FUN_060088c4(s16 id);
extern Actor8C *FUN_06007ccc(u32 arg0, s8 arg1);
extern ResDef  *FUN_060091a2(s16 id);
extern void     FUN_06009108(Actor8C *actor, ResDef *res);
extern void     FUN_06007ae8(s32 dst_off, s32 count, const void *src);
extern void     FUN_06042e00(void *msg);
extern void     FUN_06042e04(void);

void FUN_06008edc(Actor8C *actor, Entry8C *entry, ObjDef *obj);

/* @func 0x06008CCE DECOMPILED */
void FUN_06008cce(void)
{
    Entry8C *entry;
    s8 cur_zone;
    s8 cur_state;
    s8 zone;
    Actor8C *existing;
    Actor8C *actor;
    ObjDef *obj;
    ResDef *res;
    s16 pal_idx;
    s16 pal_start;
    s32 i;
    PalEnt *pal_ent;
    u8 pal_val;

    FUN_0600801a();

    entry = ((Entry8C **)0x06057B60)[*(s16 *)0x060BFBCC];
    if (entry == (Entry8C *)0) {
        return;
    }

    cur_zone = *(s8 *)0x060A1479;
    cur_state = FUN_06027dd8();

    while (entry->id >= 0) {
        zone = FUN_06009412(entry->x, entry->y);

        if (entry->bf_type == 2) {
            entry++;
            continue;
        }
        if (entry->bf_type == 3 && cur_state != entry->f09) {
            entry++;
            continue;
        }

        if (entry->bf_type == 1) {
            if (*(s8 *)0x060A1430 != 0) {
                if ((s32)entry->bf_flag != (s32)(*(Actor8C **)0x060A481C)->f60) {
                    entry++;
                    continue;
                }
            }
            existing = FUN_06008632(entry);
        } else {
            existing = (Actor8C *)0;
        }

        if (zone != cur_zone && existing == (Actor8C *)0) {
            entry++;
            continue;
        }

        if (*(s8 *)0x060A1430 != 0) {
            if ((s32)entry->bf_flag != (s32)(*(Actor8C **)0x060A481C)->f60) {
                entry++;
                continue;
            }
        }

        if (existing == (Actor8C *)0) {
            obj = FUN_060088c4(entry->id);
            actor = FUN_06007ccc(obj->f04, obj->f14);
            FUN_06008edc(actor, entry, obj);
        } else {
            actor = existing;
        }

        res = FUN_060091a2(entry->id);
        if (res == (ResDef *)0) {
            entry++;
            continue;
        }

        if (existing == (Actor8C *)0) {
            FUN_06009108(actor, res);
        }

        if (res->f13 == 2) {
            pal_idx = (s16)(*(s16 *)0x060A142E - res->f11 + 1);
            pal_start = pal_idx;
            for (i = 0; i < res->f11; i++) {
                pal_ent = &res->f14[i];
                FUN_06007ae8((s32)(u16)pal_idx << 4, pal_ent->f02, pal_ent->f04);
                pal_ent->f00 = (u16)pal_idx;
                pal_idx++;
            }
            *(s16 *)0x060A142E = (s16)(pal_start - 1);
            if (*(s16 *)0x060A142E < 32) {
                FUN_06042e00((void *)0x060A75F8);
                FUN_06042e04();
            }
            actor->f87 = (u8)pal_start;
            actor->f86 = (u8)pal_start;
        } else {
            pal_val = res->f10;
            actor->f87 = pal_val;
            actor->f86 = pal_val;
        }

        actor->fc0 = res;
        entry++;
    }
}

/* @func 0x06008EDC DECOMPILED */
void FUN_06008edc(Actor8C *actor, Entry8C *entry, ObjDef *obj)
{
    actor->fa2 = 48;
    actor->fa3 = 48;

    if (entry != (Entry8C *)0) {
        actor->x = (s32)entry->x << 16;
        actor->y = (s32)entry->y << 16;
        actor->f60 = (s8)entry->bf_flag;
        actor->f96 = entry->f0a;
        actor->fbc = entry;

        switch (entry->bf2) {
        case 0:
            actor->fa3 = 48;
            actor->fa2 = 48;
            break;
        case 1:
            actor->fa3 = 64;
            actor->fa2 = 64;
            break;
        case 2:
            actor->fa3 = 16;
            actor->fa2 = 16;
            break;
        }

        switch (entry->bf3) {
        case 0:
            actor->f99 = 0;
            break;
        case 1:
            actor->f99 = 1;
            break;
        case 2:
            actor->f99 = 2;
            break;
        }

        if (entry->bf4 >= 0) {
            if (obj->f14 == 4 || obj->f14 == 3) {
                actor->flags0 |= 2;
                actor->f52 = entry->bf4;
                actor->f54 = 1;
            } else {
                actor->f18 = entry->bf4;
            }
        }

        if (obj->f14 == 2) {
            actor->f16 = entry->f08;
            actor->fec = entry->f08;
            switch (entry->f09) {
            case 0:
                actor->ff0 = 0x00008000;
                break;
            case 1:
                actor->ff0 = 0x00010000;
                break;
            case 2:
                actor->ff0 = 0x00020000;
                break;
            case 3:
                actor->ff0 = 0x00030000;
                break;
            }
            actor->fee = entry->f0a;
        } else {
            actor->f16 = actor->f96;
        }
    }

    if (obj != (ObjDef *)0) {
        actor->f89 = obj->f08;
        actor->f8a = obj->f09;
        actor->f8b = obj->f0c;
        actor->f8c = obj->f0d;
        actor->f8d = obj->f0e;
        actor->f8e = obj->f0f;
        actor->f8f = obj->f10;
        actor->f90 = obj->f11;
        actor->f91 = obj->f12;
        actor->f93 = obj->f0a;
        actor->f94 = obj->f0b;
        actor->f95 = obj->f13;

        if (obj->f14 >= 3) {
            actor->flags0 |= 8;
        }
    }

    actor->fa4 = 0;
    actor->f98 = -8;
    actor->fc8 = 0x0600AE74U;
    actor->fc4 = 0x0600B440U;
}

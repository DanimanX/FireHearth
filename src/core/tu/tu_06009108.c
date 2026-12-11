/* Translation unit tu_06009108 (0x06009108..0x06009E12, 23 functions) */
#include "sh2.h"

typedef struct ObjColorEntry {
    s16 slot;
    s16 count;
    u32 buf;
} ObjColorEntry;

typedef struct ObjColorHdr {
    u16 field0;
    u16 field2;
    u32 field4;
} ObjColorHdr;

typedef struct ObjInfo {
    s16 id;              /* +0x00 */
    u8  pad02[6];        /* +0x02 */
    void *data;          /* +0x08 */
    u16 tex_base;        /* +0x0C */
    u16 tex_count;       /* +0x0E */
    s8  color_slot;      /* +0x10 */
    s8  color_count;     /* +0x11 */
    s8  pal_count;       /* +0x12 */
    s8  state;           /* +0x13 */
    ObjColorEntry *colors; /* +0x14 */
    u8  pad18[8];        /* +0x18 */
    struct ObjInfo *next; /* +0x20 */
} ObjInfo;

typedef struct ObjDesc {
    s16 f0;              /* +0x00 */
    u16 pad02;           /* +0x02 */
    u32 f4;              /* +0x04 */
    u32 f8;              /* +0x08 */
    s16 fC;              /* +0x0C */
} ObjDesc;

typedef struct RectEntry {
    u32 valid;           /* +0x00 */
    u32 pad04;           /* +0x04 */
    s32 left;            /* +0x08 */
    s32 top;             /* +0x0C */
    s32 width;           /* +0x10 */
    s32 height;          /* +0x14 */
} RectEntry;

typedef struct Entity {
    u8  pad00[16];       /* +0x00 */
    s8  kb_state;        /* +0x10 (16) */
    s8  blink_state;     /* +0x11 (17) */
    s16 blink_timer;     /* +0x12 (18) */
    s16 field_14;        /* +0x14 (20) */
    u8  pad16[2];        /* +0x16 */
    u8  field_18;        /* +0x18 (24) */
    u8  pad19[3];        /* +0x19 */
    s32 pos_x;           /* +0x1C (28) */
    s32 pos_y;           /* +0x20 (32) */
    s32 pos_z;           /* +0x24 (36) */
    s32 vel[3];          /* +0x28 (40) */
    s32 acc[3];          /* +0x34 (52) */
    u32 field_40;        /* +0x40 (64) */
    u32 field_44;        /* +0x44 (68) */
    u8  pad48[10];       /* +0x48 */
    s16 field_52;        /* +0x52 (82) */
    s8  field_54;        /* +0x54 (84) */
    u8  pad55[7];        /* +0x55 */
    s16 state;           /* +0x5C (92) */
    u8  pad5E[6];        /* +0x5E */
    u32 field_64;        /* +0x64 (100) */
    u32 field_68;        /* +0x68 (104) */
    u8  pad6C[4];        /* +0x6C */
    struct Entity *attacker; /* +0x70 (112) */
    u8  pad74[4];        /* +0x74 */
    u32 field_78;        /* +0x78 (120) */
    u32 field_7C;        /* +0x7C (124) */
    u8  pad80[2];        /* +0x80 */
    u16 field_82;        /* +0x82 (130) */
    s16 field_84;        /* +0x84 (132) */
    s8  field_86;        /* +0x86 (134) */
    s8  field_87;        /* +0x87 (135) */
    u8  pad88;           /* +0x88 */
    s8  hp;              /* +0x89 (137) */
    s8  atk;             /* +0x8A (138) */
    s8  elem;            /* +0x8B (139) */
    s8  resist[6];       /* +0x8C..0x91 (140..145) */
    s8  dmg_prev;        /* +0x92 (146) */
    s8  kb_type;         /* +0x93 (147) */
    u8  pad94[56];       /* +0x94 */
    s32 saved_z;         /* +0xCC (204) */
    s32 saved_vel[3];    /* +0xD0 (208) */
    s32 saved_acc[3];    /* +0xDC (220) */
    u8  padE8[19];       /* +0xE8 */
    s8  field_FB;        /* +0xFB (251) */
} Entity;

extern void thunk_thunk_FUN_06006706(void *);
extern void *mkr_malloc(s32 size, s32 pool);
extern u32 mkr_realloc(u32 base, u32 size);
extern u32 mkr_free(void *block);
extern u32 FUN_06006830(u32 p);
extern void FUN_06006938(u32 handle);
extern void FUN_06006952(u32 stream, void *dst, s32 len);
extern void FUN_06007a80(s32 arg0, s32 arg1, s32 arg2);
extern void FUN_06007ac8(s32 slot_offset, s32 count, u16 *colors);
extern void FUN_06007ae8(s32 slot_offset, s32 count, u32 buf);
extern void FUN_060088c4(s16 id);
extern void FUN_0600ac00(Entity *p);
extern void FUN_0600b3ec(void *sub);
extern void FUN_0600b424(void *dst, void *src);
extern void FUN_0600b432(void *dst);
extern s32 FUN_0600c338(Entity *obj, volatile u8 *target);
extern void FUN_0600c484(Entity *obj, s32 angle, s32 speed);
extern s32 FUN_0600c560(Entity *obj);
extern RectEntry *FUN_06027f16(u32 index);
extern s16 FUN_06027f50(s16 code);
extern void FUN_0602c84c(s32 a, s32 b, s32 c);
extern void FUN_06042e00(const char *msg, ...);
extern void FUN_06042e04(void);
extern u32 FUN_06055f78(u32 dst, u32 src, u32 n);
extern void *FUN_06055fbc(void *p, u8 value, u32 count);
extern void FUN_060af756(s16 tex_id, s32 mode, s32 attr, s32 w, s32 h, s32 flag);
extern u16 FUN_060afa2c(s16 tex_id);
extern s32 FUN_060b1b94(s32 a, s32 b);

/* Forward declarations for intra-TU calls */
void FUN_06009108(Entity *obj, const ObjDesc *src);
void FUN_06009136(void);
ObjInfo *FUN_06009166(void);
void FUN_06009198(ObjInfo *p);
ObjInfo *FUN_060091a2(s32 id);
void FUN_060091be(void);
void FUN_060092ae(ObjInfo *obj);
u32 FUN_06009372(ObjColorHdr *obj, s16 a, s16 b, u32 src);
s32 FUN_060093b6(ObjColorHdr *h, u16 a, s16 b, u32 c);
s32 FUN_06009412(s16 x, s16 y);
s32 FUN_060094d8(s32 code);
void FUN_0600951a(void);
ObjInfo *FUN_0600956c(u32 stream, s32 alloc_flag);
u32 FUN_06009796(u32 first, u32 count);
u32 FUN_060097d8(u32 i);
void FUN_060097e2(void);
s32 FUN_060098c4(Entity *obj);
s32 FUN_06009908(Entity *obj);
s32 FUN_06009a0e(Entity *p);
u32 FUN_06009a1c(Entity *p);
s32 FUN_06009a6a(Entity *obj);
u32 FUN_06009d4e(Entity *ctx);
void FUN_06009dd8(void);

#define G_06057B60 ((u32 *)0x06057B60)
#define G_060908C0 (*(ObjInfo **)0x060908C0)
#define G_060908D0 ((ObjInfo **)0x060908D0)
#define G_060908F8 (*(u16 *)0x060908F8)
#define G_060A142E (*(s16 *)0x060A142E)
#define G_060A1430 (*(s8 *)0x060A1430)
#define G_060A1432 (*(volatile u16 *)0x060A1432)
#define G_060A1448 (*(u32 *)0x060A1448)
#define G_060A1478 (*(s16 *)0x060A1478)
#define G_060A481C (*(u8 **)0x060A481C)
#define G_060BFBB8 (*(u8 *)0x060BFBB8)
#define G_060BFBB9 (*(u8 *)0x060BFBB9)
#define G_060BFBCC (*(s16 *)0x060BFBCC)
#define G_060BFC30 (*(volatile s8 *)0x060BFC30)

/* @func 0x06009108 DECOMPILED */
void FUN_06009108(Entity *obj, const ObjDesc *src)
{
    if (src != 0) {
        obj->field_14 = src->f0;
        obj->field_44 = src->f8;
        obj->field_40 = src->f4;
        if (obj->field_54 == 0) {
            obj->field_52 = -3;
        }
        obj->field_84 = src->fC;
    }
}

/* @func 0x06009136 DECOMPILED */
void FUN_06009136(void)
{
    ObjInfo *node = G_060908C0;

    goto check;
    do {
        ObjColorEntry *colors = node->colors;
        if (colors != 0) {
            thunk_thunk_FUN_06006706(colors);
        }
        node = node->next;
    check: ;
    } while (node != 0);
    G_060908C0 = 0;
}

void FUN_06009162(void)
{
    FUN_06009136();
}

/* @func 0x06009166 DECOMPILED */
ObjInfo *FUN_06009166(void)
{
    ObjInfo *p = (ObjInfo *)mkr_malloc(36, 2);

    if (p == 0) {
        FUN_06042e00((const char *)0x060A7620);
        FUN_06042e04();
    }
    FUN_06055fbc(p, 0, 36);
    return p;
}

/* @func 0x06009198 MATCHING */
void FUN_06009198(ObjInfo *p)
{
    p->next = G_060908C0;
    G_060908C0 = p;
}

/* @func 0x060091A2 MATCHING */
ObjInfo *FUN_060091a2(s32 id)
{
    ObjInfo *node = G_060908C0;

    goto check;
    do {
        if (node->id == id) {
            return node;
        }
        node = node->next;
    check: ;
    } while (node != 0);

    return 0;
}

/* @func 0x060091BE DECOMPILED */
void FUN_060091be(void)
{
    ObjInfo *node;
    u32 entry;
    s16 filter;
    s8 res;
    u8 flags;
    s32 bit5;
    ObjInfo *found;

    G_060908F8 = 0;
    FUN_06007a80(43, 44, 0);

    node = G_060908C0;
    goto node_check;
    do {
        if (node->state == 4) {
            node->state = 1;
        }
        node = node->next;
    node_check: ;
    } while (node != 0);

    entry = G_06057B60[G_060BFBCC];
    if (entry == 0UL) {
        return;
    }

    filter = G_060A1478;
    G_060A142E = 42;

    while (*(s16 *)entry >= 0) {
        FUN_060088c4(*(s16 *)entry);
        res = (s8)FUN_06009412(*(s16 *)(entry + 2), *(s16 *)(entry + 4));
        if (res == (s8)filter) {
            flags = *(u8 *)(entry + 6);
            if ((flags >> 6) != 2U) {
                if (G_060A1430 != 0) {
                    bit5 = ((flags & 0x20U) != 0U) ? 1 : 0;
                    if (bit5 != (s32)(*(s8 *)(G_060A481C + 96))) {
                        entry += 12UL;
                        continue;
                    }
                }
                found = FUN_060091a2(*(s16 *)entry);
                if (found != 0) {
                    FUN_060092ae(found);
                }
            }
        }
        entry += 12UL;
    }

    FUN_060097e2();
}

/* @func 0x060092AE DECOMPILED */
void FUN_060092ae(ObjInfo *obj)
{
    s32 count;
    s32 i;
    s32 slot;
    ObjColorEntry *entry;

    count = obj->color_count;

    if (obj->state == 1) {
        obj->color_slot = (s8)(G_060A142E - count + 1);
        slot = obj->color_slot;
        for (i = 0; i < count; i++, slot++) {
            entry = &obj->colors[i];
            FUN_06007ae8(slot << 4, entry->count, entry->buf);
            entry->slot = (s16)slot;
        }
        G_060A142E = (s16)(obj->color_slot - 1);
        if (G_060A142E < 32) {
            FUN_06042e00((const char *)0x060A7648);
            FUN_06042e04();
        }
        obj->state = 4;
    }

    if (obj->state != 2) {
        obj->color_slot = (s8)obj->colors[0].slot;
        for (i = 0; i < count; i++) {
            entry = &obj->colors[i];
            FUN_06007ae8((s32)entry->slot << 4, entry->count, entry->buf);
        }
    }
}

/* @func 0x06009372 DECOMPILED */
u32 FUN_06009372(ObjColorHdr *obj, s16 a, s16 b, u32 src)
{
    s32 n;

    obj->field0 = (u16)a;
    obj->field2 = (u16)b;

    n = (s32)b * 2;
    obj->field4 = (u32)mkr_malloc(n, 2);

    if (obj->field4 == 0) {
        FUN_06042e00((const char *)0x060A766C);
        FUN_06042e04();
    }

    return FUN_06055f78(obj->field4, src, (u32)n);
}

/* @func 0x060093B6 DECOMPILED */
s32 FUN_060093b6(ObjColorHdr *h, u16 a, s16 b, u32 c)
{
    s32 start = b;
    s32 idx = b;
    u32 res;

    idx += (s16)h->field2;

    res = mkr_realloc(h->field4, (u32)idx * 2);
    h->field4 = res;

    if (res == 0) {
        FUN_06042e00((const char *)0x060A7694);
        FUN_06042e04();
    }

    FUN_06055f78(h->field4 + (u32)((s32)(s16)h->field2 * 2), c,
                 (u32)start * 2);

    h->field0 = a;
    h->field2 = (u16)idx;

    return idx;
}

/* @func 0x06009412 DECOMPILED */
s32 FUN_06009412(s16 x, s16 y)
{
    RectEntry *base = FUN_06027f16((u32)G_060BFBCC);
    s8 i = 0;

    goto check;
    do {
        RectEntry *rec = &base[i];
        s32 left = rec->left;
        s32 top = rec->top;
        s32 right = rec->width + left;
        s32 bottom = rec->height + top;

        if (x >= (s16)left && (s16)right >= x &&
            y >= (s16)top && (s16)bottom >= y) {
            return (s32)i;
        }
        i++;
    check: ;
    } while (base[i].valid != 0);

    return -1;
}

/* @func 0x060094D8 DECOMPILED */
s32 FUN_060094d8(s32 code)
{
    s16 r;

    if (code != 39 && code != 41 && code != 42 && code != 67) {
        r = FUN_06027f50((s16)code);
        if (r == 0) {
            return 4;
        }
    }
    return 10;
}

/* @func 0x0600951A DECOMPILED */
void FUN_0600951a(void)
{
    u32 handle;
    s32 count;
    ObjInfo **dst;
    s32 i;

    handle = FUN_06006830(0x060A76BC);
    count = FUN_060094d8(G_060BFBCC);
    if (count > 0) {
        dst = G_060908D0;
        for (i = 0; i < count; i++) {
            *dst++ = FUN_0600956c(handle, 1);
        }
    }
    FUN_06006938(handle);
}

/* @func 0x0600956C DECOMPILED */
ObjInfo *FUN_0600956c(u32 stream, s32 alloc_flag)
{
    u32 header_id;
    u32 info_buf[8];
    s32 count1;
    s32 count2;
    s32 i;
    s32 pal_idx;
    u16 pal_meta[2];
    u16 pal_buf[256];
    s16 tex_hdr[4];
    u16 tex_id;
    u16 vram_off;
    ObjInfo *obj;
    void *ptr;

    FUN_06006952(stream, &header_id, 4);

    if (alloc_flag != 0) {
        obj = FUN_06009166();
        FUN_06009198(obj);
        obj->id = (s16)header_id;
    } else {
        obj = FUN_060091a2((s32)header_id);
        if (obj == 0) {
            return 0;
        }
    }

    FUN_06006952(stream, info_buf, 32);

    if (alloc_flag != 0) {
        ptr = mkr_malloc((s32)info_buf[1], 2);
        obj->data = ptr;
        if (ptr == 0) {
            FUN_06042e00((const char *)0x060A76C8);
            FUN_06042e04();
        }
    }

    FUN_06006952(stream, obj->data, (s32)info_buf[1]);
    FUN_06006952(stream, &count1, 4);
    FUN_06009796(stream, (u32)count1);

    if (alloc_flag != 0) {
        ptr = mkr_malloc(count1 << 3, 2);
        obj->colors = (ObjColorEntry *)ptr;
        if (ptr == 0) {
            FUN_06042e00((const char *)0x060A76C8);
            FUN_06042e04();
        }
    }

    obj->pal_count = (s8)count1;
    pal_idx = 0;

    for (i = 0; i < count1; i++) {
        FUN_06006952(stream, pal_meta, 4);
        FUN_06006952(stream, pal_buf, (s32)(s16)pal_meta[1] << 1);
        FUN_06009372((ObjColorHdr *)&obj->colors[pal_idx],
                     (s16)pal_meta[0], (s16)pal_meta[1], (u32)pal_buf);
        pal_idx++;
        obj->state = 0;
    }

    obj->color_count = (s8)pal_idx;
    FUN_06006952(stream, &count2, 4);
    FUN_06009796(stream, (u32)count2);

    obj->tex_base = G_060A1432;
    obj->tex_count = (u16)count2;

    if (G_060A1432 >= 0x0E00) {
        FUN_06042e00((const char *)0x060A76F0);
        FUN_06042e04();
    }

    for (i = 0; i < count2; i++) {
        FUN_06006952(stream, tex_hdr, 8);
        tex_id = G_060A1432;
        if (G_060A1432 >= 0x0E00) {
            FUN_06042e00((const char *)0x060A76F0);
            FUN_06042e04();
        }
        FUN_060af756((s16)tex_id, 0, ((s32)(s16)pal_meta[0] << 4) & 0x03F0,
                     (s32)tex_hdr[2], (s32)tex_hdr[3], 0);
        vram_off = FUN_060afa2c((s16)tex_id);
        FUN_06006952(stream, (void *)(0x25C00000 + ((u32)vram_off << 3)),
                     ((s32)tex_hdr[2] * (s32)tex_hdr[3]) / 2);
        G_060A1432 = (u16)(G_060A1432 + 1);
    }

    return obj;
}

/* @func 0x06009796 DECOMPILED */
u32 FUN_06009796(u32 first, u32 count)
{
    u32 size = count * 4;
    void *block;

    block = mkr_malloc((s32)size, 2);
    if (block == 0) {
        (*(void (*)(const char *))(void *)FUN_06042e00)((const char *)0x060A7710);
        FUN_06042e04();
    }

    FUN_06006952(first, block, (s32)size);
    return mkr_free(block);
}

/* @func 0x060097D8 DECOMPILED */
u32 FUN_060097d8(u32 i)
{
    return (u32)G_060908D0[i];
}

/* @func 0x060097E2 DECOMPILED */
void FUN_060097e2(void)
{
    s32 count;
    s32 i;
    s32 j;
    ObjInfo *entry;
    ObjColorEntry *pal_info;
    u16 *colors;
    s32 pal_count;
    s32 slot;

    count = FUN_060094d8(G_060BFBCC);
    for (i = 0; i < count; i++) {
        FUN_060092ae(G_060908D0[i]);
        switch (i) {
        case 0:
        case 1:
        case 4:
        case 5:
        case 6:
        case 7:
            entry = G_060908D0[i];
            pal_info = entry->colors;
            colors = (u16 *)pal_info->buf;
            pal_count = (s32)pal_info->count;
            for (j = 0; j < pal_count; j++) {
                colors[j] = (u16)(colors[j] | 0x8000U);
            }
            colors = (u16 *)pal_info->buf;
            pal_count = (s32)pal_info->count;
            slot = (s32)pal_info->slot;
            FUN_06007ac8(slot << 4, pal_count, colors);
            break;
        case 2:
        case 8:
        default:
            break;
        }
    }
}

/* @func 0x060098C4 DECOMPILED */
s32 FUN_060098c4(Entity *obj)
{
    s32 state = obj->state;

    switch (state) {
    case 1:
    case 2:
        return (s32)obj->field_FB;
    case 4: {
        u16 v = (u16)obj->field_14;

        if (v >= 200 && v <= 202) {
            return 0;
        }
        if (v >= 210 && v <= 212) {
            return 1;
        }
        return 2;
    }
    default:
        return state;
    }
}

/* @func 0x06009908 DECOMPILED */
s32 FUN_06009908(Entity *obj)
{
    s8 dmg_prev;
    u32 val120;
    Entity *other;
    s8 atk;
    s8 elem;
    s8 mult;
    s16 dmg;
    s32 se;

    dmg_prev = obj->dmg_prev;
    if (obj->kb_state != 0 || obj->blink_state != 0) {
        return -(s32)dmg_prev;
    }

    val120 = obj->field_78;
    if (obj->hp <= 0) {
        obj->field_64 = val120;
        obj->field_68 = obj->field_7C;
        return 0;
    }

    other = obj->attacker;
    if (other == 0 || (other->state & 7) == 0) {
        obj->field_64 = val120;
        obj->field_68 = obj->field_7C;
        return 0;
    }

    atk = other->atk;
    elem = other->elem;
    switch (elem) {
    case 1:
        mult = obj->resist[1];
        break;
    case 2:
        mult = obj->resist[2];
        break;
    case 3:
        mult = obj->resist[3];
        break;
    case 4:
        mult = obj->resist[4];
        break;
    case 5:
        mult = obj->resist[5];
        break;
    default:
        mult = obj->resist[0];
        break;
    }

    dmg = (s16)((s32)mult * (s32)atk);
    if (dmg > 0) {
        if (dmg_prev == 0) {
            obj->kb_state = 1;
            obj->blink_state = 1;
        }
        obj->dmg_prev = (s8)dmg;
        obj->hp = (s8)(obj->hp - (s8)dmg);
        G_060908F8++;
        se = FUN_060098c4(other);
        FUN_0602c84c(3, se + 7, 0);
        obj->field_64 = 0;
    }

    return (s32)dmg;
}

/* @func 0x06009A0E MATCHING */
s32 FUN_06009a0e(Entity *p)
{
    return FUN_06009a1c(p) == 0;
}

/* @func 0x06009A1C DECOMPILED */
u32 FUN_06009a1c(Entity *p)
{
    s32 a;
    u32 b;
    s32 active;

    if (G_060BFBB8 != 0 && G_060BFBB9 != 0) {
        FUN_0600ac00(p);
    }
    a = FUN_06009a6a(p);
    b = FUN_06009d4e(p);
    active = (a == 0 && b == 0) ? 0 : 1;
    if (active == 0) {
        p->dmg_prev = 0;
    }
    return (u32)active;
}

/* @func 0x06009A6A DECOMPILED */
s32 FUN_06009a6a(Entity *obj)
{
    const s32 *sin_tbl;
    Entity *attacker;
    s8 kb_type;
    s16 atk_type;
    u16 ang;
    s32 speed;
    s32 vz;
    s32 gz;
    s32 decel;
    s32 vx;
    s32 vy;

    kb_type = obj->kb_type;
    if (kb_type == 0) {
        obj->kb_state = 0;
        return 0;
    }

    sin_tbl = (const s32 *)0x06056AF0u;

    switch (obj->kb_state) {
    case 0:
        return 0;

    case 1:
        attacker = obj->attacker;
        atk_type = attacker->state;
        if (atk_type != 1 && atk_type != 2 && atk_type != 4) {
            return 0;
        }

        if (G_060BFC30 == 2 && atk_type == 4) {
            if (kb_type == 2 || kb_type == 4) {
                FUN_0600b432(obj->vel);
                obj->acc[2] = 0;
                ang = *(const u16 *)(0x06058150u + (u32)attacker->field_18 * 2u);
                obj->acc[0] = FUN_060b1b94(sin_tbl[ang >> 6], 0x00008000);
                obj->acc[1] = FUN_060b1b94(-sin_tbl[(u16)(0x4000u - ang) >> 6], 0x00008000);
                obj->kb_state = 3;
            } else {
                obj->kb_state = 0;
            }
            return 0;
        }

        speed = 0;
        vz = 0;
        gz = 0;
        decel = 0;
        switch (kb_type) {
        case 1:
            speed = 0x00030000;
            vz = 0x00040000;
            gz = 0x00008000;
            decel = 0x2666;
            break;
        case 2:
            speed = 0x00048000;
            vz = 0x00040000;
            gz = 0x00008000;
            decel = 0x2666;
            break;
        case 3:
            speed = 0x00030000;
            vz = 0;
            gz = 0;
            decel = 0x2666;
            break;
        case 4:
            speed = 0x00048000;
            vz = 0;
            gz = 0;
            decel = 0x2666;
            break;
        default:
            break;
        }

        obj->saved_z = obj->pos_z;
        FUN_0600b424(obj->saved_vel, obj->vel);
        FUN_0600b424(obj->saved_acc, obj->acc);
        FUN_0600b432(obj->vel);
        FUN_0600b432(obj->acc);

        ang = (u16)FUN_0600c338(obj, G_060A481C);
        FUN_0600c484(obj, (s32)ang, speed);
        obj->vel[2] = vz;
        obj->acc[2] = -gz;
        obj->acc[0] = -FUN_060b1b94(sin_tbl[ang >> 6], decel);
        obj->acc[1] = -FUN_060b1b94(-sin_tbl[(u16)(0x4000u - ang) >> 6], decel);

        obj->kb_state = (s8)(obj->kb_state + 1);
        return 0;

    case 2:
        FUN_0600b3ec(&obj->field_14);
        if (FUN_0600c560(obj) != 0) {
            obj->vel[1] = 0;
            obj->vel[0] = 0;
            obj->acc[1] = 0;
            obj->acc[0] = 0;
        }

        if (obj->pos_z < obj->saved_z) {
            obj->pos_z = obj->saved_z;
            obj->vel[2] = 0;
            obj->acc[2] = 0;
        }

        vx = obj->vel[0];
        if (vx < 0) {
            vx = -vx;
        }
        vy = obj->vel[1];
        if (vy < 0) {
            vy = -vy;
        }

        if (vx < 0x0CCC && vy < 0x0CCC && obj->pos_z == obj->saved_z) {
            FUN_0600b424(obj->vel, obj->saved_vel);
            FUN_0600b424(obj->acc, obj->saved_acc);
            obj->kb_state = 0;
            return 0;
        }
        return 1;

    case 3:
        obj->vel[0] += obj->acc[0];
        obj->vel[1] += obj->acc[1];
        obj->pos_x += obj->vel[0];
        obj->pos_y += obj->vel[1];

        if ((obj->field_82 & 2u) != 0u) {
            return 1;
        }

        FUN_0600b432(obj->vel);
        FUN_0600b432(obj->acc);
        obj->kb_state = 0;
        obj->hp = (s8)-1;
        return 0;

    default:
        return 0;
    }
}

/* @func 0x06009D4E DECOMPILED */
u32 FUN_06009d4e(Entity *ctx)
{
    u32 result = 0;
    Entity *ptr;

    switch (ctx->blink_state) {
    case 0:
        result = 0;
        break;
    case 1:
        ptr = ctx->attacker;
        if (7 & (s32)ptr->state) {
            ctx->blink_timer = 60;
            ctx->blink_state++;
            result = 1;
        } else {
            ctx->blink_state = 0;
            result = 0;
        }
        break;
    case 2:
        if (--ctx->blink_timer > 0) {
            if (G_060A1448 & 2) {
                ctx->field_86 = (s8)-81;
            } else {
                ctx->field_86 = ctx->field_87;
            }
            result = 1;
        } else {
            ctx->field_86 = ctx->field_87;
            ctx->blink_state = 0;
            if ((s32)(--G_060908F8) < 0) {
                G_060908F8 = 0;
            }
            result = 0;
        }
        break;
    }

    return result;
}

/* @func 0x06009DD8 DECOMPILED */
void FUN_06009dd8(void)
{
    if (G_060908F8 > 0) {
        if (G_060A1448 & 1) {
            FUN_06007ac8(0x02F0, 16, (u16 *)0x06057CCC);
        } else {
            FUN_06007ac8(0x02F0, 16, (u16 *)0x06057CEC);
        }
    }
}

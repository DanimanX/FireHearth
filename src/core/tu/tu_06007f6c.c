/* Translation unit tu_06007f6c (0x06007F6C..0x06008CCE, 18 functions)
 *
 * Object/entity list management, frame update loop, collision checks,
 * hitbox debug drawing, and sprite/object file loader.
 */
#include "sh2.h"

/* External declarations */
extern void FUN_06005410(u8 *p);
extern struct Node_06007f6c *FUN_06005416(struct Node_06007f6c *p);
extern void FUN_0600545e(s32 a);
extern void FUN_06006a50(void);
extern void FUN_06006b20(u32 p);
extern u32  FUN_06007cf4(u32 word, u8 *rec, u32 mode, s32 idx);
extern u8  *FUN_06009166(void);
extern u8  *FUN_060091a2(s16 id);
extern void FUN_06009372(void *dst, s16 id, s16 count, u16 *data);
extern void FUN_060093b6(void *dst, s16 flag, s16 count, u16 *data);
extern void FUN_06009dd8(void);
extern u32  FUN_0600b0a8(u8 *a, u8 *b);
extern s32  FUN_0600b2ac(s16, s16, s32);
extern s32  FUN_0600b302(s16, s32);
extern u32  FUN_0600b344(void *p);
extern void FUN_0600bf50(s16 *, s16 *, u8 *);
extern void FUN_0600c128(void *p);
extern void FUN_0601805c(s32 a);
extern void FUN_06018650(s32 a);
extern void FUN_06026614(u32 index);
extern void FUN_06026660(void);
extern void *FUN_06026d8a(const char *filename);
extern void FUN_06026e00(void *fp, void *buf, s32 size);
extern void FUN_06026e60(void *fp);
extern void FUN_06042e00(const char *msg);
extern void FUN_06042e04(void);
extern u32  FUN_0605591c(u32 arg1, u32 arg2);
extern void FUN_06055f78(u32 dst, const void *src, u32 len);
extern void FUN_060af756(s16 char_no, s32 color_mode, s32 color_bank,
                         s32 width, s32 height, s32 flag);
extern u16  FUN_060afa2c(s16 char_no);
extern void FUN_060b022c(s32, s32, u16, s16 *, u32);
extern void *mkr_malloc(s32 size, s32 align);
extern void mkr_free(void *ptr);

/* Forward declarations for intra-TU calls */
void FUN_06008100(void);
void FUN_060082b4(s32 param1, s32 param2);
void FUN_060084e0(s32 a);
void FUN_06008560(s32 index);
void *FUN_060085f6(u32 target, s32 list_idx);
void FUN_06008662(s32 index);
void FUN_060086e0(u8 *obj, u16 flag);
u32  FUN_060088c4(s16 id);
u8  *FUN_060088ea(s16 value);
u8  *FUN_06008958(s16 id, const char *filename);

typedef struct BitInfo_0600801a {
    u8 pad00[6];
    u8 bits : 2;
} BitInfo_0600801a;

/* Intrusive object/bucket node layout (20-byte bucket header at 0x060A1368,
 * full object nodes extend past offset +20). */
typedef struct Node_06007f6c {
    u32 unk00;
    struct Node_06007f6c *next;
    u32 unk08;
    u8  unk0c;
    u8  unk0d;
    u8  unk0e;
    s8  bucket;
    u8  unk10;
    u8  unk11;
    u8  count;
    u8  unk13;
    u16 id;
    u16 unk16;
    u8  pad18[0x0C];
    s32 unk24;
    u8  pad28[0x20];
    u32 unk48;
    u8  pad4c[0x10];
    s16 unk5c;
    u8  pad5e[3];
    s8  unk61;
    u8  pad62[2];
    u32 unk64;
    u32 unk68;
    struct Node_06007f6c *unk6c;
    struct Node_06007f6c *unk70;
    struct Node_06007f6c *unk74;
    u8  pad78[8];
    u16 flags80;
    u16 flags82;
    u8  pad84[0x38];
    u32 unkBC;
    u32 unkC0;
    void (*cbC4)(u8 *);
    void (*cbC8)(u8 *);
} Node_06007f6c;

typedef struct ObjBody_060086e0 {
    u8  pad00[8];
    u8  pos08[0x48];
    s16 *box50;
    s16 *box54;
    u8  pad58[0x14];
    u16 flags6c;
    u8  pad6e[0x2A];
    s16 unk98;
    s16 unk9a;
    s32 scale_x;
    s32 scale_y;
} ObjBody_060086e0;

/* Fixed-address globals */
#define G_060908C0 (*(volatile u32 *)0x060908C0)
#define G_0609AB09 (*(volatile u8 *)0x0609AB09)
#define G_060A1368 ((u8 *)0x060A1368)
#define G_060A1432 (*(volatile u16 *)0x060A1432)
#define G_060A1444 (*(volatile u16 *)0x060A1444)
#define G_060A1448 (*(volatile u32 *)0x060A1448)
#define G_060A144C (*(volatile u32 *)0x060A144C)
#define G_060A1453 (*(volatile u8 *)0x060A1453)
#define G_060A1454 (*(volatile u8 *)0x060A1454)
#define G_060A1455 (*(volatile u8 *)0x060A1455)
#define G_060A481C ((u8 **)0x060A481C)
#define G_060A4828 ((u32 *)0x060A4828)
#define G_060A48C2 (*(volatile u8 *)0x060A48C2)
#define G_060A48F0 (*(volatile u16 *)0x060A48F0)
#define G_060A48F2 (*(volatile u8 *)0x060A48F2)
#define G_060BFBCC (*(s16 *)0x060BFBCC)

#define STR_NO_MEM      ((const char *)0x060A75B0)
#define STR_CHAR_OVER   ((const char *)0x060A75D8)
#define VDP1_VRAM_BASE  0x25C00000UL

/* ROM 0x06007F6C */
// @func 0x06007F6C DECOMPILED
u32 FUN_06007f6c(u8 *rec, u32 mode)
{
    u32 r = FUN_06007cf4(*(u32 *)rec, rec, mode, (s32)(s8)rec[15]);

    FUN_06055f78(r + 20, rec + 20, 284);
    return r;
}

/* ROM 0x06007FA2 */
// @func 0x06007FA2 DECOMPILED
u32 FUN_06007fa2(u8 *a, s32 b)
{
    u32 r = FUN_06007cf4(*(u32 *)a, a, 0, b);

    FUN_06055f78(r + 20, a + 20, 284);
    return r;
}

/* ROM 0x06007FFC */
// @func 0x06007FFC DECOMPILED
void FUN_06007ffc(Node_06007f6c *p)
{
    *(volatile u32 *)&p->unk48 = 0;
    FUN_06005410((u8 *)p);
}

/* ROM 0x06008008 */
// @func 0x06008008 DECOMPILED
void FUN_06008008(void)
{
    G_060A144C = 0;
    G_060A1448 = 0;
    FUN_06008100();
    FUN_06008100();
}

/* ROM 0x0600801A */
// @func 0x0600801A DECOMPILED
void FUN_0600801a(void)
{
    u8 *base = G_060A1368;
    Node_06007f6c *node;
    u8 *bucket_ptr;

    FUN_0601805c(0);
    FUN_06018650(0);

    node = ((Node_06007f6c *)base)->next->next;
    goto loop1_test;
loop1_body:
    if (node->unk5c == 1 || node->unk5c == 256) {
        node = node->next;
    } else if (node->id == 222) {
        FUN_0601805c(1);
        node = node->next;
    } else {
        node = FUN_06005416(node);
    }
loop1_test:
    if (node != ((Node_06007f6c *)(base + (s8)(node->bucket * 20)))->next) {
        goto loop1_body;
    }

    bucket_ptr = base + 20;
    goto loop2_outer_test;
loop2_outer_body:
    node = ((Node_06007f6c *)bucket_ptr)->next->next;
    goto loop2_inner_test;
loop2_inner_body:
    if (node->unkBC != 0 && ((BitInfo_0600801a *)node->unkBC)->bits == 1) {
        node = node->next;
    } else {
        node = FUN_06005416(node);
    }
loop2_inner_test:
    if (node != ((Node_06007f6c *)(base + (s8)(node->bucket * 20)))->next) {
        goto loop2_inner_body;
    }
    bucket_ptr += 20;
loop2_outer_test:
    if (bucket_ptr <= base + 80) {
        goto loop2_outer_body;
    }
}

/* ROM 0x06008100 */
// @func 0x06008100 DECOMPILED
void FUN_06008100(void)
{
    u8 **ptrs;

    if (G_060A48F2 != 0) {
        return;
    }

    if (G_060A48F0 == 0 && G_060A1454 == 0) {
        FUN_06009dd8();
        FUN_060082b4(0, 1);
        FUN_060082b4(0, 3);
        FUN_060082b4(1, 0);
        FUN_060082b4(2, 0);
        FUN_060082b4(3, 0);
        FUN_060082b4(3, 1);
        FUN_060082b4(3, 1);
        FUN_060082b4(3, 3);

        G_060A1448 = G_060A1448 + 1;
        G_060A144C = G_060A144C + 1;
        if ((G_060A144C & 3) == 3) {
            G_060A144C = G_060A144C + 1;
        }
    }

    FUN_060084e0(3);
    FUN_060084e0(4);

    if (G_060A48F0 == 0 && G_060A1454 == 0) {
        FUN_060084e0(0);
        if (G_060A1455 == 0) {
            FUN_060084e0(1);
        }
        FUN_060084e0(2);
    }

    ptrs = G_060A481C;
    if (G_060A48F0 == 0) {
        *(u32 *)(ptrs[2] + 0xF0) = 0;
        *(u32 *)(ptrs[1] + 0xF0) = 0;
        *(u32 *)(ptrs[0] + 0xF0) = 0;
        *(u32 *)(ptrs[2] + 0xF4) = 0;
        *(u32 *)(ptrs[1] + 0xF4) = 0;
        *(u32 *)(ptrs[0] + 0xF4) = 0;
    }

    FUN_0600545e(4);
    if (G_060A48F0 == 0) {
        FUN_0600545e(3);
    }

    if (G_060A48F0 == 0 && G_060A1454 == 0) {
        FUN_0600545e(0);
        if (G_060A1455 == 0 || G_0609AB09 != 0) {
            FUN_0600545e(1);
        }
        FUN_0600545e(2);
    }

    G_060A1368[18] = 0;
    G_060A1368[38] = 0;
    G_060A1368[58] = 0;
    G_060A1368[78] = 0;
    G_060A1368[98] = 0;
    G_060A1444 = 0;

    if (G_060A48C2 == 3) {
        FUN_0600c128(ptrs[0] + 20);
        FUN_0600c128(ptrs[1] + 20);
        FUN_0600c128(ptrs[2] + 20);
    }

    FUN_06008560(0);
    FUN_06008560(1);
    FUN_06008560(2);
    FUN_06008560(3);
    FUN_06008560(4);

    FUN_06008662(0);
    FUN_06008662(1);
    FUN_06008662(2);
    FUN_06008662(3);
    FUN_06008662(4);
}

/* ROM 0x060082B4 */
// @func 0x060082B4 DECOMPILED
void FUN_060082b4(s32 param1, s32 param2)
{
    u8 *base = G_060A1368;
    s32 is_p0 = (param1 == 0);
    Node_06007f6c *a = ((Node_06007f6c *)(base + (s8)(param1 * 20)))->next->next;
    Node_06007f6c *bucket_b = (Node_06007f6c *)(base + (s8)(param2 * 20));
    Node_06007f6c *b;

    goto outer_test;
outer_body:
    if (a->unk64 == 0 && a->unk68 == 0)
        goto outer_next;
    if (a->unk6c != 0)
        goto outer_next;
    if (a->unk70 != 0)
        goto outer_next;
    if (is_p0 && a->unk5c == 1 && a->unk24 >= 0x00200000)
        goto outer_next;
    if ((a->flags82 & 1) == 0 || (a->flags82 & 4) != 0)
        goto outer_next;

    b = bucket_b->next->next;
    goto inner_test;
inner_body:
    if (b->unk64 == 0 && b->unk68 == 0)
        goto inner_next;
    if (b->unk6c != 0)
        goto inner_next;
    if (b->unk70 != 0)
        goto inner_next;
    if ((b->flags82 & 1) == 0 || (b->flags82 & 4) != 0)
        goto inner_next;

    if (FUN_0600b0a8((u8 *)a + 20, (u8 *)b + 20) != 0) {
        if (a->unk5c & 7) {
            switch (a->id) {
            case 0:
            case 200:
            case 201:
            case 202:
            case 203:
                b->unk61 = 0;
                break;
            case 1:
            case 210:
            case 211:
            case 212:
            case 213:
                b->unk61 = 1;
                break;
            case 2:
            case 100:
            case 220:
            case 221:
            case 222:
            case 223:
                b->unk61 = 2;
                break;
            }
            b->unk74 = a;
        }
        a->unk6c = b;
        b->unk70 = a;
    }
inner_next:
    b = b->next;
inner_test:
    if (b != ((Node_06007f6c *)(base + (s8)(b->bucket * 20)))->next)
        goto inner_body;

outer_next:
    a = a->next;
outer_test:
    if (a != ((Node_06007f6c *)(base + (s8)(a->bucket * 20)))->next)
        goto outer_body;
}

/* ROM 0x060084CE */
// @func 0x060084CE DECOMPILED
u32 FUN_060084ce(Node_06007f6c *p)
{
    return G_060A4828[p->unk61];
}

/* ROM 0x060084E0 */
// @func 0x060084E0 DECOMPILED
void FUN_060084e0(s32 a)
{
    u8 *base = G_060A1368;
    Node_06007f6c *node;
    u16 v;

    node = ((Node_06007f6c *)(base + (s8)(a * 20)))->next->next;
    goto test;
loop:
    v = node->flags82;
    if (((v & 1) != 0 || (node->flags80 & 32) != 0) && (v & 4) == 0) {
        if (node->cbC8 != 0) {
            node->cbC8((u8 *)node + 20);
        }
    }
    node = node->next;
test:
    if (node != ((Node_06007f6c *)(base + (s8)(node->bucket * 20)))->next) {
        goto loop;
    }
}

/* ROM 0x06008560 */
// @func 0x06008560 DECOMPILED
void FUN_06008560(s32 index)
{
    u8 *base = G_060A1368;
    Node_06007f6c *bucket = (Node_06007f6c *)(base + (s8)(index * 20));
    Node_06007f6c *entry = bucket->next->next;

    goto test;
loop:
    if (FUN_0600b344((u8 *)entry + 20) || (entry->flags80 & 32) != 0) {
        bucket->count++;
        if (entry->cbC4 != 0) {
            entry->cbC4((u8 *)entry + 20);
        }
        entry->unk6c = 0;
        entry->unk70 = 0;
    }
    entry = entry->next;
test:
    if (entry != ((Node_06007f6c *)(base + (s8)(entry->bucket * 20)))->next) {
        goto loop;
    }
}

/* ROM 0x060085F6 */
// @func 0x060085F6 DECOMPILED
void *FUN_060085f6(u32 target, s32 list_idx)
{
    Node_06007f6c *node;
    u8 *base = G_060A1368;

    node = ((Node_06007f6c *)(base + (s8)(list_idx * 20)))->next;
    goto test;
loop:
    if (node->unkBC == target) {
        return node;
    }
test:
    node = node->next;
    if (node != ((Node_06007f6c *)(base + (s8)(node->bucket * 20)))->next) {
        goto loop;
    }
    return 0;
}

/* ROM 0x06008632 */
// @func 0x06008632 DECOMPILED
void *FUN_06008632(u32 obj)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        void *hit;
        if ((hit = FUN_060085f6(obj, i)) != 0) {
            return hit;
        }
    }
    return 0;
}

/* ROM 0x06008662 */
// @func 0x06008662 DECOMPILED
void FUN_06008662(s32 index)
{
    u8 *base;
    Node_06007f6c *node;

    if (G_060A1453 == 0) {
        return;
    }

    base = G_060A1368;
    node = ((Node_06007f6c *)(base + (s8)(index * 20)))->next->next;
    goto test;
loop:
    if (G_060A1453 & 1) {
        FUN_060086e0((u8 *)node + 20, 1);
    }
    if (G_060A1453 & 2) {
        FUN_060086e0((u8 *)node + 20, 0);
    }
    node = node->next;
test:
    if (node != ((Node_06007f6c *)(base + (s8)(node->bucket * 20)))->next) {
        goto loop;
    }
}

/* ROM 0x060086E0 */
// @func 0x060086E0 DECOMPILED
void FUN_060086e0(u8 *obj_raw, u16 flag)
{
    ObjBody_060086e0 *obj = (ObjBody_060086e0 *)obj_raw;
    s16 *box;
    s16 pad;
    u16 color;
    s16 sx;
    s16 sy;
    s16 pts[4][2];
    s32 scale_x;
    s32 scale_y;
    s16 x0;
    s16 x1;
    s16 y0;
    s16 y1;

    if (flag == 1) {
        pad = 1;
        color = 0x03C9;
        box = obj->box50;
    } else {
        pad = 0;
        color = 0x03CD;
        box = obj->box54;
    }

    FUN_0600bf50(&sx, &sy, obj->pos08);
    color |= 0x5000;

    goto test;
loop:
    scale_x = (obj->flags6c & 0x0040) ? obj->scale_x : 0;
    scale_y = (obj->flags6c & 0x0040) ? obj->scale_y : 0;

    x0 = (s16)(sx + FUN_0600b2ac(obj->unk98, box[0], scale_x));
    x1 = (s16)(x0 + FUN_0600b302(box[1], scale_x));
    y0 = (s16)(sy + FUN_0600b2ac(obj->unk9a, box[2], scale_y));
    y1 = (s16)(y0 + FUN_0600b302(box[3], scale_y));

    pts[0][0] = (s16)(x1 + pad);
    pts[0][1] = (s16)(y0 - pad);
    pts[1][0] = (s16)(x1 + pad);
    pts[1][1] = (s16)(y1 + pad);
    pts[2][0] = (s16)(x0 - pad);
    pts[2][1] = (s16)(y1 + pad);
    pts[3][0] = (s16)(x0 - pad);
    pts[3][1] = (s16)(y0 - pad);

    FUN_060b022c(0x03C1, 0x00C0, color, &pts[0][0], 0x0000FFFFU);
    box += 4;
test:
    if (box != 0 && box[1] != 0) {
        goto loop;
    }
}

/* ROM 0x0600884C */
// @func 0x0600884C DECOMPILED
void FUN_0600884c(void)
{
    u8 *rec = *(u8 **)(0x06057B60u + (s32)G_060BFBCC * 4);

    if (rec == 0) {
        return;
    }
    FUN_06006b20(0x060BFBD6u);
    FUN_06026614((u32)G_060BFBCC);
    FUN_06006a50();
    FUN_06006b20(0x060A75A8u);
    goto test;
loop:
    {
        u32 slot = FUN_060088c4(*(s16 *)rec);

        if (FUN_060091a2(*(s16 *)rec) == 0) {
            u8 *entry = FUN_06008958(*(s16 *)rec,
                                     (const char *)FUN_060088ea(*(s16 *)rec));

            *(u32 *)(entry + 28) = slot;
        }
        rec += 12;
    }
test:
    if (*(s16 *)rec >= 0) {
        goto loop;
    }
    FUN_06006a50();
    FUN_06026660();
}

/* ROM 0x060088C4 */
// @func 0x060088C4 DECOMPILED
u32 FUN_060088c4(s16 id)
{
    const s16 *rec = (const s16 *)0x0606C9D0u;

    goto test;
loop:
    if (*rec == id) {
        return (u32)rec;
    }
    rec += 12;
test:
    if (*rec > 0) {
        goto loop;
    }
    return 0x06057CA8u;
}

/* ROM 0x060088EA */
// @func 0x060088EA DECOMPILED
u8 *FUN_060088ea(s16 value)
{
    u8 *p = (u8 *)0x06057CC0u;

    p[3] = (u8)(value / 1000 + '0');
    p[4] = (u8)((value / 100) % 10 + '0');
    p[5] = (u8)((value % 100) / 10 + '0');
    p[6] = (u8)(value % 10 + '0');
    return p;
}

/* ROM 0x06008958 */
// @func 0x06008958 DECOMPILED
u8 *FUN_06008958(s16 id, const char *filename)
{
    volatile s32 alloc_flag = 1;
    u8 *obj;
    void *fp;
    u32 hdr[8];
    s16 chunk_hdr[2];
    u16 pal_buf[256];
    s16 char_hdr[4];
    s32 num_palettes;
    s32 num_chars;
    s32 active_count;
    s32 i;
    s32 tmp_size;
    void *tmp_buf;
    void *ptr;
    s32 pixel_bytes;
    u16 char_no;
    s32 color_mode;
    s32 color_bank;
    u16 vram_off;

    if (alloc_flag != 0) {
        obj = FUN_06009166();
        *(u32 *)(obj + 32) = G_060908C0;
        G_060908C0 = (u32)obj;
        *(s16 *)(obj + 0) = id;
    } else {
        obj = FUN_060091a2(id);
    }

    fp = FUN_06026d8a(filename);
    FUN_06026e00(fp, hdr, 32);

    if (alloc_flag != 0) {
        ptr = mkr_malloc((s32)hdr[1], 2);
        *(u32 *)(obj + 8) = (u32)ptr;
        if (ptr == 0) {
            FUN_06042e00(STR_NO_MEM);
            FUN_06042e04();
        }
    }

    FUN_06026e00(fp, (void *)(*(u32 *)(obj + 8)), (s32)hdr[1]);

    FUN_06026e00(fp, &num_palettes, 4);
    tmp_size = num_palettes << 2;
    tmp_buf = mkr_malloc(tmp_size, 2);
    if (tmp_buf == 0) {
        FUN_06042e00(STR_NO_MEM);
        FUN_06042e04();
    }
    FUN_06026e00(fp, tmp_buf, tmp_size);
    mkr_free(tmp_buf);

    if (alloc_flag != 0) {
        ptr = mkr_malloc(num_palettes << 3, 2);
        *(u32 *)(obj + 20) = (u32)ptr;
        if (ptr == 0) {
            FUN_06042e00(STR_NO_MEM);
            FUN_06042e04();
        }
    }

    *(u8 *)(obj + 18) = (u8)num_palettes;
    active_count = 0;
    for (i = 0; i < num_palettes; i++) {
        FUN_06026e00(fp, chunk_hdr, 4);
        FUN_06026e00(fp, pal_buf, (s32)chunk_hdr[1] << 1);
        if (alloc_flag != 0) {
            if (chunk_hdr[0] >= 64 && chunk_hdr[0] <= 66) {
                *(u8 *)(obj + 19) = 1;
            }
            if (chunk_hdr[0] >= 96 && chunk_hdr[0] <= 98) {
                *(u8 *)(obj + 19) = 2;
            }
            if (chunk_hdr[0] >= 80 && chunk_hdr[0] <= 95) {
                if (chunk_hdr[0] == 80) {
                    ptr = mkr_malloc(8, 2);
                    *(u32 *)(obj + 24) = (u32)ptr;
                    if (ptr == 0) {
                        FUN_06042e00(STR_NO_MEM);
                        FUN_06042e04();
                    }
                    FUN_06009372((void *)(*(u32 *)(obj + 24)),
                                 chunk_hdr[0], chunk_hdr[1], pal_buf);
                } else {
                    FUN_060093b6((void *)(*(u32 *)(obj + 24)),
                                 0, chunk_hdr[1], pal_buf);
                }
            } else {
                FUN_06009372((u8 *)(*(u32 *)(obj + 20)) + (active_count << 3),
                             chunk_hdr[0], chunk_hdr[1], pal_buf);
                if (*(s8 *)(obj + 19) == 1 || *(s8 *)(obj + 19) == 2 ||
                    chunk_hdr[0] <= 63) {
                    active_count++;
                }
            }
        }
    }

    *(u8 *)(obj + 17) = (u8)active_count;

    FUN_06026e00(fp, &num_chars, 4);
    tmp_size = num_chars << 2;
    tmp_buf = mkr_malloc(tmp_size, 2);
    if (tmp_buf == 0) {
        FUN_06042e00(STR_NO_MEM);
        FUN_06042e04();
    }
    FUN_06026e00(fp, tmp_buf, tmp_size);
    mkr_free(tmp_buf);

    *(u16 *)(obj + 12) = G_060A1432;
    *(u16 *)(obj + 14) = (u16)num_chars;
    if (G_060A1432 >= 0x0E00) {
        FUN_06042e00(STR_CHAR_OVER);
        FUN_06042e04();
    }

    for (i = 0; i < num_chars; i++) {
        FUN_06026e00(fp, char_hdr, 8);
        pixel_bytes = (s32)char_hdr[2] * (s32)char_hdr[3];
        if (char_hdr[0] == 0) {
            pixel_bytes /= 2;
        }
        char_no = G_060A1432;
        if (G_060A1432 >= 0x0E00) {
            FUN_06042e00(STR_CHAR_OVER);
            FUN_06042e04();
        }
        color_mode = (char_hdr[0] != 0) ? 32 : 0;
        color_bank = ((s32)chunk_hdr[0] << 4) & 0x03F0;
        FUN_060af756((s16)char_no, color_mode, color_bank,
                     (s32)char_hdr[2], (s32)char_hdr[3], 0);
        vram_off = FUN_060afa2c((s16)char_no);
        FUN_06026e00(fp, (void *)(VDP1_VRAM_BASE + ((u32)vram_off << 3)),
                     pixel_bytes);
        G_060A1432 = (u16)(G_060A1432 + 1);
    }

    FUN_06026e60(fp);
    return obj;
}

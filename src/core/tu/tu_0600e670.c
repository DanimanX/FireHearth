/* Translation unit tu_0600e670 (0x0600E670..0x0600EA06, 918 bytes) */
#include "sh2.h"

extern void FUN_060af91c(u16 v);
typedef struct {
    s16 id;         /* +0x00 */
    u8  pad02[6];
    u32 data_ptr;   /* +0x08 */
    s16 start_char; /* +0x0C */
    s16 spr_num;    /* +0x0E */
    u8  pad10;
    s8  pal_count;  /* +0x11 */
    s8  pal_num;    /* +0x12 */
    s8  f13;        /* +0x13 */
    u32 pal_slots;  /* +0x14 */
} Ent_0600e740;

extern Ent_0600e740 *FUN_060091a2(u32 id);
extern Ent_0600e740 *FUN_06009166(void);
extern void          FUN_06009198(Ent_0600e740 *ent);
extern void FUN_06055f78(void *dst, u32 src, u32 len);
extern u32  FUN_06006648(u32 size);
extern void FUN_06042e00(const char *fmt, ...);
extern void FUN_06042e04(void);
extern void FUN_06009372(u32 slot, s16 pal_id, s16 count, u16 *buf);
extern s32  FUN_060afa2c(s16 char_no);
extern void FUN_060af756(s16 char_no, s32 a1, s32 mode, s16 w, s16 h, u32 data);

void FUN_0600e698(void);
void FUN_0600e6c0(void);
void FUN_0600e700(s32 idx);
Ent_0600e740 *FUN_0600e740(u32 *stream);

#define G_TBL_AB80   ((u16 *)0x0609AB80)
#define G_COUNTER_32 (*(u16 *)0x060A1432)
#define G_IDX_FC30   (*(s8  *)0x060BFC30)
#define G_IDX_4834   (*(s8  *)0x060A4834)
#define G_PTR_A6DC   ((u32 *)0x0605A6DC)

/* ROM 0x0600E670 */
// @func 0x0600E670 DECOMPILED
void FUN_0600e670(void)
{
    G_TBL_AB80[0] = G_COUNTER_32;
    G_TBL_AB80[1] = (u16)(G_TBL_AB80[0] + 0x100);
    G_TBL_AB80[2] = (u16)(G_TBL_AB80[1] + 0x100);
    G_COUNTER_32 = (u16)(G_TBL_AB80[2] + 0x100);
    FUN_0600e698();
}

/* ROM 0x0600E698 */
// @func 0x0600E698 DECOMPILED
void FUN_0600e698(void)
{
    u16 saved = G_COUNTER_32;

    G_COUNTER_32 = G_TBL_AB80[G_IDX_FC30];
    FUN_0600e700(G_IDX_FC30);
    G_COUNTER_32 = saved;
}

/* ROM 0x0600E6C0 */
// @func 0x0600E6C0 DECOMPILED
void FUN_0600e6c0(void)
{
    u16 i;
    u16 base = G_TBL_AB80[G_IDX_4834];

    for (i = 0; i < 256; i++) {
        FUN_060af91c((u16)(base + i));
    }
}

/* ROM 0x0600E700 */
// @func 0x0600E700 DECOMPILED
void FUN_0600e700(s32 idx)
{
    u32 base;
    u32 p;
    s32 i;

    base = G_PTR_A6DC[1] + 4;
    p = base + ((*(u32 *)(base + idx * 4) >> 2) << 2);
    for (i = idx * 4; i < idx * 4 + 4; i++) {
        FUN_0600e740(&p);
    }
}

/* ROM 0x0600E740 */
// @func 0x0600E740 DECOMPILED
Ent_0600e740 *FUN_0600e740(u32 *stream)
{
    u32 file_hdr[8];
    s16 pal_info[2];
    u16 pal_buf[256];
    s16 spr_hdr[4];
    u32 id;
    Ent_0600e740 *ent;
    s32 is_new;
    s32 pal_num;
    s32 spr_num;
    s32 pal_idx;
    s32 i;
    s32 j;
    u32 ptr;
    s16 char_no;
    u16 vram_off;
    s32 pix_bytes;

    id = *(u32 *)(*stream);
    *stream += 4;
    ent = FUN_060091a2(id);
    if (ent == 0) {
        is_new = 1;
    } else {
        is_new = 0;
    }

    if (is_new != 0) {
        ent = FUN_06009166();
        FUN_06009198(ent);
        ent->id = (s16)id;
    }

    FUN_06055f78(file_hdr, *stream, 32);
    *stream += 32;
    if (is_new != 0) {
        ent->data_ptr = *stream;
    }

    *stream += file_hdr[1];
    pal_num = *(s32 *)(*stream);
    *stream += 4 + ((u32)pal_num << 2);
    if (is_new != 0) {
        ptr = FUN_06006648((u32)pal_num << 3);
        ent->pal_slots = ptr;
        if (ptr == 0) {
            FUN_06042e00((const char *)0x060A7750);
            FUN_06042e04();
        }
        ent->pal_num = (s8)pal_num;
    }

    pal_idx = 0;
    for (i = 0; i < pal_num; i++) {
        FUN_06055f78(pal_info, *stream, 4);
        *stream += 4;
        FUN_06055f78(pal_buf, *stream, (u32)((s32)pal_info[1] << 1));
        *stream += (u32)((s32)pal_info[1] << 1);

        for (j = 0; j < (s32)pal_info[1]; j++) {
            pal_buf[j] = (u16)(pal_buf[j] | 0x8000);
        }

        if (is_new != 0) {
            FUN_06009372(ent->pal_slots + ((u32)pal_idx << 3),
                         pal_info[0], pal_info[1], pal_buf);
            ent->f13 = 0;
        }
        pal_idx++;
    }

    if (is_new != 0) {
        ent->pal_count = (s8)pal_idx;
    }

    spr_num = *(s32 *)(*stream);
    *stream += 4 + ((u32)spr_num << 2);
    if (is_new != 0) {
        ent->start_char = *(s16 *)0x060A1432;
        ent->spr_num = (s16)spr_num;
    }

    if ((s32)*(u16 *)0x060A1432 >= 3584) {
        FUN_06042e00((const char *)0x060A7778);
        FUN_06042e04();
    }

    for (i = 0; i < spr_num; i++) {
        FUN_06055f78(spr_hdr, *stream, 8);
        *stream += 8;

        if ((s32)*(u16 *)0x060A1432 >= 3584) {
            FUN_06042e00((const char *)0x060A7778);
            FUN_06042e04();
        }
        char_no = *(s16 *)0x060A1432;
        *(s16 *)0x0609AB86 = char_no;
        *(u32 *)0x0609AB88 = *(u32 *)0x060C3BE0 + (u32)*(u16 *)0x0609AB86 * 10;

        vram_off = (u16)FUN_060afa2c(char_no);
        *(u32 *)0x0609AB8C = 0x25C00000 + ((u32)vram_off << 3);
        *(u32 *)0x0609AB90 = *(u32 *)(spr_hdr + 0);
        *(u32 *)0x0609AB94 = *(u32 *)(spr_hdr + 2);

        FUN_060af756(char_no, 0, ((s32)pal_info[0] << 4) & 0x03F0,
                     spr_hdr[2], spr_hdr[3], *stream);

        pix_bytes = ((s32)spr_hdr[2] * (s32)spr_hdr[3]) / 2;
        *stream += (u32)pix_bytes;
        *(s16 *)0x060A1432 = (s16)(*(s16 *)0x060A1432 + 1);
    }

    return ent;
}

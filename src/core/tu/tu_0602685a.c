/* Translation unit tu_0602685a (0x0602685A..0x06026E00, 8 functions) */
#include "sh2.h"

typedef struct {
    u32 words[9];
} struct_36_t;

typedef struct {
    u32 v[4];
} layer4_t;

typedef struct {
    u32 a;
    u32 b;
} pair_t;

extern void        FUN_060287a0(s32 mode);
extern s16         FUN_06028244(s32 x, s32 y);
extern struct_36_t FUN_06027e9a(s16 id);
extern void        FUN_06026688(void);
extern void        FUN_06029ac0(s32 mode, ...);
extern void        FUN_0602650c(void);
extern void        FUN_06006b20(void *ptr);
extern void        mkr_strcat(char *dst, const char *src);
extern void       *FUN_06006830(const char *path);
extern void        FUN_06029700(void);
extern void        FUN_06026efe(void *handle);
extern void        FUN_06026eca(void *handle, u32 offset);
extern void        FUN_06026ffc(u32 layer, void *handle);
extern void        FUN_06027210(u32 layer);
extern void        FUN_0602798a(u32 layer);
extern void        FUN_06027354(u32 layer, void *handle);
extern void        FUN_06027754(u32 layer, void *handle);
extern void        FUN_0602781a(u32 layer, void *handle);
extern void        FUN_06027ba8(void);
extern void        FUN_0602b79c(void *handle, s16 param);
extern void        FUN_06006938(void *handle);
extern void        FUN_06006a50(void);
extern void        FUN_0601db88(s16 param);
extern s16         FUN_06027f50(s16 stage_id);
extern void        FUN_06007be6(s32 flag);
extern void        FUN_060ab330(s16 id, void *dst);
extern void        FUN_0601db64(s32 id);
extern s32         FUN_06055d2c(const char *a, const char *b);
extern void        FUN_06006952(u32 a0, u32 a1, u32 a2);

/* @func 0x0602685A DECOMPILED */
void FUN_0602685a(void)
{
    s32 *pos = (s32 *)0x060A47D0;
    u8 *tbl = (u8 *)0x060BFBDE;
    s16 i;

    *(u32 *)0x060A47A4 = 0;
    pos[0] = -1;
    pos[1] = -1;
    for (i = 0; i < 82; i++) {
        tbl[i] = 0;
    }
}

/* @func 0x06026884 DECOMPILED */
void FUN_06026884(void)
{
    s16 *idx = (s16 *)0x060BFBCC;
    s8 *tbl = (s8 *)0x060BFBDE;
    s8 v = tbl[*idx];

    if (v != 0) {
        *idx = v;
    }
}

/* @func 0x0602689A DECOMPILED */
void FUN_0602689a(void)
{
    s16 v;

    v = *(s16 *)0x060BFBCC;
    if (v == 16) {
        if (*(s16 *)0x06069BB6 == 1) {
            u8 **spr = (u8 **)0x060A481C;

            FUN_060287a0(4);
            *(s16 *)0x06069BB4 = 2;
            *(s16 *)0x060A47AA = 1;
            *(s16 *)0x06069BB6 = 0;

            spr[0][0x60] = 1;
            spr[1][0x60] = spr[0][0x60];
            spr[2][0x60] = spr[0][0x60];
        } else {
            FUN_060287a0(3);
        }
    } else if (v == 33 || v == 35) {
        FUN_060287a0(3);
    } else if (v == 70) {
        FUN_060287a0(1);
    }
}

/* @func 0x06026914 DECOMPILED */
void FUN_06026914(void)
{
    layer4_t layers;
    char path[16];
    pair_t *pos_buf;
    u16 *wbuf;
    u32 *lbuf;
    u32 *lbuf2;
    s32 *spawn_pos;
    u8 *stage_ctx;
    s16 *stage_info;
    u8 *stage_entry;
    void *file_handle;
    u32 i;
    u8 *hdr;
    s16 *tbl;
    u8 *dst;
    void (*init_cb)(void *);

    /* Copy default layer identifiers */
    layers = *(layer4_t *)0x060A7D30;

    /* Reset stage/camera globals */
    *(u8 *)0x0609C1EE = 0;

    pos_buf = (pair_t *)0x060A47B0;
    pos_buf[0].a = 0;
    pos_buf[0].b = 0;
    pos_buf[1] = pos_buf[0];
    pos_buf[2] = pos_buf[0];
    pos_buf[3] = pos_buf[0];

    *(u16 *)0x060A47F0 = 0;
    *(u32 *)0x060A16A8 = 0x060C2654;
    *(u16 *)0x0609C1E2 = 0;
    *(u8 *)0x060A16B4 = 0;

    wbuf = (u16 *)0x060A16B8;
    wbuf[0] = 0;
    wbuf[1] = 0;
    wbuf[2] = 0;
    wbuf[3] = 0;
    wbuf[4] = 0;

    lbuf = (u32 *)0x060A16F4;
    lbuf[0] = 0;
    lbuf[1] = 0;
    lbuf[2] = 0;
    lbuf[3] = 0;

    *(u16 *)0x060A1704 = 0;

    lbuf = (u32 *)0x060A171C;
    lbuf2 = (u32 *)0x060A1710;
    lbuf[0] = 0;
    lbuf2[0] = 0;
    lbuf[1] = 0;
    lbuf2[1] = 0;
    lbuf[2] = 0;
    lbuf2[2] = 0;

    *(u32 *)0x0609C1E8 = 0;
    *(u32 *)0x060A172C = 0;
    *(u32 *)0x060A1728 = 0;

    lbuf = (u32 *)0x060A1730;
    lbuf[0] = 0x00008000;
    lbuf[1] = 0x00008000;

    *(s8 *)0x060A16E0 = -1;
    *(u8 *)0x060A47F4 = 0;
    *(s32 *)0x060A1744 = -1;
    *(s16 *)0x060A174C = -1;
    *(s16 *)0x060A47A8 = -1;
    *(u16 *)0x0609C1E4 = 0;
    *(u16 *)0x060A47AA = 0;
    *(u16 *)0x06069BB4 = 0;

    /* Determine initial room/area from spawn coordinates or entry ID */
    spawn_pos = (s32 *)0x060A47D0;
    stage_ctx = (u8 *)0x060A1458;
    stage_info = (s16 *)0x060BFBCC;

    if (spawn_pos[0] > 0 && spawn_pos[0] < 0x08000000 &&
        spawn_pos[1] > 0 && spawn_pos[1] < 0x08000000) {
        *(s16 *)(stage_ctx + 32) = FUN_06028244(spawn_pos[0], spawn_pos[1]);
    } else if (stage_info[1] == 0) {
        *(s16 *)(stage_ctx + 32) = 0;
        *(s16 *)(stage_ctx + 34) = 0;
    } else {
        *(struct_36_t *)stage_ctx = FUN_06027e9a(stage_info[1]);
    }

    stage_info[1] = 0;
    *(u16 *)0x0609C1EC = 0;
    FUN_06026688();

    FUN_06029ac0(0);
    FUN_0602650c();

    /* Load stage metadata from stage table (52 bytes per entry) */
    stage_info[2] = (s16)*(s8 *)((u8 *)0x06068B0C + (s16)(stage_info[0] * 52) + 4);
    *(u32 *)0x060A16E4 = *(u32 *)((u8 *)0x06068B0C + (s16)(stage_info[0] * 52) + 36);
    *(u32 *)0x060A16E8 = *(u32 *)((u8 *)0x06068B0C + (s16)(stage_info[0] * 52) + 40);
    *(u32 *)0x060A16EC = 0;
    *(u32 *)0x060A16F0 = 0;

    FUN_06006b20((u8 *)stage_info + 10);
    FUN_0602689a();

    /* Build stage data filename and open it */
    path[0] = ((const char *)0x060A7D40)[0];
    path[1] = ((const char *)0x060A7D40)[1];
    path[2] = ((const char *)0x060A7D40)[2];
    stage_entry = (u8 *)0x06068B0C + (s16)(stage_info[0] * 52);
    mkr_strcat(path, (const char *)stage_entry);
    mkr_strcat(path, (const char *)0x060A7D44);

    *(u32 *)0x0609BF70 = 0;
    *(u32 *)0x0609BF74 = 0;
    file_handle = FUN_06006830(path);
    FUN_06029700();
    FUN_06026efe(file_handle);

    /* Load up to 4 map layers */
    hdr = (u8 *)0x0609C0E0;
    for (i = 0; i < 4; i++) {
        if (*(u32 *)(0x0609BF1C + (i << 2)) != 0) {
            *(u32 *)0x0609BF74 = *(u32 *)(0x0609BF30 + (i << 2));
            FUN_06026eca(file_handle, 0);
            FUN_06026ffc(layers.v[i], file_handle);
            FUN_06027210(layers.v[i]);
            if (i == 0) {
                FUN_0602798a(layers.v[i]);
            }
            if (*(u32 *)(hdr + 36) != 0) {
                FUN_06026eca(file_handle, *(u32 *)(hdr + 32) + 16);
                FUN_06027354(layers.v[i], file_handle);
            }
            if (*(u32 *)(hdr + 52) != 0) {
                FUN_06026eca(file_handle, *(u32 *)(hdr + 48) + 16);
                FUN_06027754(layers.v[i], file_handle);
            }
            if (*(u32 *)(hdr + 68) != 0) {
                FUN_06026eca(file_handle, *(u32 *)(hdr + 64) + 16);
                FUN_0602781a(layers.v[i], file_handle);
            }
        }
    }

    /* Invoke per-stage custom loader callback */
    stage_entry = (u8 *)0x06068B0C + (s16)(stage_info[0] * 52);
    init_cb = *(void (**)(void *))(stage_entry + 24);
    init_cb(file_handle);

    FUN_06027ba8();

    *(u32 *)0x0609BF74 = *(u32 *)0x0609BF50;
    FUN_06026eca(file_handle, 0);
    FUN_0602b79c(file_handle, stage_info[2]);

    FUN_06006938(file_handle);
    FUN_06006a50();

    stage_entry = (u8 *)0x06068B0C + (s16)(stage_info[0] * 52);
    FUN_06029ac0((s32)*(s8 *)(stage_entry + 3));
    FUN_0601db88(983);

    if (FUN_06027f50(stage_info[0]) != 0) {
        FUN_06007be6(1);
    } else {
        FUN_06007be6(0);
    }

    tbl = (s16 *)0x0606865E;
    dst = (u8 *)0x060A14E0;
    FUN_060ab330(tbl[0], dst);
    FUN_060ab330(tbl[1], dst + 76);
    FUN_060ab330(tbl[2], dst + 152);
    FUN_060ab330(tbl[3], dst + 228);

    FUN_0601db64((s32)stage_info[0] + 7100);
}

/* @func 0x06026D16 DECOMPILED */
void *FUN_06026d16(const char *name)
{
    u8 *base = (u8 *)0x25E00000;
    u8 *entry;
    u32 count;

    if (*(u32 *)0x060A47A4 == 0) {
        return (void *)0;
    }

    count = *(u32 *)(base + 16);
    entry = base + 24;
    while (count-- != 0) {
        if (FUN_06055d2c((const char *)entry, name) == 0) {
            u32 *out = (u32 *)0x0609C1F0;
            out[0] = 0x25E00000 + *(u32 *)(entry + 16);
            out[1] = *(u32 *)(entry + 20);
            return (void *)0x0609C1F0;
        }
        entry += 24;
    }

    return (void *)0;
}

/* @func 0x06026D64 DECOMPILED */
u32 FUN_06026d64(u32 *p)
{
    if (*p >= 0x25E00000u && *p < 0x25E80000u) {
        return 1;
    }
    return 0;
}

/* @func 0x06026D8A DECOMPILED */
void *FUN_06026d8a(const char *name)
{
    void *r = FUN_06026d16(name);

    if (r == (void *)0) {
        r = FUN_06006830(name);
    }
    return r;
}

/* @func 0x06026DAC DECOMPILED */
void FUN_06026dac(u32 a0, u32 a1, u32 a2)
{
    if (a2 != 0) {
        *(u32 *)0x0609BF70 += a2;
        FUN_06006952(a0, a1, a2);
    }
}

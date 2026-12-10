/* ROM 0x06026914 */
// @func 0x06026914 DECOMPILED
#include "sh2.h"

typedef struct {
    u32 words[9];
} struct_36_t;

extern s16         FUN_06028244(s32 x, s32 y);
extern struct_36_t FUN_06027e9a(s16 id);
extern void        FUN_06026688(void);
extern void        FUN_06029ac0(s32 mode, ...);
extern void        FUN_0602650c(void);
extern void        FUN_06006b20(void *ptr);
extern void        FUN_0602689a(void);
extern void        FUN_06056334(char *dst, const char *src);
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

void FUN_06026914(void)
{
    u32 layers[4];
    char path[16];
    u32 *pos_buf;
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
    layers[0] = *(u32 *)0x060A7D30;
    layers[1] = *(u32 *)0x060A7D34;
    layers[2] = *(u32 *)0x060A7D38;
    layers[3] = *(u32 *)0x060A7D3C;

    /* Reset stage/camera globals */
    *(u8 *)0x0609C1EE = 0;

    pos_buf = (u32 *)0x060A47B0;
    pos_buf[0] = 0;
    pos_buf[1] = 0;
    pos_buf[2] = pos_buf[0];
    pos_buf[3] = pos_buf[1];
    pos_buf[4] = pos_buf[0];
    pos_buf[5] = pos_buf[1];
    pos_buf[6] = pos_buf[0];
    pos_buf[7] = pos_buf[1];

    *(u16 *)0x060A47F0 = 0;
    *(u32 *)0x060A16A8 = 0x060C2654;
    *(u16 *)0x0609C1E2 = 0;
    *(u8 *)0x060A16B4 = 0;

    *(u16 *)0x060A16B8 = 0;
    *(u16 *)0x060A16BA = 0;
    *(u16 *)0x060A16BC = 0;
    *(u16 *)0x060A16BE = 0;
    *(u16 *)0x060A16C0 = 0;

    *(u32 *)0x060A16F4 = 0;
    *(u32 *)0x060A16F8 = 0;
    *(u32 *)0x060A16FC = 0;
    *(u32 *)0x060A1700 = 0;

    *(u16 *)0x060A1704 = 0;

    *(u32 *)0x060A171C = 0;
    *(u32 *)0x060A1710 = 0;
    *(u32 *)0x060A1720 = 0;
    *(u32 *)0x060A1714 = 0;
    *(u32 *)0x060A1724 = 0;
    *(u32 *)0x060A1718 = 0;

    *(u32 *)0x0609C1E8 = 0;
    *(u32 *)0x060A172C = 0;
    *(u32 *)0x060A1728 = 0;

    *(u32 *)0x060A1730 = 0x00008000;
    *(u32 *)0x060A1734 = 0x00008000;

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
    stage_entry = (u8 *)0x06068B0C + (s16)(stage_info[0] * 52);
    stage_info[2] = (s16)*(s8 *)(stage_entry + 4);
    *(u32 *)0x060A16E4 = *(u32 *)(stage_entry + 36);
    *(u32 *)0x060A16E8 = *(u32 *)(stage_entry + 40);
    *(u32 *)0x060A16EC = 0;
    *(u32 *)0x060A16F0 = 0;

    FUN_06006b20((u8 *)stage_info + 10);
    FUN_0602689a();

    /* Build stage data filename and open it */
    path[0] = ((const char *)0x060A7D40)[0];
    path[1] = ((const char *)0x060A7D40)[1];
    path[2] = ((const char *)0x060A7D40)[2];
    stage_entry = (u8 *)0x06068B0C + (s16)(stage_info[0] * 52);
    FUN_06056334(path, (const char *)stage_entry);
    FUN_06056334(path, (const char *)0x060A7D44);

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
            FUN_06026ffc(layers[i], file_handle);
            FUN_06027210(layers[i]);
            if (i == 0) {
                FUN_0602798a(layers[i]);
            }
            if (*(u32 *)(hdr + 36) != 0) {
                FUN_06026eca(file_handle, *(u32 *)(hdr + 32) + 16);
                FUN_06027354(layers[i], file_handle);
            }
            if (*(u32 *)(hdr + 52) != 0) {
                FUN_06026eca(file_handle, *(u32 *)(hdr + 48) + 16);
                FUN_06027754(layers[i], file_handle);
            }
            if (*(u32 *)(hdr + 68) != 0) {
                FUN_06026eca(file_handle, *(u32 *)(hdr + 64) + 16);
                FUN_0602781a(layers[i], file_handle);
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

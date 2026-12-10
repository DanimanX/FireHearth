/* ROM 0x0603E4B4 */
// @func 0x0603E4B4 DECOMPILED
#include "sh2.h"

extern s32   FUN_060304a2(void);
extern s32   FUN_0603049c(void);
extern s32   FUN_060311cc(s32 size);
extern u32   FUN_060311c6(void);
extern u8   *FUN_06006648(s32 size);
extern void  FUN_06042e00(void *msg);
extern void  FUN_06042e04(void);
extern void *FUN_06031654(s32 slot);
extern s32   FUN_060313be(void *name, u8 *buf);
extern void  thunk_thunk_FUN_06006706(void *ptr);
extern void  FUN_06041938(s32 row, s32 icon);

void FUN_0603e4b4(void)
{
    u32 *pat_src;
    u32 pat_words[3];
    u8 *pattern;
    u8 dir_buf[360];
    s8 *default_status;
    s8 *valid_list;
    s8 *slot_tbl;
    s32 save_size;
    s32 i;
    s32 base;
    s32 count;
    s32 j;
    u8 *ent;
    u16 slot;
    u8 c8;
    u8 c16;
    u8 c19;
    s32 found_cnt;
    u8 *buf;
    void *name;
    s8 slot_id;
    s8 val;
    u32 bup_tbl;
    s32 (*bup_dir)(u32 dev, u8 *pat, s32 max_cnt, u8 *out);

    pat_src = (u32 *)0x060A954C;
    pat_words[0] = pat_src[0];
    pat_words[1] = pat_src[1];
    pat_words[2] = pat_src[2];
    pattern = (u8 *)pat_words;

    default_status = (s8 *)0x0607488C;
    valid_list = (s8 *)0x060A49FC;
    slot_tbl = (s8 *)0x060A4A5F;

    if (*(volatile s8 *)0x060A4D1D == 0) {
        save_size = FUN_060304a2() - FUN_0603049c();
        if (FUN_060311cc(save_size) > 0) {
            *default_status = 0;
        } else {
            *default_status = -1;
        }

        for (i = 0; i < 99; i++) {
            slot_tbl[i * 2] = 0;
            slot_tbl[i * 2 + 1] = -2;
        }

        for (base = 0; base < 99; base += 10) {
            if (base > 99) {
                pattern[8] = (u8)((base % 1000) / 100 + '0');
            }
            pattern[9] = (u8)((base % 100) / 10 + '0');
            pattern[10] = 0;

            bup_tbl = *(u32 *)0x06000354;
            bup_dir = *(s32 (**)(u32, u8 *, s32, u8 *))(bup_tbl + 28);
            count = bup_dir(FUN_060311c6(), pattern, 10, dir_buf);

            for (j = 0; j < count; j++) {
                ent = dir_buf + j * 36;
                c8 = ent[8];
                if (c8 == '_') {
                    slot = 0;
                } else {
                    slot = (u16)((u16)(c8 - '0') * 100U);
                }
                slot = (u16)(slot + (u16)(ent[9] - '0') * 10U + (u16)(ent[10] - '0'));

                if (slot <= 99U) {
                    slot_tbl[(u32)slot * 2U] = 1;
                    c16 = ent[16];
                    if (c16 >= 'A' && c16 <= 'z') {
                        c19 = ent[19];
                        if (c19 == '/' || c19 == '-') {
                            slot_tbl[(u32)slot * 2U + 1U] =
                                (s8)(((s32)(s8)c16 - 'A') << 1);
                            if (c19 == '/') {
                                slot_tbl[(u32)slot * 2U + 1U] =
                                    (s8)(slot_tbl[(u32)slot * 2U + 1U] + 1);
                            }
                        }
                    }
                }
            }
        }

        found_cnt = 0;
        for (i = 0; i < 99; i++) {
            if (slot_tbl[i * 2] == 1) {
                if (slot_tbl[i * 2 + 1] == -2) {
                    buf = FUN_06006648(save_size);
                    if (buf == (u8 *)0) {
                        FUN_06042e00((void *)0x060A9558);
                        FUN_06042e04();
                    }
                    name = FUN_06031654(i);
                    if (FUN_060313be(name, buf) < 0) {
                        FUN_06042e00((void *)0x060A957C);
                        FUN_06042e04();
                    }
                    slot_tbl[i * 2 + 1] = (s8)buf[3];
                    thunk_thunk_FUN_06006706(buf);
                }
                valid_list[found_cnt++] = (s8)i;
            } else {
                slot_tbl[i * 2 + 1] = *default_status;
            }
        }

        for (i = found_cnt; i < 99; i++) {
            valid_list[i] = -1;
        }
        *(volatile s8 *)0x060A4D1D = 1;
    }

    for (i = 0; i < 6; i++) {
        slot_id = valid_list[(u32)(*(volatile u16 *)0x0607442E) + (u32)i];
        if (slot_id == -1) {
            val = *default_status;
        } else {
            val = slot_tbl[(s32)slot_id * 2 + 1];
        }
        FUN_06041938(i, (s32)val + 56);
    }
}

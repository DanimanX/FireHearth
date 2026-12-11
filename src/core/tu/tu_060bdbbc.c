/* Translation unit tu_060bdbbc (0x060BDBBC..0x060BDC68, 172 bytes) */
#include "sh2.h"

extern void FUN_060b7a48(void *pkt);
extern u32  FUN_060b7a5a(u32 a, void *pkt, void *out);

typedef struct {
    u16 unk_00;
    u16 word_02;
    u8  byte_04;
    u8  unk_05;
    u16 word_06;
} Resp060BDBBC;

/* @func 0x060BDBBC DECOMPILED */
u32 FUN_060bdbbc(u32 *out1, u32 *out2, u32 *out3)
{
    u8 pkt[8];
    Resp060BDBBC resp;
    u32 ret;

    FUN_060b7a48(pkt);
    pkt[0] = 80;

    ret = FUN_060b7a5a(0, pkt, &resp);
    *out3 = resp.word_02;
    *out2 = resp.byte_04;
    *out1 = resp.word_06;

    return ret;
}

/* @func 0x060BDC18 DECOMPILED */
u32 FUN_060bdc18(u32 a, u32 *out)
{
    u8 pkt[8];
    Resp060BDBBC resp;
    u32 ret;

    FUN_060b7a48(pkt);
    pkt[0] = 81;
    pkt[4] = (u8)a;

    ret = FUN_060b7a5a(0, pkt, &resp);
    *out = resp.word_06;

    return ret;
}

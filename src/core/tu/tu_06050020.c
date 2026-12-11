/* Translation unit tu_06050020 (0x06050020..0x060507AC, 1932 bytes) */
#include "sh2.h"

extern void mkr_rand_next(void);
extern void FUN_0600ce9a(void);
extern void FUN_0600b006(void);

#define CALL_mkr_rand_next ((u32 (*)(void))(void *)mkr_rand_next)
#define CALL_0600ce9a ((s32 (*)(void *, u32))(void *)FUN_0600ce9a)
#define CALL_0600b006 ((void (*)(void *, const void *))(void *)FUN_0600b006)

typedef struct {
    u8 pad0[12];
    u8 state;
    u8 pad1[7];
    u8 sub[4];
    u8 prev_sel;
    u8 pad2[15];
    u32 f_28;
    u32 f_2c;
    u8 pad3[0xEE - 0x30];
    u16 sel;
} Obj50020;

/* @func 0x06050020 DECOMPILED */
void FUN_06050020(Obj50020 *obj)
{
    u32 v;

    obj->state = 4;
    do {
        v = CALL_mkr_rand_next() & 3;
        obj->sel = (u16)v;
    } while (obj->sel == obj->prev_sel);

    switch (v) {
    case 0:
        CALL_0600b006(obj->sub, (const void *)0x06082468);
        break;
    case 1:
        CALL_0600b006(obj->sub, (const void *)0x06082478);
        break;
    case 2:
        CALL_0600b006(obj->sub, (const void *)0x06082488);
        break;
    case 3:
        CALL_0600b006(obj->sub, (const void *)0x06082498);
        break;
    default:
        break;
    }

    obj->f_28 = 0;
    obj->f_2c = 0;
}

/* @func 0x0605008A DECOMPILED */
void FUN_0605008a(Obj50020 *record)
{
    u16 state;

    record->state = 4;
    state = (u16)(s16)(s8)CALL_0600ce9a(record, 1);
    record->sel = state;

    switch (record->sel) {
    case 0:
        CALL_0600b006(record->sub, (const void *)0x06082468);
        break;
    case 1:
        CALL_0600b006(record->sub, (const void *)0x06082478);
        break;
    case 2:
        CALL_0600b006(record->sub, (const void *)0x06082488);
        break;
    case 3:
        CALL_0600b006(record->sub, (const void *)0x06082498);
        break;
    default:
        break;
    }

    record->f_28 = 0;
    record->f_2c = 0;
}

/* @func 0x060500EA MATCHING */
void FUN_060500ea(Obj50020 *p)
{
    p->state = 6;
    CALL_0600b006(p->sub, (const void *)0x060824A8);
    p->f_28 = 0;
    p->f_2c = 0;
}

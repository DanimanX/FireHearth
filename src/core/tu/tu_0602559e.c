/* Translation unit tu_0602559e (0x0602559E..0x06025634, 150 bytes) */
#include "sh2.h"

extern void FUN_0602345a(void *p);
extern void FUN_0600affc(void *p, void *q);
extern void FUN_0600b006(void *p, void *q);

typedef struct {
    u8 pad[0x6C];
    u16 flags;
} SubObj2559e;

typedef struct {
    u8 pad[0x14];
    SubObj2559e sub;
} Obj2559e;

typedef struct {
    u8 pad0[0xFC];
    u32 f_fc;
    u32 f_100;
    u32 f_104;
    u32 *table;
    u8 idx;
} Obj255d8;

/* @func 0x0602559E DECOMPILED */
void FUN_0602559e(Obj2559e *obj)
{
    SubObj2559e *sub;
    FUN_0602345a(&obj->sub);
    sub = &obj->sub;
    sub->flags &= (u16)~1;
    sub->flags &= (u16)~4;
    FUN_0600affc(&obj->sub, (void *)0x0605ECAC);
    FUN_0600b006(&obj->sub, (void *)0x060A7B50);
}

/* @func 0x060255D8 DECOMPILED */
void FUN_060255d8(Obj255d8 *obj)
{
    obj->f_fc = obj->table[obj->idx * 2];
    obj->f_100 = obj->table[obj->idx * 2 + 1];
}

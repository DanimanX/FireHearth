/* Translation unit tu_06007ccc (0x06007CCC..0x06007E92, 454 bytes)
 *
 * Record allocation, three-way creation dispatch, handle-to-render-entry
 * instantiation, and unnamed bucket-search helper at 0x06007DBA.
 */
#include "sh2.h"

typedef struct {
    u32 unk00;
    u32 unk04;
    u32 unk08;
    u32 unk0c;
    u8  f10;
    u8  pad11[11];
    void *f1c;
} Obj_06007d3e;

typedef struct {
    u32 unk00;
    u32 f04;
    u32 unk08;
    u32 unk0c;
    u32 unk10;
    s8  f14;
} Rec_06007d3e;

typedef struct {
    u8  pad00[134];
    u8  f86;
    u8  f87;
    u8  pad88[56];
    Obj_06007d3e *fC0;
} Out_06007d3e;

typedef struct Node_06007dba {
    u32 unk00;
    struct Node_06007dba *next;
} Node_06007dba;

#define G_060A1368 ((u8 *)0x060A1368)

extern void FUN_06055fbc(u32 dst, u32 val, u32 n);
extern u32  FUN_06005308(u32 a0, u32 idx);
extern u32  FUN_06005324(u32 obj, u32 value);
extern u32  FUN_0600539a(u32 a0, u32 a1);
extern Obj_06007d3e *FUN_060091a2(u32 handle);
extern void FUN_06042e00(u32 message);
extern void FUN_06042e04(void);
extern void FUN_06008edc(Out_06007d3e *handle, u32 arg, Rec_06007d3e *record);
extern void FUN_06009108(Out_06007d3e *handle, Obj_06007d3e *object);
extern void FUN_060092ae(Obj_06007d3e *object);
extern void *FUN_06007f10(Node_06007dba *head, u16 id, u16 sub);

u32 FUN_06007cf4(u32 a, u32 b, u32 mode, u32 d);

/* ROM 0x06007CCC */
// @func 0x06007CCC DECOMPILED
u32 FUN_06007ccc(u32 a, u32 b)
{
    u32 rec = FUN_06007cf4(a, 0, 0, b);

    ((void (*)(u32, u32, u32))(void *)FUN_06055fbc)(rec + 0x14, 0, 284);
    return rec;
}

/* ROM 0x06007CF4 */
// @func 0x06007CF4 DECOMPILED
u32 FUN_06007cf4(u32 a, u32 b, u32 mode, u32 d)
{
    switch (mode) {
    case 0:
        a = FUN_06005308(a, d);
        break;
    case 1:
        a = FUN_06005324(b, a);
        break;
    case 2:
        a = FUN_0600539a(b, a);
        break;
    }
    return a;
}

/* ROM 0x06007D3E */
// @func 0x06007D3E DECOMPILED
Out_06007d3e *FUN_06007d3e(u16 handle)
{
    Obj_06007d3e *object;
    Rec_06007d3e *record;
    Out_06007d3e *handle_out;

    object = ((Obj_06007d3e *(*)(u32))(void *)FUN_060091a2)(handle);
    if (object == 0) {
        ((void (*)(u32))(void *)FUN_06042e00)(0x060A7564);
        ((void (*)(void))(void *)FUN_06042e04)();
    }

    record = (Rec_06007d3e *)object->f1c;
    if (record == 0) {
        ((void (*)(u32))(void *)FUN_06042e00)(0x060A7584);
        ((void (*)(void))(void *)FUN_06042e04)();
    }

    handle_out = (Out_06007d3e *)FUN_06007ccc(record->f04, (s32)record->f14);
    ((void (*)(Out_06007d3e *, u32, Rec_06007d3e *))(void *)FUN_06008edc)(handle_out, 0, record);
    ((void (*)(Out_06007d3e *, Obj_06007d3e *))(void *)FUN_06009108)(handle_out, object);

    handle_out->f86 = handle_out->f87 = object->f10;
    handle_out->fC0 = object;

    ((void (*)(Obj_06007d3e *))(void *)FUN_060092ae)(object);
    return handle_out;
}

/* ROM 0x06007DBA (unnamed function in symbols.txt) */
void *FUN_06007dba(u16 id, u16 sub)
{
    Obj_06007d3e *obj;
    Rec_06007d3e *rec;
    u8 *base;
    void *res;

    obj = ((Obj_06007d3e *(*)(u32))(void *)FUN_060091a2)(id);
    if (obj == 0) return 0;
    {
        rec = (Rec_06007d3e *)obj->f1c;
        base = G_060A1368;
        if (rec != 0) {
            return FUN_06007f10(((Node_06007dba *)(base + (s8)(rec->f14 * 20)))->next->next, id, sub);
        }
        res = FUN_06007f10(((Node_06007dba *)(base + 40))->next->next, id, sub);
        if (res != 0) return res;
        res = FUN_06007f10(((Node_06007dba *)(base + 20))->next->next, id, sub);
        if (res != 0) return res;
        res = FUN_06007f10(((Node_06007dba *)(base + 60))->next->next, id, sub);
        if (res != 0) return res;
        res = FUN_06007f10(((Node_06007dba *)(base + 0))->next->next, id, sub);
        if (res != 0) return res;
    }
    return 0;
}

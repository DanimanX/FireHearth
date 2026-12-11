/* Translation unit tu_0600aaa8 (0x0600AAA8..0x0600AC00, 344 bytes)
 *
 * Mode dispatch and entity spawning helpers (FUN_0600aaa8, FUN_0600ab36).
 */
#include "sh2.h"

extern void  FUN_0602c84c(s32 a0, s32 a1, s32 a2);
extern void  FUN_0601cf8c(s32 a0);
extern void  FUN_0601d0a6(s32 a0, s32 a1);
extern s32   FUN_0601d126(s32 a0, s32 a1);
extern void *FUN_06005308(void *callback, s32 list_id);
extern void  FUN_06055f78(void *dst, const void *src, s32 len);
extern void *FUN_060097d8(s32 arg);

typedef struct {
    void *f00;
    u8   pad04[8];
    u8   f0c;
    u8   f0d;
    u8   f0e;
    u8   pad0f;
    u8   f10;
    u8   f11;
    u16  f12;
    u16  f14;
    u8   pad16[42];
    u32  f40;
    u32  f44;
    u8   pad48[10];
    s16  f52;
    u8   pad54[48];
    u16  f84;
    u8   f86;
    u8   f87;
    u8   pad88[52];
    void *fbc;
    void *fc0;
    u8   padc4[40];
    void *fec;
    s16  ff0;
} Entity_0600aaa8;

typedef struct {
    u16 f00;
    u8  pad02[6];
    u32 f08;
    u16 f0c;
    u8  pad0e[2];
    u8  f10;
} Obj_0600aaa8;

/* ROM 0x0600AAA8 */
// @func 0x0600AAA8 DECOMPILED
void FUN_0600aaa8(Entity_0600aaa8 *param)
{
    switch (param->ff0) {
    case 0:
        FUN_0602c84c(0, 9, 0);
        FUN_0601cf8c(1);
        break;
    case 1:
        FUN_0602c84c(0, 9, 0);
        FUN_0601cf8c(10);
        break;
    case 2:
        FUN_0602c84c(0, 7, 0);
        FUN_0601d0a6(1, 0);
        break;
    case 3:
        FUN_0602c84c(0, 7, 0);
        FUN_0601d0a6(3, 0);
        break;
    case 4:
        FUN_0602c84c(0, 7, 0);
        FUN_0601d126(1, 0);
        break;
    case 5:
        FUN_0602c84c(0, 7, 0);
        FUN_0601d126(3, 0);
        break;
    }
}

/* ROM 0x0600AB36 */
// @func 0x0600AB36 DECOMPILED
void FUN_0600ab36(Entity_0600aaa8 *src, s32 arg2)
{
    Entity_0600aaa8 *ent;
    Obj_0600aaa8    *obj;
    Entity_0600aaa8 *s = src;
    u8   val;

    ent = (Entity_0600aaa8 *)FUN_06005308((void *)0x0600A668, 2);
    FUN_06055f78(&ent->f14, &s->f14, 284);

    ent->f0e = ent->f0d = ent->f0c = ent->f11 = ent->f10 = ent->f12 = 0;

    obj = (Obj_0600aaa8 *)FUN_060097d8(0);
    ent->f14 = obj->f00;
    ent->f44 = obj->f08;
    ent->f40 = 0;
    ent->f52 = -3;
    ent->f84 = obj->f0c;
    val = obj->f10;
    ent->f87 = val;
    ent->f86 = val;
    ent->fc0 = obj;
    ent->fec = src;
    ent->ff0 = (s16)arg2;

    FUN_0602c84c(3, 12, 0);
}

/* ROM 0x0600ABC2 */
void FUN_0600abc2(Entity_0600aaa8 *param)
{
    param->f00 = (void *)0x0600A668;
    param->ff0 = (s16)*(s8 *)((u8 *)param->fbc + 8);
}

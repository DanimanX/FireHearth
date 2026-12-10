/* Translation unit tu_060067cc (0x060067CC..0x06006938, 364 bytes)
 *
 * GFS (CD filesystem) initialization, simple file load wrappers, and stream
 * slot allocation sharing the literal pool at 0x060068E8..0x06006938.
 */
#include "sh2.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    void *unk8;
} GfsDirTbl;

typedef struct {
    s32 unk0;
    s32 unk4;
    void *buf;
    s32 handle;
    s16 unk10;
    s16 unk12;
} FileSlot;

#define G_0608F0A0 (*(s16 *)0x0608F0A0)
#define G_06057AF8 (*(u32 **)0x06057AF8)

#define CALL_06006C9C ((void (*)(void))0x06006C9C)
#define CALL_06006E04 ((void (*)(const char *, const char *))0x06006E04)
#define CALL_06042E00 ((void (*)(const char *, ...))0x06042E00)
#define CALL_06042E04 ((void (*)(void))0x06042E04)
#define CALL_06055FBC ((void (*)(void *, s32, s32))0x06055FBC)
#define CALL_060B4638 ((s32 (*)(s32, void *, GfsDirTbl *))0x060B4638)
#define CALL_060B4814 ((s32 (*)(const char *))0x060B4814)
#define CALL_060B48C4 ((s32 (*)(s32))0x060B48C4)
#define CALL_060B4BB6 ((s32 (*)(s32, s32, void *, s32))0x060B4BB6)
#define CALL_060B5140 ((void (*)(s32, s32))0x060B5140)
#define CALL_060B51FA ((void (*)(s32, s32))0x060B51FA)

/* ROM 0x060067CC */
// @func 0x060067CC DECOMPILED
void FUN_060067cc(void)
{
    GfsDirTbl *tbl = (GfsDirTbl *)0x06085178;

    tbl->unk0 = 1;
    tbl->unk8 = (void *)0x06085184;
    tbl->unk4 = 0x100;
    G_0608F0A0 = (s16)CALL_060B4638(8, (void *)0x06083FD8, tbl);
    CALL_06006C9C();
}

/* ROM 0x060067F0 */
// @func 0x060067F0 DECOMPILED
s32 FUN_060067f0(const char *name, void *buf)
{
    s32 fid;
    s32 ret;

    fid = CALL_060B4814(name);
    ret = CALL_060B4BB6(fid, 0, buf, -1);
    return ret;
}

/* ROM 0x06006810 */
// @func 0x06006810 DECOMPILED
s32 FUN_06006810(const char *name, void *buf)
{
    s32 fid;
    s32 ret;

    fid = CALL_060B4814(name);
    ret = CALL_060B4BB6(fid, 0, buf, -1);
    return ret;
}

/* ROM 0x06006830 */
// @func 0x06006830 DECOMPILED
FileSlot *FUN_06006830(const char *filename)
{
    FileSlot *slot;
    s32 idx;

    slot = (FileSlot *)0x06083F88;
    idx = 0;
    while (slot < (FileSlot *)0x06083F88 + 4) {
        if (slot->handle == 0) {
            break;
        }
        slot++;
        idx++;
    }

    if (slot >= (FileSlot *)0x06083F88 + 4) {
        CALL_06042E00((const char *)0x060A7258, filename);
        CALL_06042E00((const char *)0x060A7268);
        CALL_06042E04();
    }

    slot->handle = CALL_060B48C4(CALL_060B4814(filename));
    if (slot->handle == 0) {
        CALL_06006E04((const char *)0x060A7278, filename);
    }

    slot->unk4 = 0;
    slot->buf = G_06057AF8 + (idx * 0x2000) / 4;
    CALL_06055FBC(slot->buf, 0, 0x2000);
    slot->unk0 = 0;
    CALL_060B5140(slot->handle, 3);
    CALL_060B51FA(slot->handle, 4);
    slot->unk12 = 0;
    return slot;
}

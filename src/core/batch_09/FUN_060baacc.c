/* ROM 0x060BAACC */
// @func 0x060BAACC DECOMPILED
#include "sh2.h"

/* Dispatch table in High Work RAM: 16-byte entries, second handler pointer at
 * +0x0C. */
typedef struct {
    u8 pad[28];
    u32 idx;
} Ctx_060baacc;

typedef struct {
    u8 pad[12];
    Ctx_060baacc ctx;
} Obj_060baacc;

typedef void (*Handler_060baacc)(Ctx_060baacc *ctx);

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    Handler_060baacc fn;
} Entry_060baacc;

#define TAB_060C5930 ((Entry_060baacc *)0x060C5930)

/* Tail-dispatches through entry [ *(u32 *)(p+0x28) ] of the table at
 * 0x060C5930, calling its +0x0C field with (p+0x0C).  The context passed is
 * the sub-record starting at p+0x0C, whose own +0x1C is the index. */
void FUN_060baacc(Obj_060baacc *p)
{
    Ctx_060baacc *ctx = &p->ctx;
    u32 idx = ctx->idx;

    TAB_060C5930[idx].fn(ctx);
}

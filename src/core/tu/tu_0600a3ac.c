/* Translation unit tu_0600a3ac (0x0600A3AC..0x0600A488, 220 bytes)
 *
 * Per-frame object timer/flag update and 0x060908FC counter helpers.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_0600a3ac (94B): DECOMPILED (CLOSE 100% of 47 insns, 94/94 bytes
 *                         identical; pool slot 0x0600A468 is an unlinked
 *                         R_SH_DIR32 relocation to SHC runtime __bfxbs)
 *   - FUN_0600a456  (8B): MATCHING (8/8 bytes identical)
 *
 * Also contains two unlisted TU-local functions at 0x0600A40A and 0x0600A45E
 * that share the trailing literal pool (0x0600A464..0x0600A487).
 */
#include "sh2.h"

extern void FUN_06007ffc(void);
extern void FUN_0600affc(void);
extern void FUN_0600b006(void);

#define G_060908FC (*(u32 *)0x060908FC)

#define CALL_06007FFC ((void (*)(void *))(void *)FUN_06007ffc)
#define CALL_0600AFFC ((void (*)(void *, void *))(void *)FUN_0600affc)
#define CALL_0600B006 ((void (*)(void *, void *))(void *)FUN_0600b006)

typedef struct {
    u8 pad0[6];
    s8 flag : 2;
} SubObj_0600a3ac;

typedef struct {
    u8              pad0[12];
    s8              state;      /* +0x0C */
    u8              pad1[5];
    s16             timer;      /* +0x12 */
    u8              data[65];   /* +0x14 */
    u8              done;       /* +0x55 */
    u8              pad2[44];
    u16             flags;      /* +0x82 */
    u8              pad3[56];
    SubObj_0600a3ac *sub;       /* +0xBC */
} Obj_0600a3ac;

/* ROM 0x0600A3AC */
// @func 0x0600A3AC DECOMPILED
s32 FUN_0600a3ac(Obj_0600a3ac *obj)
{
    SubObj_0600a3ac *p = obj->sub;

    if (p != 0) {
        if (p->flag == 1) {
            CALL_06007FFC(obj);
        }
    }

    if (!(obj->flags & 2)) {
        if (--obj->timer < 0) {
            obj->timer = 0;
        }
    } else if (obj->timer == 0) {
        obj->flags &= 0xFFFB;
        return 1;
    }

    return 0;
}

/* Unlisted internal function at 0x0600A40A */
void FUN_0600a40a(Obj_0600a3ac *obj)
{
    switch (obj->state) {
    case 0:
        CALL_0600AFFC(obj->data, (void *)0x06057E50);
        CALL_0600B006(obj->data, (void *)0x06057E54);
        obj->state++;
        break;
    case 1:
        if (obj->done != 0) {
            CALL_06007FFC(obj);
            G_060908FC++;
        }
        break;
    }
}

/* ROM 0x0600A456 */
// @func 0x0600A456 MATCHING
void FUN_0600a456(void)
{
    G_060908FC = 0;
}

/* Unlisted internal function at 0x0600A45E */
u32 FUN_0600a45e(void)
{
    return G_060908FC;
}

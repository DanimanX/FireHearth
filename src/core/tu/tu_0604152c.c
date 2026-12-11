/* Translation unit tu_0604152c (0x0604152C..0x06041670, 324 bytes)
 *
 * Stage resource/slot initializer, loader (builds filename at 0x0607A884 from
 * stage/table 0x0607A88E and reads into buffer at G_060A4904), and tail-call
 * wrapper to FUN_06041670, sharing a 16-word literal pool at 0x06041630..0x06041670.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_06041534 (4B) and FUN_06041572 (24B): MATCHING (byte-identical).
 *   - FUN_0604152c (8B), FUN_06041538 (22B), FUN_0604154e (36B): 100%
 *     instruction and operand match (exact sizes and unrolling), differing only
 *     by +1 in PC-relative pool displacements because FUN_0604162a emits an 8B
 *     indirect jmp instead of retail's 6B bra to FUN_06041670.
 *   - FUN_0604158a (160B): 100% instruction and operand match (80/80 insns
 *     identical, exact 16-word literal pool order), differing only by +1 in
 *     PC-relative pool displacements due to FUN_0604162a's +2B tail-call.
 *   - FUN_0604162a (6B retail / 8B compiled): tail-call to external 0x06041670.
 */
#include "sh2.h"

extern void FUN_06006b20(void);
extern void FUN_0601dbae(void);
extern void gfs_name_to_id(void);
extern void FUN_06006830(void);
extern void FUN_06006da8(void);
extern void FUN_06006952(void);
extern void FUN_06041670(void);

typedef struct {
    s16 f00;
    s16 f02;
    s8  f04;
    s8  f05;
    u8  pad06[10];
    s32 f10;
    s32 f14;
} Slot_0604152c;

typedef struct {
    u8 c0;
    u8 c1;
    u8 c2;
    u8 c3;
    u8 c4;
} Buf_0604152c;

#define G_060A4904 (*(void **)0x060A4904)
#define G_060BFBD6 ((void *)0x060BFBD6)
#define G_060BFBCC (*(s16 *)0x060BFBCC)
#define G_060A6C10 ((Slot_0604152c *)0x060A6C10)
#define G_0607A884 ((Buf_0604152c *)0x0607A884)
#define G_0607A88E ((s16 *)0x0607A88E)

#define CALL_06006B20 ((void (*)(void *))(void *)FUN_06006b20)
#define CALL_0601DBAE ((s32 (*)(s16))(void *)FUN_0601dbae)
#define CALL_060B4814 ((s32 (*)(Buf_0604152c *))(void *)gfs_name_to_id)
#define CALL_06006830 ((s32 (*)(Buf_0604152c *))(void *)FUN_06006830)
#define CALL_06006DA8 ((s32 (*)(s32, s32, s32, s32))(void *)FUN_06006da8)
#define CALL_06006952 ((void (*)(s32, void *, s32))(void *)FUN_06006952)
extern void FUN_06006938(s32);
#define CALL_06041670 ((void (*)(s32, void *))(void *)FUN_06041670)

void FUN_0604154e(void);
void FUN_06041572(Slot_0604152c *p);
void FUN_0604158a(s16 stage);

/* ROM 0x0604152C */
// @func 0x0604152C DECOMPILED
void FUN_0604152c(void)
{
    G_060A4904 = (void *)0x00263800;
    FUN_0604154e();
}

/* ROM 0x06041534 */
// @func 0x06041534 MATCHING
void FUN_06041534(void)
{
}

/* ROM 0x06041538 */
// @func 0x06041538 DECOMPILED
void FUN_06041538(void)
{
    CALL_06006B20(G_060BFBD6);
    FUN_0604154e();
    FUN_0604158a(G_060BFBCC);
}

/* ROM 0x0604154E */
// @func 0x0604154E DECOMPILED
void FUN_0604154e(void)
{
    s32 i;
    Slot_0604152c *p = G_060A6C10;

    for (i = 0; i < 8; i++) {
        FUN_06041572(p++);
    }
}

/* ROM 0x06041572 */
// @func 0x06041572 MATCHING
void FUN_06041572(Slot_0604152c *p)
{
    p->f00 = -1;
    p->f02 = -1;
    p->f04 = 0;
    p->f05 = 127;
    p->f10 = 0;
    p->f14 = 0;
}

/* ROM 0x0604158A */
// @func 0x0604158A DECOMPILED
void FUN_0604158a(s16 stage)
{
    s32 i;
    s32 h;
    s32 sz;

    G_0607A884->c2 = (u8)(stage / 10 + '0');
    G_0607A884->c3 = (u8)(stage % 10 + '0');

    for (i = 9; i > 0; i--) {
        if (CALL_0601DBAE(G_0607A88E[i]) == 1)
            break;
    }

    G_0607A884->c4 = (u8)(i + '0');
    if (CALL_060B4814(G_0607A884) < 0)
        G_0607A884->c4 = '0';

    if (CALL_060B4814(G_0607A884) < 0)
        return;

    h = CALL_06006830(G_0607A884);
    if (h == 0)
        return;

    sz = CALL_06006DA8(h, 0, 0, 0);
    CALL_06006952(h, G_060A4904, sz);
    FUN_06006938(h);
}

/* ROM 0x0604162A */
// @func 0x0604162A DECOMPILED
void FUN_0604162a(s32 a)
{
    CALL_06041670(a, G_060A4904);
}

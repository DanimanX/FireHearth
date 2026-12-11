/* Translation unit tu_060bbbc0 (0x060BBBC0..0x060BBDF0, 560 bytes)
 *
 * GFS CD buffer (GFCB) setup, deletion, length query, filter setup,
 * buffer reset, and sector count helpers.
 */
#include "sh2.h"

typedef struct {
    u8 fn;
    u8 cn;
    u8 smmsk;
    u8 smval;
    u8 cimsk;
    u8 cival;
} CdcSubh_bbbc0;

typedef struct {
    s32 fid;
    s32 bufno;
    s32 sctsize;
    s32 flt;
    CdcSubh_bbbc0 subh;
    u8  pad16[2];
    s32 fmode;
    s32 pcon;
    s32 cdb_nsct;
    s32 sctpos;
    s32 sctmax;
    s32 flg;
} GfsCdb_bbbc0;

typedef struct {
    u8  unk00[14];
    u8  dir_fn;
    u8  unk0f[13];
    GfsCdb_bbbc0 cdb;
} GfsFlow_bbbc0;

extern s32 FUN_060bc3b2(s32 *bufno);
extern s32 FUN_060bc34a(s32 *flt);
extern s32 FUN_060bc3e0(s32 bufno);
extern s32 FUN_060bc384(s32 flt);
extern s32 FUN_060bc518(s32 flt, s32 fmode, const CdcSubh_bbbc0 *subh, s32 a, s32 b);
extern s32 FUN_060bca64(s32 flt, s32 bufno, s32 flag);
extern s32 FUN_060bce2a(void);
extern s32 FUN_060bc724(s32 bufno, s32 spos, s32 snum);
extern s32 FUN_060bc778(s32 *out);
extern u32 FUN_060b7808(void);
extern s32 FUN_060bbdf0(u32 a, s32 b, s32 c);
extern s32 FUN_060bc6b8(s32 bufno, s32 spos, u32 req, s32 *out_nsct, s32 *out_bytes);
extern void FUN_060bb554(GfsFlow_bbbc0 *flow, s32 a, s32 b, s32 *p2, s32 *p3,
                         s32 *p1, s32 c, s32 d);
extern s32 FUN_060bc7be(s32 bufno, s32 a, s32 b);

s32 FUN_060bbdd4(GfsCdb_bbbc0 *cdb);

/* ROM 0x060BBBC0 */
// @func 0x060BBBC0 DECOMPILED
s32 FUN_060bbbc0(GfsFlow_bbbc0 *flow)
{
    GfsCdb_bbbc0 *cdb = &flow->cdb;
    CdcSubh_bbbc0 subh;
    s32 bufno;
    s32 flt;

    cdb->fid = 0;
    cdb->fmode = 1;
    subh.fn = flow->dir_fn;
    subh.cn = 0;
    subh.smmsk = 0;
    subh.smval = 0;
    subh.cimsk = 0;
    subh.cival = 0;
    cdb->subh = subh;
    cdb->pcon = -1;
    cdb->sctpos = 0;
    cdb->cdb_nsct = 0;
    cdb->flg = 0;
    cdb->sctmax = 0;

    if (FUN_060bc3b2(&bufno) != 0) {
        return 0;
    }
    cdb->bufno = bufno;

    if (FUN_060bc34a(&flt) != 0) {
        FUN_060bc3e0(bufno);
        return 0;
    }
    cdb->flt = flt;

    if (FUN_060bc518(flt, cdb->fmode, &subh, 0, 0) != 0) {
        return 0;
    }

    if (FUN_060bca64(flt, bufno, 0xFF) != 0) {
        return 0;
    }

    if (FUN_060bce2a() != 0) {
        return 0;
    }
    return 1;
}

/* ROM 0x060BBCAC */
// @func 0x060BBCAC DECOMPILED
void FUN_060bbcac(GfsCdb_bbbc0 *cdb)
{
    FUN_060bc3e0(cdb->bufno);
    FUN_060bc384(cdb->flt);
}

/* ROM 0x060BBCC4 */
// @func 0x060BBCC4 DECOMPILED
s32 FUN_060bbcc4(GfsFlow_bbbc0 *flow, u32 req, s32 *out_bytes)
{
    GfsCdb_bbbc0 *cdb = &flow->cdb;
    s32 loc0;
    s32 loc1;
    s32 loc2;
    s32 loc3;

    if (FUN_060bc6b8(cdb->bufno, cdb->sctpos, req, &loc0, out_bytes) != 0) {
        return 0;
    }
    if (FUN_060bce2a() != 0) {
        return 0;
    }
    if (out_bytes != (s32 *)0) {
        FUN_060bb554(flow, 0, 0, &loc2, &loc3, &loc1, 0, 0);
        if (FUN_060bbdd4(cdb) + loc0 >= loc3 && loc1 != 0 && loc0 > 0) {
            *out_bytes -= (loc2 - loc1);
        }
    }
    return loc0;
}

/* ROM 0x060BBD74 (unreferenced stub in TU) */
s32 FUN_060bbd74(void)
{
    return 0;
}

/* ROM 0x060BBD80 (unreferenced GFCB_setFilt in TU) */
void FUN_060bbd80(GfsCdb_bbbc0 *cdb, s32 fmode, const CdcSubh_bbbc0 *subh)
{
    cdb->fmode = fmode;
    cdb->subh = *subh;
    if (FUN_060bc518(cdb->flt, fmode, subh, 0, 0) != 0) {
        return;
    }
    FUN_060bce2a();
}

/* ROM 0x060BBDBC */
// @func 0x060BBDBC DECOMPILED
void FUN_060bbdbc(GfsCdb_bbbc0 *cdb)
{
    FUN_060bc7be(cdb->bufno, 0, 0xFFFF);
    FUN_060bce2a();
}

/* ROM 0x060BBDD4 */
// @func 0x060BBDD4 DECOMPILED
s32 FUN_060bbdd4(GfsCdb_bbbc0 *cdb)
{
    return cdb->cdb_nsct + cdb->sctpos;
}

/* Unlisted GFCD transfer helper 0x060BBEF0 (vtable 0x060C5930[1]) */
void *FUN_060bbef0(u8 *flow, s32 nsct_req)
{
    u8 *mgr = *(u8 **)0x060C46C8;
    u32 *blk = (u32 *)(mgr + 0x0438);
    u8 *cdb = flow + 28;
    s32 nsct;
    s32 nbytes;
    s32 o16;
    s32 o20;
    s32 odelta;

    if (blk[4] != 0) {
        return 0;
    }
    if (FUN_060bc6b8(*(s32 *)(cdb + 4), *(s32 *)(cdb + 36), (u32)nsct_req, &nsct, &nbytes) != 0) {
        return 0;
    }
    if (FUN_060bce2a() != 0) {
        return 0;
    }
    if (nbytes <= 0) {
        return 0;
    }

    FUN_060bb554((GfsFlow_bbbc0 *)flow, 0, 0, &o16, &o20, &odelta, 0, 0);
    if (FUN_060bbdd4((GfsCdb_bbbc0 *)cdb) + nsct >= o16 &&
        odelta != 0 && nsct > 0) {
        nbytes -= (o20 - odelta);
    }

    blk[0] = FUN_060b7808();
    blk[1] = 0;
    blk[2] = (u32)nbytes;
    blk[3] = (u32)nsct;
    blk[4] = 1;
    return (void *)blk;
}

/* Unlisted GFCD transfer helper 0x060BBFC6 (vtable 0x060C5930[2]) */
s32 FUN_060bbfc6(u32 *blk, u8 *cdb)
{
    if (FUN_060bc724(*(s32 *)(cdb + 4), *(s32 *)(cdb + 36), (s32)blk[3]) != 0) {
        return 0;
    }
    if (FUN_060bce2a() != 0) {
        return 0;
    }
    return 1;
}

/* Unlisted GFCD transfer helper 0x060BC018 (vtable 0x060C5930[3]) */
void FUN_060bc018(u32 flow, u32 *blk, s32 nsct)
{
    s32 dummy;

    FUN_060bc778(&dummy);
    if (nsct == -1) {
        nsct = (s32)blk[3];
    }
    FUN_060bbdf0(flow, nsct, 1);
    blk[4] = 0;
}

/* ROM 0x0602E14C */
// @func 0x0602E14C DECOMPILED
#include "sh2.h"

extern void  FUN_06006b20(void *a);
extern s32   FUN_06056354(const s8 *a, const s8 *b);
extern void  FUN_06006a50(void);
extern void  FUN_0602cf94(void);
extern void  FUN_0602e408(void);
extern void  FUN_060b3e6c(void);
extern void  FUN_060b4428(void *fn, s32 arg);
extern s32   gfs_name_to_id(const s8 *name);
extern void *gfs_open(s32 fid);
extern void  FUN_060b519e(void *gfs, u32 val);
extern void  FUN_060b51fa(void *gfs, u32 val);
extern void  FUN_060b5140(void *gfs, s32 val);
extern void *FUN_060b39a8(u32 *para, void *gfs);
extern void  FUN_060b4580(void *cpk, s32 val);
extern void  FUN_060b4186(void *cpk, s32 val);
extern void  FUN_060b4510(void *cpk);
extern u32  *FUN_060b435c(void *cpk);
extern void  FUN_0602e4b8(u32 w, u32 h);
extern void  FUN_060b426c(void *cpk, u32 dst, u32 stride);
extern void  vdp2_enable_display(void);
extern void  FUN_060b4016(void *cpk);
extern void  FUN_060b3fc0(void *cpk);
extern s32   FUN_060b437c(void *cpk);
extern void  FUN_060aeb48(void);
extern void  FUN_060b43d8(void *cpk);
extern s32   FUN_060b432a(void *cpk);
extern void  vdp2_disable_display(void);
extern void  FUN_060b3ac4(void *cpk);
extern void  gfs_close(void *gfs);
extern void  FUN_060b3e80(void);
extern void  FUN_0602e482(void);
extern void  FUN_0602ce70(void);
extern void  FUN_060043da(void);
extern void  FUN_06004490(void);

#define G_PAD_STATE   (*(volatile u16 *)0x060A13D0)
#define G_VBLANK_FLAG (*(volatile u32 *)0x060A1354)
#define G_FRAME_CNT   (*(volatile u32 *)0x060A135C)
#define G_RING_BUF    (*(volatile u32 *)0x0606C290)

static void cpk_err_handler_0602e3a6(void *obj, s32 err)
{
    (void)obj;
    (void)err;
}

s32 FUN_0602e14c(const s8 *filename)
{
    u32 para[6];
    s32 can_skip;
    u32 skip_mask;
    s32 state;
    s32 ret;
    void *gfs;
    void *cpk;
    u32 *hdr;
    u32 width;
    u32 height;

    FUN_06006b20((void *)0x060A836C);

    skip_mask = 0x00A0U;
    can_skip = 1;

    if (FUN_06056354(filename, (const s8 *)0x060A8374) == 0) {
        if ((G_PAD_STATE & 0x1D10U) == 0x1D10U) {
            FUN_06006a50();
            filename = (const s8 *)0x0606C294;
        }
    }

    FUN_0602cf94();
    FUN_0602e408();
    FUN_060b3e6c();
    FUN_060b4428((void *)cpk_err_handler_0602e3a6, 0);

    state = 0;
    ret = 0;
    gfs = (void *)0;
    cpk = (void *)0;

    for (;;) {
        switch (state) {
        case 0:
            G_VBLANK_FLAG = 0;
            gfs = gfs_open(gfs_name_to_id(filename));
            if (gfs == (void *)0) {
                ret = -1;
                goto cleanup_finish;
            }
            FUN_060b519e(gfs, 0x0004B000U);
            FUN_060b51fa(gfs, 0x00032000U);
            FUN_060b5140(gfs, 0);

            para[0] = 0x0609E1C4U;
            para[1] = 0x00005190U;
            para[2] = G_RING_BUF;
            para[3] = 0x00032000U;
            para[4] = 0x25A78000U;
            para[5] = 0x00004000U;

            cpk = FUN_060b39a8(para, gfs);
            if (cpk == (void *)0) {
                FUN_06006a50();
                return -1;
            }

            FUN_060b4580(cpk, 15);
            FUN_060b4186(cpk, 7);
            FUN_060b4510(cpk);

            hdr = FUN_060b435c(cpk);
            width = hdr[8];
            height = hdr[7];
            FUN_0602e4b8(width, height);
            FUN_060b426c(cpk, 0x25C00200U, width << 1);
            vdp2_enable_display();
            FUN_060b4016(cpk);

            state = 1;
            G_FRAME_CNT = 0;
            break;

        case 1:
            FUN_060b3fc0(cpk);
            if (FUN_060b437c(cpk) == 1) {
                FUN_060aeb48();
                FUN_060b43d8(cpk);
                G_VBLANK_FLAG = 0;
                while (G_VBLANK_FLAG == 0) {
                }
                G_FRAME_CNT++;
            }
            if (FUN_060b432a(cpk) == 5) {
                FUN_060aeb48();
                ret = 0;
                state = 3;
            }
            if (G_FRAME_CNT > 5U && can_skip != 0) {
                if (((u32)G_PAD_STATE & skip_mask) != 0) {
                    ret = 1;
                    state = 3;
                }
            }
            break;

        case 3:
            vdp2_disable_display();
            FUN_060b3ac4(cpk);
            gfs_close(gfs);
        cleanup_finish:
            FUN_060b3e80();
            FUN_0602e482();
            FUN_0602ce70();
            FUN_06006a50();
            return ret;

        default:
            break;
        }

        FUN_060043da();
        FUN_06004490();
    }
}

/* Translation unit tu_060b5810 (0x060B5810..0x060B5A1A, 522 bytes) */
#include "sh2.h"

/* FUN_060b5770(p) fills the two words at p/p+4 and returns 0 on success. */
extern u32 FUN_060b5770(u32 p);
extern u32 FUN_060b546e(void);
extern u32 FUN_060b5638(u32 a, u32 b, u32 c);
extern u32 FUN_060ba1fc(u32 a, u32 b, u32 c);
extern void gfs_close(u32 a);
extern s32 FUN_060b5b3e(u8 *obj);
extern u32 gfs_get_file_info(u32 *p, u32 entity, u32 a3, u32 a4);
extern u32 FUN_060bb338(u32 *p);
extern u32 FUN_060bac7e(u32 *p);
extern u32 FUN_060babfc(u32 *p, u32 *p2);

/* Base of the block whose flag word sits at +0x00C4 (pool literal 0x060C46C8,
 * mov.w pool word 0x00C4 at 0x060B5890). */
#define P_060C46C8 (*(u32 *)0x060C46C8)
#define G_060B5938 (*(u16 *)0x060B5938)
#define G_060B59DE (*(u16 *)0x060B59DE)

/* @func 0x060B5810 DECOMPILED */
/* Reads a resource through a 16-byte frame: sp+0 keeps the argument,
 * FUN_060b5770(sp+4) fills the words at sp+4/sp+8 (it takes the address, not
 * a size), and the condition is on its *return* value in r13: 0 means success
 * and runs FUN_060b5638(FUN_060b546e(), sp+4, 0), whose result becomes the
 * object in r14; a non-zero return leaves r14 = 0.  If bit 0 of the flag word
 * at P_060C46C8+0xC4 is set and there is no object, the r13 value is returned
 * (`bra` + `mov r13,r0`).  Otherwise FUN_060ba1fc(r14, sp+0, sp+8) overwrites
 * sp+0, r14 is released through gfs_close() when non-null and the reloaded
 * sp+0 is returned. */
u32 FUN_060b5810(u32 arg)
{
    u32 frame[4];
    u32 r13;
    u32 r14;

    frame[0] = arg;
    r13 = FUN_060b5770((u32)(frame + 1));
    if (r13 == 0) {
        u32 t = FUN_060b546e();

        r14 = FUN_060b5638(t, (u32)(frame + 1), 0);
    } else {
        r14 = 0;
    }
    if ((*(u32 *)(P_060C46C8 + 0x00C4) & 1) != 0 && r14 == 0)
        return r13;
    frame[0] = FUN_060ba1fc(r14, frame[0], frame[2]);
    if (r14 != 0)
        gfs_close(r14);
    return frame[0];
}

/* @func 0x060B5872 DECOMPILED */
s32 FUN_060b5872(u8 *obj)
{
    u8 *ctx;
    u8 **mgr_ptr;
    u8 *mgr;
    u32 active;
    u32 idx;
    s32 (*handler)(u8 *);
    s32 status;

    ctx = obj + 12;
    if (*(s32 *)(ctx + 80) == 4) {
        return *(s32 *)(ctx + 80);
    }

    mgr_ptr = (u8 **)0x060C46C8;
    mgr = *mgr_ptr;
    active = *(u32 *)(mgr + 168);
    if (active != 0 && active != (u32)obj) {
        return 7;
    }

    idx = *(u32 *)(ctx + 28);
    handler = *(s32 (**)(u8 *))(*mgr_ptr + 4 + (idx << 4));
    status = handler(ctx);

    if (status == 1) {
        *(u32 *)(*mgr_ptr + 168) = (u32)obj;
    } else if (status == 4) {
        if (*(u32 *)(*mgr_ptr + 168) == (u32)obj) {
            mgr = *mgr_ptr;
            *(u32 *)(mgr + 168) = 0;
            mgr = *mgr_ptr;
            *(u32 *)(mgr + 176) = 0;
            *(u32 *)(mgr + 172) = 0;
        }
    }

    *(s32 *)(ctx + 80) = status;
    return FUN_060b5b3e(obj);
}

/* @func 0x060B5918 DECOMPILED */
u32 FUN_060b5918(u32 entity)
{
    u32 *high_work_ram;
    u32 current_entity;
    u32 result;
    u32 saved_sp;
    u32 local_buf;

    high_work_ram = (u32 *)0x060C46C8;
    current_entity = *(u32 *)((u32)high_work_ram + G_060B5938);

    if (current_entity != entity && current_entity != 0) {
        return 1;
    }

    saved_sp = (u32)&local_buf;
    local_buf = 0;
    result = gfs_get_file_info(&local_buf, entity, 0, 0);

    if (!(local_buf & 64)) {
        u32 (*sub_a)(u32 *);
        u32 (*sub_b)(u32 *);
        u32 (*sub_c)(u32 *, u32 *);

        sub_a = (u32 (*)(u32 *))0x060BB338;
        result = sub_a((u32 *)(entity + 108));

        if (result == 0) {
            sub_b = (u32 (*)(u32 *))0x060BAC7E;
            result = sub_b((u32 *)entity);
        } else {
            sub_c = (u32 (*)(u32 *, u32 *))0x060BABFC;
            result = sub_c((u32 *)entity, &local_buf);
        }

        if (result != 6) {
            if (*(u32 *)((u32)high_work_ram + G_060B59DE) != entity) {
                *(u32 *)((u32)high_work_ram + G_060B59DE) = 0;
            }
        } else {
            if (*(u32 *)((u32)high_work_ram + G_060B59DE) == 0) {
                *(u32 *)((u32)high_work_ram + G_060B59DE) = entity;
            }
        }
    } else {
        result = 6;
    }

    return result;
}

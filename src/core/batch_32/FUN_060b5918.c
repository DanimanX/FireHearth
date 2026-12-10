/* ROM 0x060B5918 */
// @func 0x060B5918 DECOMPILED
#include "sh2.h"

#define G_060C46C8 (*(u32 *)0x060C46C8)
#define G_060B5938 (*(u16 *)0x060B5938)
#define G_060B59DE (*(u16 *)0x060B59DE)

extern u32 gfs_get_file_info(u32 *p, u32 entity, u32 a3, u32 a4);
extern u32 FUN_060bb338(u32 *p);
extern u32 FUN_060bac7e(u32 *p);
extern u32 FUN_060babfc(u32 *p, u32 *p2);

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

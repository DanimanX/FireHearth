/* ROM 0x0602CA08 */
// @func 0x0602CA08 DECOMPILED
#include "sh2.h"

extern s32 gfs_name_to_id(void);
extern void FUN_06006e04(u32 a, u32 b);
extern u32 gfs_open(s32 n);
extern void FUN_060b4ae8(u32 h, u32 *v0, u32 *v1, u32 *v2);
extern s32 FUN_06006648(u32 t);
extern void FUN_060b4c60(u32 h, u32 v0, u32 v1, u32 v2);
extern void gfs_close(u32 h);

/* Opens resource slot `id` and returns the object handle.
 *
 *   n = gfs_name_to_id();                  (pool 0x0602CAAC)
 *   if (n < 0) FUN_06006e04(0x060A7DF0, id);
 *   do h = gfs_open(n); while (h == 0);
 *                                        (bt/s back to the jsr at 0x0602CA2E)
 *   FUN_060b4ae8(h, &v0, &v1, &v2);      (r5 = sp+4, r6 = sp, r7 = sp+8)
 *   t = (v0 - 1) * v1 + v2;              (mul.l)
 *   hnd = FUN_06006648(t);
 *   if (hnd == 0) for (;;) ;             (the ROM spins on `bra` to itself at
 *                                         0x0602CA62 - a wait loop)
 *   FUN_060b4c60(h, v0, hnd, t);         (r4 = h, r5 = v0, r6 = hnd, r7 = t)
 *   gfs_close(h);
 *   return hnd; */
s32 FUN_0602ca08(u32 id)
{
    s32 n;
    u32 h;
    u32 hnd;
    u32 t;
    u32 v0;
    u32 v1;
    u32 v2;

    n = gfs_name_to_id();
    if (n < 0)
        FUN_06006e04(0x060A7DF0, id);

    while ((h = gfs_open(n)) == 0)
        ;

    FUN_060b4ae8(h, &v0, &v1, &v2);

    t = (v0 - 1) * v1 + v2;
    hnd = (u32)FUN_06006648(t);
    if (hnd == 0) {
        for (;;)
            ;
    }

    FUN_060b4c60(h, v0, hnd, t);
    gfs_close(h);

    return (s32)hnd;
}

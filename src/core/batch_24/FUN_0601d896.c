/* ROM 0x0601D896 */
// @func 0x0601D896 DECOMPILED
#include "sh2.h"

extern s32 FUN_0601d83c(u16 id);
extern u32 FUN_06006830(u32 v);
extern u32 FUN_06006da8(u32 a, u32 b, u32 c, u32 d);
extern void FUN_06005b24(void);
extern void FUN_06006952(u32 a, u32 b, u32 c);
extern void FUN_06006036(void);
extern u32 FUN_06006938(u32 a);

#define G_0609AD64 (*(u32 *)0x0609AD64)
#define G_0609AC5C (*(u32 *)0x0609AC5C)

/* Loads resource `id` (-1 means "nothing to do") and registers the resulting
 * object:
 *
 *   if (id == 0xFFFF) return id;         (r0 still holds the loaded halfword)
 *   FUN_06006830(FUN_0601d83c(id))       (pool 0x0601D914 / bsr 0x0601D83C)
 *   G_0609AD64 = that                    (pool 0x0601D910 = 0x0609AD64)
 *   handle = FUN_06006da8(val, 0, 0, 0)  (pool 0x0601D918; the callee spills
 *                                         r4..r7, and r5 = r6 = r7 = 0 here;
 *                                         the result replaces the argument)
 *   FUN_06005b24(); FUN_06005b24();      (pool 0x0601D91C, twice)
 *   FUN_06006952(G_0609AD64, G_0609AC5C, handle)
 *                                        (pool 0x0601D924 / 0x0601D920)
 *   FUN_06006036();                      (pool 0x0601D928)
 *   return FUN_06006938(G_0609AD64);     (tail `jmp`, pool 0x0601D92C) */
u32 FUN_0601d896(u16 id)
{
    u32 val;
    u32 handle;

    if (id == 0xFFFFu)
        return id;

    val = FUN_06006830((u32)FUN_0601d83c(id));
    G_0609AD64 = val;

    handle = FUN_06006da8(val, 0, 0, 0);

    FUN_06005b24();
    FUN_06005b24();

    FUN_06006952(G_0609AD64, G_0609AC5C, handle);
    FUN_06006036();

    return FUN_06006938(G_0609AD64);
}

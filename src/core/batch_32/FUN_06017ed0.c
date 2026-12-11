/* ROM 0x06017ED0 */
// @func 0x06017ED0 DECOMPILED
#include "sh2.h"

#define G_0609AC30 (*(s16 *)0x0609AC30)
#define G_0609AC32 (*(s16 *)0x0609AC32)
#define G_0609AC34 (*(s16 *)0x0609AC34)
#define G_0609AC36 (*(s16 *)0x0609AC36)
#define G_060A4928 (*(u32 *)0x060A4928)
#define G_060BFBCC (*(s16 *)0x060BFBCC)
#define G_060BFC30 (*(s8  *)0x060BFC30)
#define G_060BFC3F (*(u8  *)0x060BFC3F)
#define G_060BFC4A ((s8  *)0x060BFC4A)

extern void FUN_0601d138(s32 arg0, s32 arg1);

void FUN_06017ed0(s8 *entity)
{
    s32 entity_type;
    s8 val;
    s8 *entry;

    entity_type = entity[251];

    if (entity[12] != 1 || G_060A4928 != 0 || G_060BFBCC == 0) {
        G_0609AC30 = 0;
    }

    val = G_060BFC30;
    if (G_0609AC34 != val) {
        G_0609AC34 = val;
        G_0609AC30 = 0;
    }

    switch (G_0609AC30) {
    case 0:
        entry = G_060BFC4A + (s8)(entity_type * 10);
        if (entry[4] >= entry[3]) {
            break;
        }
        G_0609AC32 = 0;
        G_0609AC36 = (G_060BFC3F == 1) ? 300 : 600;
        G_0609AC30 = 2;
        break;

    case 1:
        if (G_0609AC32++ >= 600) {
            G_0609AC32 = 0;
            G_0609AC30 = 2;
        }
        break;

    case 2:
        if (G_0609AC32++ >= G_0609AC36) {
            G_0609AC32 = 0;
            FUN_0601d138(1, entity_type);
        }
        entry = G_060BFC4A + (s8)(entity_type * 10);
        if (entry[4] == entry[3]) {
            G_0609AC30 = 0;
        }
        break;
    }
}

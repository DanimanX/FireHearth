/* ROM 0x06032C74 */
// @func 0x06032C74 DECOMPILED
#include "sh2.h"

extern void FUN_060338a8(void);
extern void FUN_0602d316(void);
extern void FUN_06006b20(void *arg0);
extern void FUN_060aeb48(void);
extern void vdp2_enable_display(void);
extern void FUN_060043da(void);
extern void FUN_06004490(void);
extern void FUN_06034098(void);
extern void FUN_06034798(void);
extern void FUN_0602d42c(void);
extern void FUN_0602d184(s32 id, s32 vol, s32 pan);
extern void vdp2_disable_display(void);

#define G_06074430 (*(volatile u16 *)0x06074430)
#define G_0607AF8C (*(volatile u8  *)0x0607AF8C)
#define G_060A6CE8 ((volatile u32  *)0x060A6CE8)
#define G_060BFBCC ((volatile u8   *)0x060BFBCC)
#define G_060A49EC (*(volatile s16 *)0x060A49EC)
#define G_060A49EE (*(volatile s16 *)0x060A49EE)
#define G_060A13D2 (*(volatile u16 *)0x060A13D2)

/* Runs the sound test screen loop: sets the "SOUND" mode label, initializes
 * display/audio state, polls pad buttons to trigger sound playback (bits 5/6)
 * or exit (bit 4), and cleans up before returning. */
void FUN_06032c74(void)
{
    u16 pad;

    G_06074430 = 778;
    G_060A6CE8[G_0607AF8C++] = 0x0002030Au;

    FUN_060338a8();
    FUN_0602d316();

    G_060BFBCC[10] = 'S';
    G_060BFBCC[11] = 'O';
    G_060BFBCC[12] = 'U';
    G_060BFBCC[13] = 'N';
    G_060BFBCC[14] = 'D';
    G_060BFBCC[15] = '\0';

    FUN_06006b20((void *)0x060A8B08u);
    FUN_060aeb48();
    vdp2_enable_display();

    G_060A49EE = 1;
    do {
        FUN_0602d316();
        FUN_060043da();
        FUN_06004490();
        FUN_06034098();
        FUN_06034798();

        pad = G_060A13D2;
        if ((pad & 0x40u) != 0 || (pad & 0x20u) != 0) {
            FUN_0602d42c();
            FUN_0602d184((s32)G_060A49EC + 4999, 128, 0);
        }

        if ((G_060A13D2 & 0x10u) != 0) {
            FUN_0602d42c();
            G_060A49EE = 2;
        }
    } while (G_060A49EE < 2);

    vdp2_disable_display();

    G_06074430 = 810;
    G_060A6CE8[G_0607AF8C++] = 0x0002032Au;
}

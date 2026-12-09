/* ROM 0x060341B8 */
// @func 0x060341B8 DECOMPILED
#include "sh2.h"

#define G_0603429C (*(u16 *)0x0603429C)
#define G_0603429E (*(u16 *)0x0603429E)
#define G_060342A0 (*(u16 *)0x060342A0)
#define G_060342A2 (*(u16 *)0x060342A2)
#define G_060342A4 (*(u16 *)0x060342A4)
#define G_06074430 (*(u16 *)0x06074430)
#define G_060A6CE8 ((u32 *)0x060A6CE8)
#define G_0607AF8C (*(u8 *)0x0607AF8C)
#define G_060A49C0 (*(u16 *)0x060A49C0)
#define G_060A49EC (*(u16 *)0x060A49EC)

extern void FUN_060afb14(void);
extern void FUN_060b0514(u32, u32, u32, u32, u32, u32, u32, u32);
extern void FUN_060afbd8(void);
extern void FUN_060aeb48(void);

void FUN_060341b8(void)
{
    u16 saved_value;
    u8 slot_index;
    u32 entry_value;
    u16 temp16;
    u32 temp32;

    G_06074430 = G_0603429C;

    slot_index = G_0607AF8C;
    G_0607AF8C = slot_index + 1;
    entry_value = 0x000205D6;
    G_060A6CE8[(slot_index & 0xFF) << 2] = entry_value;

    slot_index = G_0607AF8C;
    G_0607AF8C = slot_index + 1;
    entry_value = entry_value + 1;
    G_060A6CE8[(slot_index & 0xFF) << 2] = entry_value;

    FUN_060afb14();

    {
        u32 stack_buf[16];
        u32 *sp;

        temp16 = G_0603429E;
        stack_buf[0] = 0;
        stack_buf[1] = G_060342A0;
        stack_buf[2] = 0x0000FFFF;
        sp = &stack_buf[1];
        stack_buf[3] = (u32)sp;
        stack_buf[4] = 0;
        FUN_060b0514(0, 0, G_060342A0, 0, 0, 0x0000FFFF, (u32)sp, temp16);

        temp16 = G_060342A2;
        stack_buf[6] = temp16;
        stack_buf[7] = 80;
        sp = &stack_buf[8];
        stack_buf[8] = (u32)sp;
        temp32 = G_060A49C0 + 35;
        stack_buf[9] = temp32;
        FUN_060b0514(0, 0, G_060342A0, 0, 0, 0x0000FFFF, (u32)sp, temp16);

        stack_buf[12] = 80;
        stack_buf[13] = 112;
        sp = &stack_buf[14];
        stack_buf[14] = (u32)sp;
        temp32 = G_060A49C0 + G_060A49EC;
        stack_buf[15] = temp32;
        FUN_060b0514(0, 0, G_060342A0, 0, 0, 0x0000FFFF, (u32)sp, temp16);
    }

    FUN_060afbd8();
    FUN_060aeb48();

    G_06074430 = G_060342A4;

    slot_index = G_0607AF8C;
    G_0607AF8C = slot_index + 1;
    G_060A6CE8[(slot_index & 0xFF) << 2] = 0x000205EA;
}

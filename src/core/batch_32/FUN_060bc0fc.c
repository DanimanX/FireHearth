/* ROM 0x060BC0FC */
// @func 0x060BC0FC DECOMPILED
#include "sh2.h"

extern u32 FUN_060bd840(u32 *dest);
extern u32 FUN_060bc840(u32 *buf);
extern u32 FUN_060b780e(void);
extern u32 FUN_060b23ac(void);
extern u32 FUN_060b2610(u32 a, u32 b, u32 c, u32 d);
extern u32 FUN_060bde7c(u32 a, u32 b, u32 c, u32 d);
extern u32 FUN_060bd810(u32 a);
extern u32 FUN_060b7814(u32 a, u32 b);
extern u32 FUN_060b273c(u32 a);
extern u32 FUN_060b2564(u32 a, u32 b, u32 c, u32 d);
extern u32 FUN_060b25bc(u32 a, u32 b, u32 c, u32 d);
extern u32 FUN_060be4b8(u32 a, u32 b, u32 c, u32 d, u32 e);

#define G_060BC188 (*(u16 *)0x060BC188)
#define G_060BC18C (*(u32 *)0x060BC18C)
#define G_060BC190 (*(u32 *)0x060BC190)
#define G_060BC194 (*(u32 *)0x060BC194)
#define G_060BC232 (*(u16 *)0x060BC232)
#define G_060BC234 (*(u16 *)0x060BC234)
#define G_060BC238 (*(u32 *)0x060BC238)
#define G_060BC23C (*(u32 *)0x060BC23C)
#define G_060BC240 (*(u32 *)0x060BC240)
#define G_060BC244 (*(u32 *)0x060BC244)
#define G_060BC248 (*(u32 *)0x060BC248)
#define G_060BC24C (*(u32 *)0x060BC24C)
#define G_060BC250 (*(u32 *)0x060BC250)
#define G_060BC254 (*(u32 *)0x060BC254)
#define G_060BC294 (*(u32 *)0x060BC294)
#define G_060BC2F0 (*(u16 *)0x060BC2F0)
#define G_060BC2F2 (*(u16 *)0x060BC2F2)
#define G_060BC2F4 (*(u32 *)0x060BC2F4)
#define G_060BC2F8 (*(u32 *)0x060BC2F8)
#define G_060BC2FC (*(u32 *)0x060BC2FC)
#define G_060BC300 (*(u32 *)0x060BC300)
#define G_060BC304 (*(u32 *)0x060BC304)
#define G_060BC308 (*(u32 *)0x060BC308)
#define G_060BC30C (*(u32 *)0x060BC30C)

u32 FUN_060bc0fc(u32 arg4, u32 arg5)
{
    u32 *work_ram;
    u32 local_buf[3];
    u32 result;
    u32 loop_index;
    u32 channel;
    u32 temp;
    u32 table_base;
    u32 entry_ptr;
    u32 val;
    u32 idx;

    work_ram = (u32 *)G_060BC18C;
    channel = G_060BC188;
    *(u32 *)work_ram = arg4;
    FUN_060bd840((u32 *)arg5);

    if (arg5) {
        *(u8 *)(work_ram + 23) = (u8)1;
        *(u8 *)(work_ram + 47) = (u8)(s8)(u8)1;
    } else {
        *(u8 *)(work_ram + 23) = (u8)0;
        *(u8 *)(work_ram + 47) = (u8)(s8)(u8)0;
    }

    FUN_060bc840(local_buf);
    result = (u32)(u8)local_buf[0] & 15;

    if (result == 6) {
        result = (u32)-13;
    } else if (result == 7) {
        result = (u32)-14;
    } else if (result == 9) {
        result = (u32)-10;
    } else if (result == 10) {
        result = (u32)-16;
    } else {
        temp = FUN_060b780e();
        if (!(temp & 32)) {
            result = (u32)-13;
        } else {
            table_base = G_060BC294 + 14;
            FUN_060b23ac();
            temp = FUN_060b2610(0, 4, 15, 0);
            local_buf[0] = temp;
            if (temp) {
                result = (u32)-2;
            } else {
                loop_index = 0;
                while (1) {
                    temp = FUN_060bde7c(channel, 0, loop_index, 0);
                    local_buf[0] = temp;
                    if (temp >= 0) {
                        *(u32 *)(work_ram + 60) = G_060BC244;
                        break;
                    }
                    if (temp == (u32)-1 && (s32)loop_index <= (s32)G_060BC244) {
                        result = (u32)-2;
                        break;
                    }
                    loop_index++;
                    val = *(u32 *)(work_ram + 60);
                    val--;
                    *(u32 *)(work_ram + 60) = val;
                    if (val != 0)
                        continue;
                    result = (u32)-2;
                    break;
                }
                if (result == 0) {
                    temp = FUN_060bd810(64);
                    if (temp == 0) {
                        *(u32 *)(work_ram + 60) = loop_index;
                        FUN_060b7814(0x0000FFE7, 0);
                        loop_index = loop_index;
                        while (1) {
                            temp = FUN_060bd810(G_060BC232);
                            if (temp == 0)
                                break;
                            FUN_060b7814(0x0000FBFF, 0);
                            loop_index++;
                            if ((s32)loop_index <= (s32)G_060BC234)
                                continue;
                            result = (u32)-2;
                            break;
                        }
                        if (result == 0) {
                            FUN_060bc840(local_buf);
                            result = (u32)(u8)local_buf[0] & 15;
                            if (result == 1 || result == 2) {
                                loop_index = 1;
                            } else if (result == 9) {
                                result = (u32)-10;
                            } else if (result == 10) {
                                result = (u32)-16;
                            } else {
                                loop_index = 1;
                            }
                        }
                    } else {
                        *(u32 *)(work_ram + 60) = loop_index;
                        FUN_060b7814(0x0000FFE7, 0);
                        loop_index = loop_index;
                        while (1) {
                            temp = FUN_060bd810(G_060BC232);
                            if (temp == 0)
                                break;
                            FUN_060b7814(0x0000FBFF, 0);
                            loop_index++;
                            if ((s32)loop_index <= (s32)G_060BC234)
                                continue;
                            result = (u32)-2;
                            break;
                        }
                        if (result == 0) {
                            FUN_060bc840(local_buf);
                            result = (u32)(u8)local_buf[0] & 15;
                            if (result == 1 || result == 2) {
                                loop_index = 1;
                            } else if (result == 9) {
                                result = (u32)-10;
                            } else if (result == 10) {
                                result = (u32)-16;
                            } else {
                                loop_index = 1;
                            }
                        }
                    }
                }
            }
        }
    }

    if (result == 0) {
        FUN_060b273c(0);
        entry_ptr = *(u32 *)G_060BC2F8;
        entry_ptr = entry_ptr + G_060BC2F0;
        temp = FUN_060b2564(entry_ptr, 0, 0, 0);
        local_buf[0] = temp;
        if (temp) {
            result = (u32)-2;
        } else {
            FUN_060b25bc((u32)(local_buf + 2), 0, 0, 0);
            FUN_060b25bc((u32)(local_buf + 2), 0, 0, (u32)(u8)*(u8 *)(local_buf + 2));
            idx = (u32)(u8)local_buf[2];
            idx = idx - 1;
            idx = idx << 2;
            val = *(u32 *)(entry_ptr + idx);
            val = val & G_060BC304;
            if (val == 0) {
                result = (u32)-15;
            } else {
                temp = FUN_060be4b8(G_060BC2F2, 0, 0, 0, channel);
                local_buf[0] = temp;
                *(u32 *)(work_ram + 60) = G_060BC30C;
            }
        }
    }

    return result;
}

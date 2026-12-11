/* Translation unit tu_0602bc70 (0x0602BC70..0x0602C6F4, 2692 bytes) */
#include "sh2.h"

#define TRACE_IDX (*(volatile u8 *)0x0607AF8C)
#define TRACE_BUF ((volatile u32 *)0x060A6CE8)
#define TRACE_LOG(v) (TRACE_BUF[TRACE_IDX++] = (u32)(v))

#define G_002B1800 (*(u32 *)0x002B1800)
#define G_060A7DE4 (*(u32 *)0x060A7DE4)
#define G_060A7DF0 (*(u32 *)0x060A7DF0)
#define G_0606B8A4 (*(u32 *)0x0606B8A4)
#define G_060A4908 (*(u32 *)0x060A4908)
#define G_25A00404 (*(u32 *)0x25A00404)
#define G_25A00080 (*(u32 *)0x25A00080)
#define G_060A490C (*(u32 *)0x060A490C)
#define G_25A000A0 (*(u32 *)0x25A000A0)
#define G_25A00000 (*(u32 *)0x25A00000)
#define G_25A00400 (*(u32 *)0x25A00400)
#define G_060A4910 (*(u32 *)0x060A4910)
#define G_25A00408 (*(u32 *)0x25A00408)
#define G_060A4914 (*(u32 *)0x060A4914)
#define G_0609D154 (*(u32 *)0x0609D154)
#define G_0609D134 (*(volatile s16 *)0x0609D134)
#define G_0606B700 ((volatile u32 *)0x0606B700)
#define G_0609D140 (*(u32 *)0x0609D140)
#define G_0609D150 (*(s16 *)0x0609D150)

extern u32 FUN_06006a50(u32);
extern s32 gfs_name_to_id(u32);
extern void FUN_06006e04(const char *, u32);
extern s32 gfs_load(s32, s32, u32, s32);
extern u32 FUN_060b28d0(u32 *);
extern u32 FUN_060b2b30(u32);
extern void FUN_0602c97c(s8);
extern u8 FUN_060b2b9e(s32);
extern void FUN_06006b20(void *);
extern u32 FUN_06006b28(u32 *, u32);
extern u8 FUN_060b2e3a(void);
extern u8 FUN_060b2ddc(void);
extern void FUN_0602cf94(void);
extern u32 *FUN_0602c9e4(s8);
extern void FUN_060b2c18(s32, s32);
extern void FUN_0602ce70(void);
extern void FUN_060b4ae8(u32, s32 *, s32 *, s32 *);
extern s32 FUN_060b4c60(u32, s32, u32, s32);
extern void gfs_get_file_info(u32, s32 *, s32, s32, s32);
extern void *FUN_060b4862(s32);
extern void gfs_close(u32);
extern void FUN_060aca88(s32, s32, s32);
extern void FUN_060acce8(s32, s32);

void FUN_0602bf8e(u8 bank);
u32 *FUN_0602c346(s8 id);
void FUN_0602c4fc(void);

/* @func 0x0602BC70 DECOMPILED */
void FUN_0602bc70(void)
{
    u32 low_work_ram;
    s32 result;
    s32 saved_result;
    u32 param_count;
    u32 param_base;
    s32 param_value;
    u32 temp;
    u32 *hdr;
    u32 *stack_frame;

    low_work_ram = 0x002B1800;

    FUN_06006a50((u32)TRACE_IDX << 2);
    TRACE_LOG(0x0003005E);

    TRACE_LOG(0x00030064);
    result = gfs_name_to_id(0x060A7DD8u);
    if (result >= 0) {
        saved_result = result;
    } else {
        saved_result = 0;
        FUN_06006e04((const char *)G_060A7DE4, G_060A7DF0);
    }

    param_count = G_002B1800;
    param_base = 0;
    param_value = 0;
    TRACE_LOG(0x00030069);

    do {
        result = gfs_load(saved_result, (s32)param_base, (u32)param_value, (s32)param_count);
        param_value = result;
    } while (result >= 0);

    saved_result = result;

    TRACE_LOG(0x00030074);
    TRACE_LOG(0x00030076);

    stack_frame = (u32 *)0x060A4908;
    stack_frame[0] = low_work_ram;
    stack_frame[1] = (u32)saved_result;

    TRACE_LOG(0x00030078);
    stack_frame[2] = G_0606B8A4;

    TRACE_LOG(0x0003007A);
    stack_frame[3] = param_count;

    TRACE_LOG(0x00030080);
    FUN_060b28d0(stack_frame);

    TRACE_LOG(0x00030082);
    FUN_060b2b30(15);

    TRACE_LOG(0x00030084);
    temp = G_25A00404;
    G_060A4908 = G_25A00080 + *(u32 *)temp;

    TRACE_LOG(0x00030087);
    temp = G_25A000A0;
    G_060A490C = temp + *(u32 *)G_25A00404;

    TRACE_LOG(0x00030089);
    temp = G_25A00000 + 8;
    temp = *(u32 *)(G_25A00400 + temp);
    temp = temp + G_25A00000;
    G_060A4910 = *(u8 *)temp;

    TRACE_LOG(0x0003008B);
    temp = G_25A00408;
    G_060A4914 = G_25A00408 + *(u32 *)temp + G_25A00000;

    TRACE_LOG(0x0003008D);
    FUN_0602c97c(0);

    TRACE_LOG(0x00030092);
    hdr = FUN_0602c346(0);

    TRACE_LOG(0x00030096);
    if (hdr == (u32 *)0) {
        for (;;) {
            TRACE_LOG(0x00030098);
        }
    }

    hdr[1] |= 0x80000000U;
    hdr[3] |= 0x80000000U;
    hdr[5] |= 0x80000000U;
    hdr[7] |= 0x80000000U;

    TRACE_LOG(0x0003009E);
    FUN_060b2b9e(0);
}

/* @func 0x0602BF32 DECOMPILED */
s32 FUN_0602bf32(void)
{
    u32 ptr;
    u32 n;

    FUN_06006b20((void *)0x060BFBD6);

    G_0609D154 = FUN_06006b28(&ptr, 0x060A7E00);

    n = (u32)sh2_rd8(ptr + 7) - 48;
    G_0609D154 = G_0609D154 - n + 1;

    return (s32)G_0609D154;
}

/* @func 0x0602BF74 DECOMPILED */
void FUN_0602bf74(void)
{
    s16 v = G_0609D134;

    if (v >= 0) {
        G_0609D134 = -1;
        FUN_0602bf8e((u8)v);
    }
}

/* @func 0x0602BF8E DECOMPILED */
void FUN_0602bf8e(u8 bank)
{
    u32 bank_u;
    s32 i;
    u32 *hdr;
    u8 *entry;
    s16 pending;
    s32 count;
    u32 *handles;
    u32 *blk;
    u32 dst;
    s32 num_sec;
    s32 sec_size;
    s32 rem_size;
    s32 err_code;
    void *err_str;

    TRACE_LOG(0x000300F2U);
    bank_u = (u32)bank;

    if ((s32)G_0609D134 == (s32)bank_u) {
        return;
    }
    if ((s32)bank_u >= 65) {
        return;
    }

    TRACE_LOG(0x000300F7U);
    for (i = 0; i < 100; i++) {
        if (FUN_060b2e3a() == 0) {
            break;
        }
    }

    TRACE_LOG(0x000300F9U);
    for (i = 0; i < 100; i++) {
        if (FUN_060b2ddc() == 0) {
            break;
        }
    }

    TRACE_LOG(0x000300FBU);
    FUN_0602cf94();

    TRACE_LOG(0x000300FDU);
    FUN_0602c97c((s8)bank);

    TRACE_LOG(0x00030100U);
    hdr = FUN_0602c9e4(0);
    if (hdr == (u32 *)0) {
        for (;;) {
            TRACE_LOG(0x00030104U);
        }
    }

    hdr[1] |= 0x80000000U;
    hdr[3] |= 0x80000000U;
    hdr[5] |= 0x80000000U;
    hdr[7] |= 0x80000000U;

    TRACE_LOG(0x00030109U);
    for (i = 0; i < 100; i++) {
        if (FUN_060b2b9e(0) == 0) {
            break;
        }
    }

    TRACE_LOG(0x0003010CU);
    FUN_060b2c18(0, 0);

    TRACE_LOG(0x0003010FU);
    FUN_0602ce70();

    TRACE_LOG(0x00030111U);
    entry = (u8 *)0x06069EA0 + (bank_u + 1U) * 96U;
    FUN_06006b20((void *)0x060BFBD6);

    TRACE_LOG(0x00030119U);
    pending = *(volatile s16 *)0x0609D150;
    if (pending >= 0) {
        if ((s32)pending == (s32)bank_u) {
            handles = (u32 *)0x0609D140;
            for (count = 4; count != 0; count--) {
                entry -= 16;
                blk = FUN_0602c9e4((s8)*entry);
                if (blk != (u32 *)0) {
                    dst = (*blk & 0x000FFFFFU) + 0x25A00000U;
                    TRACE_LOG(0x00030128U);
                    FUN_060b4ae8(*handles, &sec_size, &num_sec, &rem_size);
                    TRACE_LOG(0x0003012BU);
                    TRACE_LOG(0x00030130U);
                    if (FUN_060b4c60(*handles, num_sec, dst,
                                     (num_sec - 1) * sec_size + rem_size) == 0) {
                        TRACE_LOG(0x00030133U);
                        gfs_get_file_info(*handles, &err_code, 0, 0, 0);
                        TRACE_LOG(0x00030135U);
                        err_str = FUN_060b4862(err_code);
                        FUN_06006e04((const char *)0x060A7E08, (u32)err_str);
                        TRACE_LOG(0x00030137U);
                    }
                    TRACE_LOG(0x0003013AU);
                    blk[1] |= 0x80000000U;
                    blk[3] |= 0x80000000U;
                }
                TRACE_LOG(0x00030149U);
                gfs_close(*handles++);
            }
            *(volatile s16 *)0x0609D150 = -1;
            return;
        }
        TRACE_LOG(0x00030152U);
        FUN_0602c4fc();
    }

    for (count = 4; count != 0; count--) {
        entry -= 16;
        TRACE_LOG(0x00030156U);
        blk = FUN_0602c346((s8)*entry);
        if (blk != (u32 *)0) {
            TRACE_LOG(0x00030159U);
            blk[1] |= 0x80000000U;
            blk[3] |= 0x80000000U;
            TRACE_LOG(0x0003015CU);
        }
    }
}

/* @func 0x0602C346 DECOMPILED */
u32 *FUN_0602c346(s8 id)
{
    u32 entry;
    u32 name_ptr;
    u32 *slot_ptr;
    u32 dst;
    s32 fd;
    s32 rc;

    TRACE_LOG(0x0003016FUL);
    entry = 0x06069EA0UL + (u32)((s32)G_0609D134 * 96);

    TRACE_LOG(0x00030173UL);
    while (*(volatile u8 *)entry != (u8)id) {
        entry += 8UL;
        TRACE_LOG(0x00030174UL);
    }

    TRACE_LOG(0x00030175UL);
    name_ptr = G_0606B700[*(volatile u8 *)(entry + 4)];
    slot_ptr = FUN_0602c9e4(id);

    if (slot_ptr != (u32 *)0) {
        dst = 0x25A00000UL + (*(volatile u32 *)slot_ptr & 0x000FFFFFUL);

        TRACE_LOG(0x0003017CUL);
        fd = gfs_name_to_id(name_ptr);
        if (fd < 0) {
            FUN_06006e04((const char *)0x060A7DF0UL, name_ptr);
        }

        TRACE_LOG(0x0003017FUL);
        TRACE_LOG(0x00030185UL);

        rc = gfs_load(fd, 0, dst, -1);
        if (rc < 0) {
            TRACE_LOG(0x00030187UL);
            FUN_06006e04((const char *)0x060A7E14UL, name_ptr);
        }
    }

    TRACE_LOG(0x0003018CUL);
    return slot_ptr;
}

/* @func 0x0602C4FC DECOMPILED */
void FUN_0602c4fc(void)
{
    u32 *handles;
    u32 loop_counter;

    TRACE_LOG(0x00030198UL);

    if (G_0609D150 >= 0) {
        handles = &G_0609D140;
        TRACE_LOG(0x0003019AUL);
        for (loop_counter = 4; loop_counter != 0; loop_counter--) {
            TRACE_LOG(0x000301A7UL);
            gfs_close(*handles++);
            TRACE_LOG(0x000301A9UL);
        }
        TRACE_LOG(0x000301ACUL);
        G_0609D150 = -1;
    }

    TRACE_LOG(0x000301B0UL);
}

/* Unlisted retail gap helper at 0x0602C5BC (pool alignment) */
void FUN_0602c5bc(void)
{
    FUN_060aca88(6, 0, 0);
    FUN_060acce8(8, 4);
    FUN_060acce8(4, 5);
    FUN_060acce8(0x2000, 7);
    FUN_060acce8(0x0400, 4);
    FUN_060acce8(0x0800, 4);
    FUN_060acce8(0x1000, 6);
    FUN_060acce8(0x0200, 3);
    FUN_060acce8(0x4000, 4);
    FUN_060acce8(0x8000, 6);
    ((void (*)(s32))0x0600DC54)(60);
}

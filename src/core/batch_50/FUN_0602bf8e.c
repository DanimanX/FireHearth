/* ROM 0x0602BF8E */
// @func 0x0602BF8E DECOMPILED
#include "sh2.h"

extern u8   FUN_060b2e3a(void);
extern u8   FUN_060b2ddc(void);
extern void FUN_0602cf94(void);
extern void FUN_0602c97c(s8 bank);
extern u32 *FUN_0602c9e4(s8 id);
extern u8   FUN_060b2b9e(s32 arg);
extern void FUN_060b2c18(s32 arg0, s32 arg1);
extern void FUN_0602ce70(void);
extern void FUN_06006b20(void *arg);
extern void FUN_060b4ae8(u32 handle, s32 *out_a, s32 *out_b, s32 *out_c);
extern s32  FUN_060b4c60(u32 handle, s32 count, u32 dst, s32 size);
extern void gfs_get_file_info(u32 handle, s32 *out_err, s32 a, s32 b, s32 c);
extern void *FUN_060b4862(s32 err);
extern void FUN_06006e04(void *dst, void *src);
extern void FUN_060b4954(u32 handle);
extern void FUN_0602c4fc(void);
extern u32 *FUN_0602c346(s8 id);

#define TRACE_IDX (*(volatile u8 *)0x0607AF8C)
#define TRACE_BUF ((volatile u32 *)0x060A6CE8)
#define TRACE_LOG(v) (TRACE_BUF[TRACE_IDX++] = (u32)(v))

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

    if ((s32)(*(volatile s16 *)0x0609D134) == (s32)bank_u) {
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
                        FUN_06006e04((void *)0x060A7E08, err_str);
                        TRACE_LOG(0x00030137U);
                    }
                    TRACE_LOG(0x0003013AU);
                    blk[1] |= 0x80000000U;
                    blk[3] |= 0x80000000U;
                }
                TRACE_LOG(0x00030149U);
                FUN_060b4954(*handles++);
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

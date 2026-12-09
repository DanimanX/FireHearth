/* ROM 0x060332C0 */
// @func 0x060332C0 DECOMPILED
#include "sh2.h"

#define G_06074430 (*(u16 *)0x06074430)
#define G_0607AF8C (*(u8  *)0x0607AF8C)
#define G_060A6CE8 (*(u32 *)0x060A6CE8)

extern void FUN_06032f80(void);

void FUN_060332c0(void)
{
    u16 *dest_ptr = (u16 *)0x06074430;
    u8  *counter_ptr = (u8  *)0x0607AF8C;
    u32 *table_base = (u32 *)0x060A6CE8;
    u32 table_val;
    u8  counter;
    u16 word_val;

    /* First word store from pool constant 0x060333B0 */
    word_val = *(u16 *)0x060333B0;
    *dest_ptr = word_val;

    /* Block 1: counter increment, store 0x000203E7, second word from 0x060333B2 */
    counter = G_0607AF8C;
    G_0607AF8C = counter + 1;
    table_val = 0x000203E7;
    table_base[(counter & 0xFF) << 2] = table_val;

    word_val = *(u16 *)0x060333B2;
    *dest_ptr = word_val;

    /* Block 2: counter increment, store table_val, third word from 0x060333B4 */
    counter = G_0607AF8C;
    G_0607AF8C = counter + 1;
    table_val += 1;
    table_base[(counter & 0xFF) << 2] = table_val;

    word_val = *(u16 *)0x060333B4;
    *dest_ptr = word_val;

    /* Block 3: counter increment, store table_val+1, fourth word from 0x060333B4+1 */
    counter = G_0607AF8C;
    G_0607AF8C = counter + 1;
    table_val += 1;
    table_base[(counter & 0xFF) << 2] = table_val;

    word_val = word_val + 1;
    *dest_ptr = word_val;

    /* Block 4: counter increment, store table_val+1 */
    counter = G_0607AF8C;
    G_0607AF8C = counter + 1;
    table_val += 1;
    table_base[(counter & 0xFF) << 2] = table_val;

    /* Block 5: counter increment, store table_val+1, then call FUN_06032f80 */
    counter = G_0607AF8C;
    G_0607AF8C = counter + 1;
    table_val += 1;
    table_base[(counter & 0xFF) << 2] = table_val;

    FUN_06032f80();

    /* Block 6: counter increment, store 0x000203ED via indirect call */
    counter = G_0607AF8C;
    G_0607AF8C = counter + 1;
    table_val = 0x000203ED;
    table_base[(counter & 0xFF) << 2] = table_val;

    word_val = *(u16 *)0x060333B6;
    ((void (*)(void))(*(u32 *)0x060ACBA8))();

    /* Block 7: counter increment, store table_val, word from 0x060333B8 */
    counter = G_0607AF8C;
    G_0607AF8C = counter + 1;
    table_val += 1;
    table_base[(counter & 0xFF) << 2] = table_val;

    word_val = *(u16 *)0x060333B8;
    *dest_ptr = word_val;

    /* Block 8: counter increment, store table_val+1, word incremented */
    counter = G_0607AF8C;
    G_0607AF8C = counter + 1;
    table_val += 1;
    table_base[(counter & 0xFF) << 2] = table_val;

    word_val = word_val + 1;
    *dest_ptr = word_val;

    /* Block 9: counter increment, store table_val+1, word incremented */
    counter = G_0607AF8C;
    G_0607AF8C = counter + 1;
    table_val += 1;
    table_base[(counter & 0xFF) << 2] = table_val;

    word_val = word_val + 1;
    *dest_ptr = word_val;

    /* Block 10: counter increment, store table_val+1, word incremented */
    counter = G_0607AF8C;
    G_0607AF8C = counter + 1;
    table_val += 1;
    table_base[(counter & 0xFF) << 2] = table_val;

    word_val = word_val + 1;
    *dest_ptr = word_val;

    /* Block 11: counter increment, store table_val+1 */
    counter = G_0607AF8C;
    G_0607AF8C = counter + 1;
    table_val += 1;
    table_base[(counter & 0xFF) << 2] = table_val;

    /* Block 12: counter increment, store table_val+1 */
    counter = G_0607AF8C;
    G_0607AF8C = counter + 1;
    table_val += 1;
    table_base[(counter & 0xFF) << 2] = table_val;
}

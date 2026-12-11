/* ROM 0x060332C0 */
// @func 0x060332C0 DECOMPILED
#include "sh2.h"

extern void FUN_060acba8(void);

#define G_06074430 (*(volatile u16 *)0x06074430)
#define G_0607AF8C (*(volatile u8  *)0x0607AF8C)
#define G_060A6CE8 ((volatile u32 *)0x060A6CE8)

extern void FUN_06032f80(void);

void FUN_060332c0(void)
{
    u32 table_val;
    u16 word_val;

    G_06074430 = 0x03E7;

    table_val = 0x000203E7;
    G_060A6CE8[G_0607AF8C++] = table_val;
    G_06074430 = 0x03E8;

    table_val += 1;
    G_060A6CE8[G_0607AF8C++] = table_val;
    word_val = 0x03E9;
    G_06074430 = word_val;

    table_val += 1;
    G_060A6CE8[G_0607AF8C++] = table_val;
    word_val += 1;
    G_06074430 = word_val;

    table_val += 1;
    G_060A6CE8[G_0607AF8C++] = table_val;

    table_val += 1;
    G_060A6CE8[G_0607AF8C++] = table_val;
    FUN_06032f80();

    table_val = 0x000203ED;
    G_060A6CE8[G_0607AF8C++] = table_val;
    ((void (*)(int))(void *)FUN_060acba8)(0x0100);

    table_val = 0x000203EF;
    G_060A6CE8[G_0607AF8C++] = table_val;
    word_val = 0x03F0;
    G_06074430 = word_val;

    table_val += 1;
    G_060A6CE8[G_0607AF8C++] = table_val;
    word_val += 1;
    G_06074430 = word_val;

    table_val += 1;
    G_060A6CE8[G_0607AF8C++] = table_val;
    word_val += 1;
    G_06074430 = word_val;

    table_val += 1;
    G_060A6CE8[G_0607AF8C++] = table_val;
    word_val += 1;
    G_06074430 = word_val;

    table_val += 1;
    G_060A6CE8[G_0607AF8C++] = table_val;
}

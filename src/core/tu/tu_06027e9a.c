/* Translation unit tu_06027e9a (0x06027E9A..0x06028078, 478 bytes)
 *
 * Stage table lookup helpers (52-byte records at 0x06068B1C).
 */
#include "sh2.h"

extern void FUN_0601dbae(void);

typedef struct {
    u32 pad[8]; /* +0x00..0x1F */
    s16 outer;  /* +0x20 */
    s16 inner;  /* +0x22 */
} SearchResult; /* 36 bytes */

typedef struct {
    s16 id;
    u8  pad[20];
} InnerEntry; /* 22 bytes */

typedef struct {
    InnerEntry *entries; /* +0x00 */
    s16         field04; /* +0x04 */
    u8          pad[18];
} OuterEntry; /* 24 bytes */

#define G_06068B1C ((u8 *)0x06068B1C)
#define G_06068B3B ((s8 *)0x06068B3B)
#define G_060BFBCC (*(s16 *)0x060BFBCC)
#define G_0609C1E0 (*(s16 *)0x0609C1E0)

#define CALL_0601DBAE ((s32 (*)(s32))(void *)FUN_0601dbae)

/* ROM 0x06027E9A */
// @func 0x06027E9A DECOMPILED
SearchResult FUN_06027e9a(s16 target)
{
    SearchResult res;
    OuterEntry *p;
    InnerEntry *e;

    res.outer = 0;
    {
        u8 *base = G_06068B1C;
        p = *(OuterEntry **)(base + (s16)(G_060BFBCC * 52));
    }
    while (p != 0) {
        e = p->entries;
        res.inner = 0;
        while (e->id != -1) {
            if (e->id == target) {
                goto done;
            }
            e++;
            res.inner++;
        }
        p++;
        res.outer++;
    }
done:
    return res;
}

/* ROM 0x06027F16 */
// @func 0x06027F16 MATCHING
OuterEntry *FUN_06027f16(s16 idx)
{
    return *(OuterEntry **)(G_06068B1C + (s16)(idx * 52));
}

/* Unlisted static helper at ROM 0x06027F28..0x06027F50 (40 bytes) */
s16 FUN_06027f28(void)
{
    OuterEntry *list = *(OuterEntry **)(G_06068B1C + (s16)(G_060BFBCC * 52));
    return list[G_0609C1E0].field04;
}

/* ROM 0x06027F50 */
// @func 0x06027F50 MATCHING
s8 FUN_06027f50(s16 idx)
{
    if (CALL_0601DBAE(0x03D7) != 0) {
        return 0;
    }
    return G_06068B3B[(s16)(idx * 52)];
}

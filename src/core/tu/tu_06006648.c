/* Translation unit tu_06006648 (0x06006648..0x060067CC, 388 bytes)
 *
 * K&R-style circular free-list heap allocator supporting multiple memory
 * arenas (High Work RAM / Low Work RAM).
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_06006648              (4B): MATCHING (same-TU bra mkr_malloc)
 *   - thunk_thunk_FUN_06006706  (4B): DECOMPILED (CLOSE 100%; same-TU bra
 *                                     mkr_free with -10B tighter body)
 *   - FUN_06006654             (16B): DECOMPILED (CLOSE 100%; pool disp only)
 *   - mkr_malloc             (82B): DECOMPILED (83%; SHC 5.0r32 emits
 *                                     extu.w instead of literal 0xFFFF mask)
 *   - mkr_realloc             (76B): DECOMPILED (87%; SHC 5.0r32 uses
 *                                     post-increment @r5+ in byte copy loop)
 *   - mkr_free            (128B): DECOMPILED (91%)
 *   - FUN_06006786             (42B): DECOMPILED (CLOSE 100%; pool disp only)
 */
#include "sh2.h"

typedef struct HeapHdr {
    struct HeapHdr *next;
    u32 size;
} HeapHdr;

#define G_06083F7C ((HeapHdr **)0x06083F7C)

void *mkr_malloc(u32 nbytes, u32 arena);
void *mkr_realloc(void *ptr, u32 nbytes);
void mkr_free(void *ap);
u32 FUN_06006786(u32 addr);

/* ROM 0x06006648 */
// @func 0x06006648 MATCHING
void *FUN_06006648(u32 nbytes)
{
    return mkr_malloc(nbytes, 0);
}

/* ROM 0x0600664C (unnamed thunk in symbols.txt) */
void *FUN_0600664c(void *ptr, u32 nbytes)
{
    return mkr_realloc(ptr, nbytes);
}

/* ROM 0x06006650 */
// @func 0x06006650 DECOMPILED
void thunk_thunk_FUN_06006706(void *ap)
{
    mkr_free(ap);
}

/* ROM 0x06006654 */
// @func 0x06006654 DECOMPILED
void FUN_06006654(HeapHdr *base, u32 nbytes, u32 arena)
{
    base->next = base;
    G_06083F7C[arena] = base;
    base->size = nbytes >> 3;
}

/* ROM 0x06006664 */
// @func 0x06006664 DECOMPILED
void *mkr_malloc(u32 nbytes, u32 arena)
{
    HeapHdr **freep;
    HeapHdr *prevp;
    HeapHdr *p;
    u32 nunits;

    nunits = (nbytes + sizeof(HeapHdr) - 1) / sizeof(HeapHdr) + 1;
    freep = &G_06083F7C[arena & 0xFFFF];
    prevp = *freep;

    for (p = prevp->next; ; prevp = p, p = p->next) {
        if (p->size >= nunits) {
            if (p->size == nunits) {
                prevp->next = p->next;
            } else {
                p->size -= nunits;
                p += p->size;
                p->size = nunits;
            }
            *freep = prevp;
            return (void *)(p + 1);
        }
        if (p == *freep) {
            return 0;
        }
    }
}

/* ROM 0x060066BA */
// @func 0x060066BA DECOMPILED
void *mkr_realloc(void *ptr, u32 nbytes)
{
    u32 arena;
    void *dst;
    u32 i;

    arena = FUN_06006786((u32)ptr);
    if ((dst = mkr_malloc(nbytes, arena)) == 0) {
        return 0;
    }

    for (i = 0; i < nbytes; i++) {
        ((u8 *)dst)[i] = ((u8 *)ptr)[i];
    }

    mkr_free(ptr);
    return dst;
}

/* ROM 0x06006706 */
// @func 0x06006706 DECOMPILED
void mkr_free(void *ap)
{
    HeapHdr *bp;
    HeapHdr *p;
    u32 arena;

    arena = FUN_06006786((u32)ap);
    bp = (HeapHdr *)ap - 1;

    p = G_06083F7C[arena];
    goto check;
    do {
        if (p >= p->next && (bp > p || bp < p->next)) {
            break;
        }
        p = p->next;
    check:;
    } while (!(bp > p && bp < p->next));

    if (bp + bp->size == p->next) {
        bp->size += p->next->size;
        bp->next = p->next->next;
    } else {
        bp->next = p->next;
    }

    if (p + p->size == bp) {
        p->size += bp->size;
        p->next = bp->next;
    } else {
        p->next = bp;
    }

    G_06083F7C[arena] = p;
}

/* ROM 0x06006786 */
// @func 0x06006786 DECOMPILED
u32 FUN_06006786(u32 addr)
{
    u32 a = addr & 0x0FFFFFFF;

    if (a >= 0x06000000 && a < 0x06100000) {
        return 1;
    }
    if (a >= 0x0023E000 && a < 0x00263800) {
        return 2;
    }
    return 0;
}

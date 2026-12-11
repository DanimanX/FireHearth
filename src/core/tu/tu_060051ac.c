/* Translation unit tu_060051ac (0x060051AC..0x06005308, 348 bytes)
 *
 * Task/action pool lifecycle: reset all 5 pools, allocate and link pool nodes,
 * and release a pool's memory and metadata.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060051ac  (32B): DECOMPILED (CLOSE 100% of 16 insns; bsr displacement
 *                          differs by 4B because FUN_060051cc is 4B shorter)
 *   - FUN_060051cc (224B): DECOMPILED (96% of 112 insns; retail tail-calls
 *                          internal helper 0x06005222 with bra +0, whereas SHC
 *                          -speed eliminates the fallthrough bra)
 *   - FUN_060052ac  (54B): DECOMPILED (CLOSE 100% of 27 insns; r1 vs r3 for
 *                          indirect call target and 4B pool offset shift)
 */
#include "sh2.h"

extern void mkr_malloc(void);
extern void mkr_free(void);
extern void FUN_06042e00(void);
extern void FUN_06042e04(void);
extern void FUN_06055fbc(void);

typedef struct TaskNode TaskNode;
typedef void (*TaskFunc)(TaskNode *);

struct TaskNode {
    TaskFunc  func;       /* +0x00 */
    TaskNode *next;       /* +0x04 */
    TaskNode *prev;       /* +0x08 */
    u8        f0c;        /* +0x0C */
    u8        f0d;        /* +0x0D */
    u8        f0e;        /* +0x0E */
    s8        group;      /* +0x0F */
    u8        pad[0x120]; /* +0x10..0x12F (total size 0x130 = 304 bytes) */
};

typedef struct {
    TaskNode *mem;        /* +0x00 */
    TaskNode *head;       /* +0x04 */
    TaskNode *free_head;  /* +0x08 */
    TaskNode *first_free; /* +0x0C */
    u8        free_count; /* +0x10 */
    u8        used_count; /* +0x11 */
    u8        pad[2];     /* +0x12 */
} TaskPool;

#define TASK_POOL(g) ((TaskPool *)((u8 *)0x060A1368 + (s8)((g) * 20)))
#define G_TASK_MAX   ((u8 *)0x06056A50)

#define CALL_06006664 ((TaskNode *(*)(s32, s32))(void *)mkr_malloc)
#define CALL_06006706 ((void (*)(void *))(void *)mkr_free)
#define CALL_06042E00 ((void (*)(const char *, ...))(void *)FUN_06042e00)
#define CALL_06042E04 ((void (*)(void))(void *)FUN_06042e04)
#define CALL_06055FBC ((void *(*)(void *, s32, s32))(void *)FUN_06055fbc)

void FUN_060051cc(s32 group);
static void FUN_06005222(s32 group);
void FUN_060052ac(s32 group);

/* ROM 0x060051AC */
// @func 0x060051AC DECOMPILED
void FUN_060051ac(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        FUN_060052ac(i);
        FUN_060051cc(i);
    }
}

/* ROM 0x060051CC */
// @func 0x060051CC DECOMPILED
void FUN_060051cc(s32 group)
{
    u32 count;
    TaskNode *mem;
    TaskPool *pool;

    count = G_TASK_MAX[group];
    mem = CALL_06006664((s32)(count * sizeof(TaskNode)), 1);
    if (mem == 0) {
        CALL_06042E00((const char *)0x060A71F0);
        CALL_06042E04();
    }
    pool = TASK_POOL(group);
    pool->mem = mem;
    FUN_06005222(group);
}

static void FUN_06005222(s32 group)
{
    TaskPool *pool;
    s32 count;
    TaskNode *node;
    s32 i;

    pool = TASK_POOL(group);
    count = G_TASK_MAX[group];
    node = pool->mem;
    CALL_06055FBC(node, 0, count * (s32)sizeof(TaskNode));

    pool->head = node;
    pool->head->next = pool->head;
    pool->head->prev = pool->head;
    pool->head->group = (s8)group;

    node++;
    pool->free_head = node;
    pool->first_free = node;

    for (i = 1; i < count - 1; i++) {
        node->next = node + 1;
        node++;
    }
    node->next = pool->head;

    pool->used_count = 1;
    pool->free_count = (u8)(count - 1);
}

/* ROM 0x060052AC */
// @func 0x060052AC DECOMPILED
void FUN_060052ac(s32 group)
{
    TaskPool *pool;
    TaskNode *head;

    pool = TASK_POOL(group);
    head = pool->head;
    if (head != 0) {
        CALL_06006706(head);
    }
    pool->head = 0;
    pool->free_head = 0;
    pool->first_free = 0;
    pool->used_count = 0;
    pool->free_count = 0;
}

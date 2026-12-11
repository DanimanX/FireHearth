/* Translation unit tu_06005308 (0x06005308..0x060054F4, 492 bytes)
 *
 * Task/action doubly-linked list pool operations: node allocation (before/after
 * cursor), node deactivation, node unlinking to free list, list traversal, and
 * capacity overflow check.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_06005308  (28B): MATCHING
 *   - FUN_06005324 (118B): DECOMPILED (98% of 59 insns; mov.b @(r0,r4),r3 vs r0)
 *   - FUN_0600539a (118B): DECOMPILED (98% of 59 insns; mov.b @(r0,r4),r3 vs r0)
 *   - FUN_06005410   (6B): MATCHING
 *   - FUN_06005416  (72B): DECOMPILED (CLOSE 100% of 36 insns; r5/r6/r7 rotation)
 *   - FUN_0600545e  (66B): MATCHING
 *   - FUN_060054a0  (52B): MATCHING
 */
#include "sh2.h"

extern void FUN_06055fbc(void);
extern void FUN_06042e00(void);
extern void FUN_06042e04(void);

typedef struct TaskNode TaskNode;
typedef void (*TaskFunc)(TaskNode *);

struct TaskNode {
    TaskFunc  func;     /* +0x00 */
    TaskNode *next;     /* +0x04 */
    TaskNode *prev;     /* +0x08 */
    u8        f0c;      /* +0x0C */
    u8        f0d;      /* +0x0D */
    u8        f0e;      /* +0x0E */
    s8        group;    /* +0x0F */
    u8        f10;      /* +0x10 */
    u8        f11;      /* +0x11 */
    u8        pad[2];   /* +0x12 */
};

typedef struct {
    void     *mem;        /* +0x00 */
    TaskNode *head;       /* +0x04 */
    TaskNode *free_head;  /* +0x08 */
    TaskNode *first_free; /* +0x0C */
    u8        free_count; /* +0x10 */
    u8        used_count; /* +0x11 */
    u8        pad[2];     /* +0x12 */
} TaskPool;

#define TASK_POOL(g) ((TaskPool *)((u8 *)0x060A1368 + (s8)((g) * 20)))
#define G_TASK_MAX   ((u8 *)0x06056A50)

#define CALL_06055FBC ((void *(*)(void *, s32, s32))(void *)FUN_06055fbc)
#define CALL_06042E00 ((void (*)(const char *, ...))(void *)FUN_06042e00)
#define CALL_06042E04 ((void (*)(void))(void *)FUN_06042e04)

TaskNode *FUN_0600539a(TaskNode *obj, TaskFunc func);
TaskNode *FUN_06005416(TaskNode *node);
void FUN_060054a0(s32 group);

/* ROM 0x06005308 */
// @func 0x06005308 MATCHING
TaskNode *FUN_06005308(TaskFunc func, s32 group)
{
    return FUN_0600539a(*(TaskNode **)((u8 *)0x060A136C + (s8)(group * 20)), func);
}

/* ROM 0x06005324 */
// @func 0x06005324 DECOMPILED
TaskNode *FUN_06005324(TaskNode *obj, TaskFunc func)
{
    s32 group;
    TaskPool *pool;
    TaskNode *node;
    TaskNode *next;

    group = obj->group;
    FUN_060054a0(group);
    pool = TASK_POOL(group);
    if (pool->free_count != 0) {
        node = pool->free_head;
        next = obj->next;
        pool->free_head = node->next;
        pool->used_count++;
        pool->free_count--;
        CALL_06055FBC(node, 0, sizeof(TaskNode));
        node->prev = obj;
        node->next = next;
        node->func = func;
        node->group = (s8)group;
        obj->next = node;
        next->prev = node;
    } else {
        node = pool->head;
    }
    return node;
}

/* ROM 0x0600539A */
// @func 0x0600539A DECOMPILED
TaskNode *FUN_0600539a(TaskNode *obj, TaskFunc func)
{
    s32 group;
    TaskPool *pool;
    TaskNode *node;
    TaskNode *prev;

    group = obj->group;
    FUN_060054a0(group);
    pool = TASK_POOL(group);
    if (pool->free_count != 0) {
        node = pool->free_head;
        prev = obj->prev;
        pool->free_head = node->next;
        pool->used_count++;
        pool->free_count--;
        CALL_06055FBC(node, 0, sizeof(TaskNode));
        node->prev = prev;
        node->next = obj;
        node->func = func;
        node->group = (s8)group;
        obj->prev = node;
        prev->next = node;
    } else {
        node = pool->head;
    }
    return node;
}

/* ROM 0x06005410 */
// @func 0x06005410 MATCHING
void FUN_06005410(u32 *p)
{
    *p = 0;
}

/* ROM 0x06005416 */
// @func 0x06005416 DECOMPILED
TaskNode *FUN_06005416(TaskNode *node)
{
    s32 group;
    TaskPool *pool;
    TaskNode *next;
    TaskNode *prev;

    group = node->group;
    pool = TASK_POOL(group);
    prev = node->prev;
    next = node->next;
    prev->next = next;
    next->prev = prev;
    node->func = 0;
    node->f0e = 0;
    node->f0d = 0;
    node->f0c = 0;
    node->f11 = 0;
    node->f10 = 0;
    node->next = pool->free_head;
    pool->free_head = node;
    pool->used_count--;
    pool->free_count++;
    return next;
}

/* ROM 0x0600545E */
// @func 0x0600545E MATCHING
void FUN_0600545e(s32 group)
{
    TaskPool *pool;
    TaskNode *p;
    TaskFunc fn;

    pool = TASK_POOL(group);
    p = pool->head->next;
    goto check;
    do {
        fn = p->func;
        if (fn == 0) {
            p = FUN_06005416(p);
        } else {
            fn(p);
            p = p->next;
        }
    check:;
    } while (p != pool->head);
}

/* ROM 0x060054A0 */
// @func 0x060054A0 MATCHING
void FUN_060054a0(s32 group)
{
    if (TASK_POOL(group)->used_count >= G_TASK_MAX[group]) {
        CALL_06042E00((const char *)0x060A7218);
        CALL_06042E04();
    }
}

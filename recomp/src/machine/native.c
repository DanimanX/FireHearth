/* FireHearth recomp: dispatch to statically recompiled SH-2 code. See native.h. */
#include "native.h"
#include "disc.h"
#include "sh2_ops.h"

#include <stdlib.h>

static saturn_t *g_sat;
static const fh_native_block_t **g_table;   /* one slot per halfword of the program */
static uint32_t g_base, g_size;
static int g_mode;
static native_stats_t g_stats;

/* ------------------------------------------------------------ journal */

typedef struct { uint8_t *p; uint8_t old; } jent_t;

static jent_t *g_j;
static size_t g_jn, g_jcap;
static int g_io;
static sh2_bus_t g_bus;                     /* the machine's real bus */
#define JOURNAL_MAX 65536

static void jlog(uint8_t *p, int n)
{
    for (int i = 0; i < n; i++) {
        if (g_jn == g_jcap) {
            g_jcap = g_jcap ? g_jcap * 2 : 1024;
            g_j = realloc(g_j, g_jcap * sizeof *g_j);
            if (!g_j) abort();
        }
        g_j[g_jn].p = p + i;
        g_j[g_jn].old = p[i];
        g_jn++;
    }
}

static void jread(uint32_t a)
{
    if (!sat_mem_ptr(g_sat, a, 0)) g_io = 1;
}

static void jwrite(uint32_t a, int n)
{
    uint8_t *p = sat_mem_ptr(g_sat, a, 1);
    if (p) jlog(p, n); else g_io = 1;
}

static uint8_t j_rd8(void *x, uint32_t a) { jread(a); return g_bus.rd8(x, a); }
static uint16_t j_rd16(void *x, uint32_t a) { jread(a); return g_bus.rd16(x, a); }
static uint32_t j_rd32(void *x, uint32_t a) { jread(a); return g_bus.rd32(x, a); }
static void j_wr8(void *x, uint32_t a, uint8_t v) { jwrite(a, 1); g_bus.wr8(x, a, v); }
static void j_wr16(void *x, uint32_t a, uint16_t v) { jwrite(a, 2); g_bus.wr16(x, a, v); }
static void j_wr32(void *x, uint32_t a, uint32_t v) { jwrite(a, 4); g_bus.wr32(x, a, v); }

static void journal_bus(sh2_t *c)
{
    c->bus.rd8 = j_rd8; c->bus.rd16 = j_rd16; c->bus.rd32 = j_rd32;
    c->bus.wr8 = j_wr8; c->bus.wr16 = j_wr16; c->bus.wr32 = j_wr32;
}

/* CPU state that must agree after a block: everything except host plumbing. */
static void normalise(sh2_t *c)
{
    memset(&c->bus, 0, sizeof c->bus);
    c->native_hook = NULL;
    c->last_pc = 0;
    c->trace = 0;
    c->name = NULL;
}

static void report_divergence(const fh_native_block_t *b, const sh2_t *nat, const sh2_t *ref, size_t addr_diffs)
{
    if (g_stats.divergent > 20) return;
    fprintf(stderr, "native: block %08x diverges from the interpreter\n", b->addr);
    for (int i = 0; i < 16; i++)
        if (nat->r[i] != ref->r[i]) fprintf(stderr, "  r%d native=%08x interp=%08x\n", i, nat->r[i], ref->r[i]);
    if (nat->sr != ref->sr) fprintf(stderr, "  sr native=%08x interp=%08x\n", nat->sr, ref->sr);
    if (nat->pc != ref->pc) fprintf(stderr, "  pc native=%08x interp=%08x\n", nat->pc, ref->pc);
    if (nat->pr != ref->pr) fprintf(stderr, "  pr native=%08x interp=%08x\n", nat->pr, ref->pr);
    if (nat->cycles != ref->cycles) fprintf(stderr, "  cycles native=%lld interp=%lld\n", (long long)nat->cycles, (long long)ref->cycles);
    if (addr_diffs) fprintf(stderr, "  %zu memory bytes differ\n", addr_diffs);
}

static void run_verified(sh2_t *c, const fh_native_block_t *b)
{
    sh2_t snap = *c;
    g_bus = c->bus;
    journal_bus(c);
    g_jn = 0;
    g_io = 0;

    b->fn(c);
    c->bus = g_bus;
    if (g_io || g_jn > JOURNAL_MAX) { g_stats.unverified_io++; return; }

    /* native result */
    sh2_t nat = *c;
    size_t njn = g_jn;
    uint8_t *nfinal = malloc(njn ? njn : 1);
    if (!nfinal) abort();
    for (size_t i = 0; i < njn; i++) nfinal[i] = *g_j[i].p;

    /* roll back and replay through the interpreter */
    for (size_t i = njn; i-- > 0;) *g_j[i].p = g_j[i].old;
    *c = snap;
    journal_bus(c);
    for (int k = 0; k < b->ninsn; k++) {
        uint32_t pc = c->pc;
        exec(c, fetch(c, pc), pc, 0);
    }
    c->bus = g_bus;

    /* compare memory: every byte either run wrote */
    size_t diffs = 0;
    for (size_t i = 0; i < g_jn; i++) {
        uint8_t *p = g_j[i].p;
        uint8_t want = 0;
        int found = 0;
        for (size_t k = njn; k-- > 0;) if (g_j[k].p == p) { want = nfinal[k]; found = 1; break; }
        if (!found) {                       /* only the interpreter wrote it: native left the old value */
            for (size_t k = njn; k < g_jn; k++) if (g_j[k].p == p) { want = g_j[k].old; break; }
        }
        if (*p != want) diffs++;
    }
    free(nfinal);

    sh2_t a = nat, r = *c;
    normalise(&a);
    normalise(&r);
    if (g_io || diffs || memcmp(&a, &r, sizeof a)) {
        g_stats.divergent++;
        report_divergence(b, &nat, c, diffs);
        /* the interpreter's result stands */
    } else {
        g_stats.verified++;
    }
}

/* ------------------------------------------------------------ dispatch */

static int native_hook(sh2_t *c)
{
    uint32_t off = c->pc - g_base;
    if (off >= g_size) return 0;
    const fh_native_block_t *b = g_table[off >> 1];
    if (!b) return 0;
    if (memcmp(&g_sat->wram_hi[c->pc & 0xFFFFF], g_sat->boot_image + off, b->len)) {
        g_stats.stale++;
        return 0;
    }
    c->last_pc = c->pc;
    if (g_mode == NATIVE_VERIFY) run_verified(c, b);
    else b->fn(c);
    g_stats.blocks++;
    g_stats.insns += b->ninsn;
    return 1;
}

static void set_err(char *err, int errlen, const char *msg)
{
    if (err && errlen > 0) snprintf(err, (size_t)errlen, "%s", msg);
}

int native_attach(saturn_t *s, int mode, char *err, int errlen)
{
    if (mode == NATIVE_OFF) { native_detach(s); return 0; }
    if (fh_native_block_count == 0) {
        set_err(err, errlen, "no native code in this build (configure with -DFH_DISC=<your .cue> to generate it)");
        return -1;
    }
    if (!s->boot_image || s->boot_addr != fh_native_image_addr || s->boot_size != fh_native_image_size ||
        disc_crc32(s->boot_image, s->boot_size) != fh_native_image_crc) {
        set_err(err, errlen, "the native code was generated from a different boot program than this disc's");
        return -1;
    }
    free(g_table);
    g_table = calloc(s->boot_size / 2 + 1, sizeof *g_table);
    if (!g_table) { set_err(err, errlen, "out of memory"); return -1; }
    for (int i = 0; i < fh_native_block_count; i++) {
        uint32_t off = fh_native_blocks[i].addr - s->boot_addr;
        if (off < s->boot_size) g_table[off >> 1] = &fh_native_blocks[i];
    }
    g_sat = s;
    g_base = s->boot_addr;
    g_size = s->boot_size;
    g_mode = mode;
    memset(&g_stats, 0, sizeof g_stats);
    s->msh2.native_hook = native_hook;
    return 0;
}

void native_detach(saturn_t *s)
{
    s->msh2.native_hook = NULL;
    free(g_table);
    g_table = NULL;
}

const native_stats_t *native_stats(void) { return &g_stats; }

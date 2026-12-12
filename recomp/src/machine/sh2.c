/* FireHearth recomp: SH-2 interpreter. See sh2.h. Written from the SH-1/SH-2 programming
 * manual's instruction descriptions; no emulator code was copied. */
#include "sh2.h"

#include <stdio.h>
#include <string.h>

#define R (c->r)
#define T_GET() (c->sr & SH2_T)
#define T_SET(x) (c->sr = (c->sr & ~SH2_T) | ((x) ? SH2_T : 0))

/* ------------------------------------------------------------------ memory */

static inline uint32_t region(uint32_t a) { return a >> 29; }

static uint8_t rd8(sh2_t *c, uint32_t a)
{
    switch (region(a)) {
    case 0: case 1: return c->bus.rd8(c->bus.ctx, a & 0x1FFFFFFFu);
    case 6: return c->cache_data[a & 0xFFF];
    case 7: if (a >= 0xFFFFFE00u) return (uint8_t)sh2_onchip_read(c, a, 1); return 0;
    default: return 0;
    }
}

static uint16_t rd16(sh2_t *c, uint32_t a)
{
    switch (region(a)) {
    case 0: case 1: return c->bus.rd16(c->bus.ctx, a & 0x1FFFFFFEu);
    case 6: return (uint16_t)(c->cache_data[a & 0xFFE] << 8 | c->cache_data[(a & 0xFFE) + 1]);
    case 7: if (a >= 0xFFFFFE00u) return (uint16_t)sh2_onchip_read(c, a & ~1u, 2); return 0;
    default: return 0;
    }
}

static uint32_t rd32(sh2_t *c, uint32_t a)
{
    switch (region(a)) {
    case 0: case 1: return c->bus.rd32(c->bus.ctx, a & 0x1FFFFFFCu);
    case 6: {
        const uint8_t *p = &c->cache_data[a & 0xFFC];
        return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3];
    }
    case 7: if (a >= 0xFFFFFE00u) return sh2_onchip_read(c, a & ~3u, 4); return 0;
    default: return 0;
    }
}

static void wr8(sh2_t *c, uint32_t a, uint8_t v)
{
    switch (region(a)) {
    case 0: case 1: c->bus.wr8(c->bus.ctx, a & 0x1FFFFFFFu, v); break;
    case 6: c->cache_data[a & 0xFFF] = v; break;
    case 7: if (a >= 0xFFFFFE00u) sh2_onchip_write(c, a, v, 1); break;
    default: break;             /* associative purge / address array: no cache modelled */
    }
}

static void wr16(sh2_t *c, uint32_t a, uint16_t v)
{
    switch (region(a)) {
    case 0: case 1: c->bus.wr16(c->bus.ctx, a & 0x1FFFFFFEu, v); break;
    case 6: c->cache_data[a & 0xFFE] = (uint8_t)(v >> 8); c->cache_data[(a & 0xFFE) + 1] = (uint8_t)v; break;
    case 7: if (a >= 0xFFFFFE00u) sh2_onchip_write(c, a & ~1u, v, 2); break;
    default: break;
    }
}

static void wr32(sh2_t *c, uint32_t a, uint32_t v)
{
    switch (region(a)) {
    case 0: case 1: c->bus.wr32(c->bus.ctx, a & 0x1FFFFFFCu, v); break;
    case 6: {
        uint8_t *p = &c->cache_data[a & 0xFFC];
        p[0] = (uint8_t)(v >> 24); p[1] = (uint8_t)(v >> 16); p[2] = (uint8_t)(v >> 8); p[3] = (uint8_t)v;
        break;
    }
    case 7: if (a >= 0xFFFFFE00u) sh2_onchip_write(c, a & ~3u, v, 4); break;
    default: break;
    }
}

static inline uint16_t fetch(sh2_t *c, uint32_t a)
{
    if (region(a) <= 1) {
        const uint8_t *p = c->bus.fetch_ptr(c->bus.ctx, a & 0x1FFFFFFEu);
        if (p) return (uint16_t)(p[0] << 8 | p[1]);
    }
    return rd16(c, a);
}

/* ---------------------------------------------------------------- on-chip */

static void frt_sync(sh2_t *c)
{
    static const int div[4] = { 8, 32, 128, 1 };
    int d = div[c->tcr & 3];
    if ((c->tcr & 3) == 3) {            /* external clock: not used on Saturn */
        c->frc_base_cycles = c->cycles;
        return;
    }
    int64_t ticks = (c->cycles - c->frc_base_cycles) / d;
    if (ticks <= 0) return;
    uint32_t old = c->frc;
    uint32_t nv = old + (uint32_t)ticks;
    /* Output compare A/B flags (no interrupt modelling beyond the flag unless enabled). */
    if (old < c->ocra && nv >= c->ocra) { c->ftcsr |= 0x08; if (c->ftcsr & 1) nv = (nv - c->ocra) % (c->ocra + 1u); }
    if (old < c->ocrb && nv >= c->ocrb) c->ftcsr |= 0x04;
    if (nv > 0xFFFF) c->ftcsr |= 0x02;  /* overflow */
    c->frc = (uint16_t)nv;
    c->frc_base_cycles += ticks * d;
}

void sh2_frt_input_capture(sh2_t *c)
{
    frt_sync(c);
    c->icr = c->frc;
    c->ftcsr |= 0x80;
    c->sleeping = 0;
}

static void divu_32(sh2_t *c)
{
    int32_t dvd = (int32_t)c->dvdnt, dvs = (int32_t)c->dvsr;
    if (dvs == 0 || (dvd == INT32_MIN && dvs == -1)) {
        c->dvcr |= 1;
        c->dvdntl = c->dvdnt = dvd < 0 ? 0x80000000u : 0x7FFFFFFFu;
        c->dvdnth = 0;
        return;
    }
    c->dvdntl = c->dvdnt = (uint32_t)(dvd / dvs);
    c->dvdnth = (uint32_t)(dvd % dvs);
}

static void divu_64(sh2_t *c)
{
    int64_t dvd = (int64_t)((uint64_t)c->dvdnth << 32 | c->dvdntl);
    int64_t dvs = (int32_t)c->dvsr;
    if (dvs == 0) {
        c->dvcr |= 1;
        c->dvdntl = c->dvdnt = dvd < 0 ? 0x80000000u : 0x7FFFFFFFu;
        return;
    }
    int64_t q = dvd / dvs, r = dvd % dvs;
    if (q > INT32_MAX || q < INT32_MIN) {
        c->dvcr |= 1;
        c->dvdntl = c->dvdnt = q < 0 ? 0x80000000u : 0x7FFFFFFFu;
        return;
    }
    c->dvdntl = c->dvdnt = (uint32_t)q;
    c->dvdnth = (uint32_t)r;
}

uint32_t sh2_onchip_read(sh2_t *c, uint32_t a, int size)
{
    uint32_t off = a & 0x1FF;
    switch (off) {
    case 0x010: return c->tier;                         /* FRT */
    case 0x011: return c->ftcsr;
    case 0x012: frt_sync(c); return size == 2 ? c->frc : (uint32_t)(c->frc >> 8);
    case 0x013: frt_sync(c); return c->frc & 0xFF;
    case 0x014: return c->ocra >> 8;
    case 0x015: return c->ocra & 0xFF;
    case 0x016: return c->tcr;
    case 0x017: return c->tocr;
    case 0x018: return size == 2 ? c->icr : (uint32_t)(c->icr >> 8);
    case 0x019: return c->icr & 0xFF;
    case 0x060: return size == 2 ? c->iprb : (uint32_t)(c->iprb >> 8);
    case 0x062: return c->vcra;
    case 0x064: return c->vcrb;
    case 0x066: return c->vcrc;
    case 0x068: return c->vcrd;
    case 0x0E0: return c->icr_intc;
    case 0x0E2: return c->ipra;
    case 0x0E4: return c->vcrwdt;
    case 0x100: case 0x120: return c->dvsr;
    case 0x104: case 0x124: return c->dvdnt;
    case 0x108: case 0x128: return c->dvcr;
    case 0x10C: case 0x12C: return c->vcrdiv;
    case 0x110: case 0x130: return c->dvdnth;
    case 0x114: case 0x134: return c->dvdntl;
    default: break;
    }
    if (size == 4) return (uint32_t)c->onchip[off] << 24 | c->onchip[off + 1] << 16 | c->onchip[off + 2] << 8 | c->onchip[off + 3];
    if (size == 2) return (uint32_t)(c->onchip[off] << 8 | c->onchip[off + 1]);
    return c->onchip[off];
}


/* On-chip DMAC (channels 0/1). Only auto-request mode is used by the game; the transfer is
 * done at once when the channel and DMAOR are enabled. */
static uint32_t oc32(sh2_t *c, uint32_t off)
{
    return (uint32_t)c->onchip[off] << 24 | c->onchip[off + 1] << 16 | c->onchip[off + 2] << 8 | c->onchip[off + 3];
}

static void oc32_set(sh2_t *c, uint32_t off, uint32_t v)
{
    c->onchip[off] = (uint8_t)(v >> 24); c->onchip[off + 1] = (uint8_t)(v >> 16);
    c->onchip[off + 2] = (uint8_t)(v >> 8); c->onchip[off + 3] = (uint8_t)v;
}


static void dmac_run(sh2_t *c)
{
    uint32_t dmaor = oc32(c, 0x1B0);
    if ((dmaor & 7) != 1) return;                       /* DME set, no NMIF/AE */
    for (int ch = 0; ch < 2; ch++) {
        uint32_t base = 0x180 + (uint32_t)ch * 0x10;
        uint32_t chcr = oc32(c, base + 0xC);
        if ((chcr & 3) != 1 || !(chcr & 0x200)) continue;   /* DE, !TE, auto request */
        uint32_t sar = oc32(c, base), dar = oc32(c, base + 4), tcr = oc32(c, base + 8) & 0xFFFFFF;
        if (!tcr) tcr = 0x1000000;
        int ts = (chcr >> 10) & 3;
        int unit = ts == 0 ? 1 : ts == 1 ? 2 : 4;
        int sm = (chcr >> 12) & 3, dm = (chcr >> 14) & 3;
        uint32_t n = ts == 3 ? tcr : tcr;               /* 16-byte units count longwords */
        for (uint32_t i = 0; i < n; i++) {
            uint32_t v = unit == 1 ? rd8(c, sar) : unit == 2 ? rd16(c, sar) : rd32(c, sar);
            if (unit == 1) wr8(c, dar, (uint8_t)v); else if (unit == 2) wr16(c, dar, (uint16_t)v); else wr32(c, dar, v);
            if (sm == 1) sar += (uint32_t)unit; else if (sm == 2) sar -= (uint32_t)unit;
            if (dm == 1) dar += (uint32_t)unit; else if (dm == 2) dar -= (uint32_t)unit;
        }
        c->cycles += (int64_t)n;
        oc32_set(c, base, sar); oc32_set(c, base + 4, dar); oc32_set(c, base + 8, 0);
        oc32_set(c, base + 0xC, chcr | 2);              /* TE */
        if (chcr & 4) c->dma_irq |= 1u << ch;
    }
}

void sh2_onchip_write(sh2_t *c, uint32_t a, uint32_t v, int size)
{
    uint32_t off = a & 0x1FF;
    switch (off) {
    case 0x010: c->tier = (uint8_t)v; return;
    case 0x011: c->ftcsr = (uint8_t)((c->ftcsr & v & 0xFE) | (v & 1)); return;   /* flags clear by writing 0 */
    case 0x012:
        frt_sync(c);
        if (size == 2) c->frc = (uint16_t)v; else c->frc = (uint16_t)((c->frc & 0xFF) | (v & 0xFF) << 8);
        c->frc_base_cycles = c->cycles;
        return;
    case 0x013: frt_sync(c); c->frc = (uint16_t)((c->frc & 0xFF00) | (v & 0xFF)); return;
    case 0x014:
        if (c->tocr & 0x10) c->ocrb = (uint16_t)((c->ocrb & 0xFF) | (v & 0xFF) << 8);
        else c->ocra = (uint16_t)((c->ocra & 0xFF) | (v & 0xFF) << 8);
        return;
    case 0x015:
        if (c->tocr & 0x10) c->ocrb = (uint16_t)((c->ocrb & 0xFF00) | (v & 0xFF));
        else c->ocra = (uint16_t)((c->ocra & 0xFF00) | (v & 0xFF));
        return;
    case 0x016: frt_sync(c); c->tcr = (uint8_t)v; return;
    case 0x017: c->tocr = (uint8_t)v; return;
    case 0x060: if (size == 2) c->iprb = (uint16_t)v; else c->iprb = (uint16_t)((c->iprb & 0xFF) | (v & 0xFF) << 8); return;
    case 0x062: c->vcra = (uint16_t)v; return;
    case 0x064: c->vcrb = (uint16_t)v; return;
    case 0x066: c->vcrc = (uint16_t)v; return;
    case 0x068: c->vcrd = (uint16_t)v; return;
    case 0x0E0: c->icr_intc = (uint16_t)v; return;
    case 0x0E2: c->ipra = (uint16_t)v; return;
    case 0x0E4: c->vcrwdt = (uint16_t)v; return;
    case 0x100: case 0x120: c->dvsr = v; return;
    case 0x104: case 0x124: c->dvdnt = v; divu_32(c); return;
    case 0x108: case 0x128: c->dvcr = v; return;
    case 0x10C: case 0x12C: c->vcrdiv = v; return;
    case 0x110: case 0x130: c->dvdnth = v; return;
    case 0x114: case 0x134: c->dvdntl = v; divu_64(c); return;
    default: break;
    }
    if (size == 4) {
        c->onchip[off] = (uint8_t)(v >> 24); c->onchip[off + 1] = (uint8_t)(v >> 16);
        c->onchip[off + 2] = (uint8_t)(v >> 8); c->onchip[off + 3] = (uint8_t)v;
    } else if (size == 2) {
        c->onchip[off] = (uint8_t)(v >> 8); c->onchip[off + 1] = (uint8_t)v;
    } else {
        c->onchip[off] = (uint8_t)v;
    }
    if (off >= 0x18C && off <= 0x18F && !(c->onchip[0x18F] & 2)) c->dma_irq &= ~1u;
    if (off >= 0x19C && off <= 0x19F && !(c->onchip[0x19F] & 2)) c->dma_irq &= ~2u;
    if ((off >= 0x18C && off <= 0x18F) || (off >= 0x19C && off <= 0x19F) || (off >= 0x1B0 && off <= 0x1B3)) dmac_run(c);
}

/* ------------------------------------------------------------- exceptions */

void sh2_exception(sh2_t *c, int vector, int level)
{
    R[15] -= 4; wr32(c, R[15], c->sr);
    R[15] -= 4; wr32(c, R[15], c->pc);
    if (level >= 0) c->sr = (c->sr & ~0xF0u) | (uint32_t)(level << 4);
    c->pc = rd32(c, c->vbr + (uint32_t)vector * 4);
    c->cycles += 13;
    c->sleeping = 0;
}

/* Pending on-chip interrupt (FRT input capture / compare) as level<<8|vector, or 0. */
static int onchip_pending(sh2_t *c)
{
    int lvl = (c->iprb >> 8) & 0xF;
    if (!lvl) return 0;
    if ((c->ftcsr & 0x80) && (c->tier & 0x80)) return lvl << 8 | ((c->vcrc >> 8) & 0x7F);
    if ((c->ftcsr & 0x08) && (c->tier & 0x08)) return lvl << 8 | (c->vcrc & 0x7F);
    if ((c->ftcsr & 0x02) && (c->tier & 0x02)) return lvl << 8 | ((c->vcrd >> 8) & 0x7F);
    return 0;
}

static int dmac_pending(sh2_t *c)
{
    int lvl = (c->ipra >> 8) & 0xF;
    if (!lvl || !c->dma_irq) return 0;
    int ch = (c->dma_irq & 1) ? 0 : 1;
    return lvl << 8 | (c->onchip[0x1A3 + ch * 8] & 0x7F);
}

static int check_interrupts(sh2_t *c)
{
    int imask = (int)((c->sr >> 4) & 0xF);
    int on = (c->tier & 0x8A) ? onchip_pending(c) : 0;
    int dm = dmac_pending(c);
    if ((dm >> 8) > (on >> 8)) on = dm;
    int on_lvl = on >> 8;
    if (c->irl > imask && c->irl >= on_lvl) {
        int lvl = c->irl;
        int vec = c->bus.irq_ack(c->bus.ctx, c, lvl);
        if (vec < 0) return 0;
        sh2_exception(c, vec, lvl);
        return 1;
    }
    if (on_lvl > imask) {
        sh2_exception(c, on & 0x7F, on_lvl);
        return 1;
    }
    return 0;
}

/* ------------------------------------------------------------ instructions */

static void exec(sh2_t *c, uint16_t op, uint32_t pc, int in_delay);

/* Branch with delay slot: run the slot instruction, then jump. */
static void delay_branch(sh2_t *c, uint32_t pc, uint32_t target)
{
    uint16_t slot = fetch(c, pc + 2);
    c->pc = target;              /* the slot may itself read pc only through its own address */
    exec(c, slot, pc + 2, 1);
    c->cycles += 1;
}

static void div1(sh2_t *c, int n, int m)
{
    uint32_t old_q = (c->sr & SH2_Q) ? 1 : 0, q, mm = (c->sr & SH2_M) ? 1 : 0;
    uint32_t tmp0, tmp1, rm = R[m];
    q = (R[n] >> 31) & 1;
    R[n] = (R[n] << 1) | (T_GET() ? 1 : 0);
    if (!old_q) {
        if (!mm) { tmp0 = R[n]; R[n] -= rm; tmp1 = R[n] > tmp0; q = q ? !tmp1 : tmp1; }
        else     { tmp0 = R[n]; R[n] += rm; tmp1 = R[n] < tmp0; q = q ? tmp1 : !tmp1; }
    } else {
        if (!mm) { tmp0 = R[n]; R[n] += rm; tmp1 = R[n] < tmp0; q = q ? !tmp1 : tmp1; }
        else     { tmp0 = R[n]; R[n] -= rm; tmp1 = R[n] > tmp0; q = q ? tmp1 : !tmp1; }
    }
    c->sr = (c->sr & ~SH2_Q) | (q ? SH2_Q : 0);
    T_SET(q == mm);
}

static void mac_l(sh2_t *c, int n, int m)
{
    int64_t a = (int32_t)rd32(c, R[n]); R[n] += 4;
    int64_t b = (int32_t)rd32(c, R[m]); R[m] += 4;
    int64_t acc = (int64_t)((uint64_t)c->mach << 32 | c->macl);
    int64_t res = acc + a * b;
    if (c->sr & SH2_S) {          /* 48-bit saturation */
        const int64_t mx = 0x00007FFFFFFFFFFFll, mn = -0x0000800000000000ll;
        if (res > mx) res = mx;
        if (res < mn) res = mn;
    }
    c->mach = (uint32_t)((uint64_t)res >> 32);
    c->macl = (uint32_t)res;
    c->cycles += 2;
}

static void mac_w(sh2_t *c, int n, int m)
{
    int32_t a = (int16_t)rd16(c, R[n]); R[n] += 2;
    int32_t b = (int16_t)rd16(c, R[m]); R[m] += 2;
    int64_t prod = (int64_t)a * b;
    if (c->sr & SH2_S) {          /* 32-bit saturating accumulate into MACL, MACH bit0 = overflow */
        int64_t res = (int64_t)(int32_t)c->macl + prod;
        if (res > INT32_MAX) { res = INT32_MAX; c->mach |= 1; }
        else if (res < INT32_MIN) { res = INT32_MIN; c->mach |= 1; }
        c->macl = (uint32_t)res;
    } else {
        int64_t acc = (int64_t)((uint64_t)c->mach << 32 | c->macl);
        int64_t res = acc + prod;
        c->mach = (uint32_t)((uint64_t)res >> 32);
        c->macl = (uint32_t)res;
    }
    c->cycles += 2;
}

static void illegal(sh2_t *c, uint16_t op, uint32_t pc, int in_delay)
{
    if (!c->illegal)
        fprintf(stderr, "%s: illegal opcode %04x at %08x%s\n", c->name, op, pc, in_delay ? " (delay slot)" : "");
    c->illegal = 1;
    c->pc = pc;
    sh2_exception(c, in_delay ? 6 : 4, -1);
}

static void exec(sh2_t *c, uint16_t op, uint32_t pc, int in_delay)
{
    const int n = (op >> 8) & 0xF, m = (op >> 4) & 0xF;
    uint32_t t;
    c->cycles += 1;

    switch (op >> 12) {
    case 0x0:
        switch (op & 0xF) {
        case 0x2:
            switch (m) {
            case 0: R[n] = c->sr; break;
            case 1: R[n] = c->gbr; break;
            case 2: R[n] = c->vbr; break;
            default: illegal(c, op, pc, in_delay); return;
            }
            break;
        case 0x3:
            if (in_delay) { illegal(c, op, pc, in_delay); return; }
            if (m == 0) { c->pr = pc + 4; delay_branch(c, pc, pc + 4 + R[n]); return; }     /* BSRF */
            if (m == 2) { delay_branch(c, pc, pc + 4 + R[n]); return; }                     /* BRAF */
            illegal(c, op, pc, in_delay); return;
        case 0x4: wr8(c, R[0] + R[n], (uint8_t)R[m]); break;
        case 0x5: wr16(c, R[0] + R[n], (uint16_t)R[m]); break;
        case 0x6: wr32(c, R[0] + R[n], R[m]); break;
        case 0x7: c->macl = R[n] * R[m]; c->cycles += 1; break;
        case 0x8:
            if (op == 0x0008) T_SET(0);
            else if (op == 0x0018) T_SET(1);
            else if (op == 0x0028) { c->mach = c->macl = 0; }
            else { illegal(c, op, pc, in_delay); return; }
            break;
        case 0x9:
            if (op == 0x0009) break;
            if (op == 0x0019) { c->sr &= ~(SH2_M | SH2_Q | SH2_T); break; }
            if (m == 2) { R[n] = T_GET() ? 1 : 0; break; }
            illegal(c, op, pc, in_delay); return;
        case 0xA:
            switch (m) {
            case 0: R[n] = c->mach; break;
            case 1: R[n] = c->macl; break;
            case 2: R[n] = c->pr; break;
            default: illegal(c, op, pc, in_delay); return;
            }
            break;
        case 0xB:
            if (op == 0x000B) { if (in_delay) { illegal(c, op, pc, 1); return; } delay_branch(c, pc, c->pr); return; }
            if (op == 0x001B) { c->sleeping = 1; c->pc = pc + 2; c->cycles += 2; return; }
            if (op == 0x002B) {
                if (in_delay) { illegal(c, op, pc, 1); return; }
                uint32_t npc = rd32(c, R[15]); R[15] += 4;
                c->sr = rd32(c, R[15]) & 0x3F3; R[15] += 4;
                c->cycles += 3;
                delay_branch(c, pc, npc);
                return;
            }
            illegal(c, op, pc, in_delay); return;
        case 0xC: R[n] = (uint32_t)(int8_t)rd8(c, R[0] + R[m]); break;
        case 0xD: R[n] = (uint32_t)(int16_t)rd16(c, R[0] + R[m]); break;
        case 0xE: R[n] = rd32(c, R[0] + R[m]); break;
        case 0xF: mac_l(c, n, m); break;
        default: illegal(c, op, pc, in_delay); return;
        }
        break;

    case 0x1: wr32(c, R[n] + (uint32_t)(op & 0xF) * 4, R[m]); break;

    case 0x2:
        switch (op & 0xF) {
        case 0x0: wr8(c, R[n], (uint8_t)R[m]); break;
        case 0x1: wr16(c, R[n], (uint16_t)R[m]); break;
        case 0x2: wr32(c, R[n], R[m]); break;
        case 0x4: wr8(c, R[n] - 1, (uint8_t)R[m]); R[n] -= 1; break;
        case 0x5: wr16(c, R[n] - 2, (uint16_t)R[m]); R[n] -= 2; break;
        case 0x6: wr32(c, R[n] - 4, R[m]); R[n] -= 4; break;
        case 0x7: {
            uint32_t q = R[n] >> 31, mm = R[m] >> 31;
            c->sr = (c->sr & ~(SH2_Q | SH2_M)) | (q ? SH2_Q : 0) | (mm ? SH2_M : 0);
            T_SET(q != mm);
            break;
        }
        case 0x8: T_SET((R[n] & R[m]) == 0); break;
        case 0x9: R[n] &= R[m]; break;
        case 0xA: R[n] ^= R[m]; break;
        case 0xB: R[n] |= R[m]; break;
        case 0xC:
            t = R[n] ^ R[m];
            T_SET(!(t & 0xFF000000u) || !(t & 0xFF0000u) || !(t & 0xFF00u) || !(t & 0xFFu));
            break;
        case 0xD: R[n] = (R[n] >> 16) | (R[m] << 16); break;
        case 0xE: c->macl = (uint32_t)(uint16_t)R[n] * (uint16_t)R[m]; break;
        case 0xF: c->macl = (uint32_t)((int32_t)(int16_t)R[n] * (int16_t)R[m]); break;
        default: illegal(c, op, pc, in_delay); return;
        }
        break;

    case 0x3:
        switch (op & 0xF) {
        case 0x0: T_SET(R[n] == R[m]); break;
        case 0x2: T_SET(R[n] >= R[m]); break;
        case 0x3: T_SET((int32_t)R[n] >= (int32_t)R[m]); break;
        case 0x4: div1(c, n, m); break;
        case 0x5: {
            uint64_t r = (uint64_t)R[n] * R[m];
            c->mach = (uint32_t)(r >> 32); c->macl = (uint32_t)r; c->cycles += 1;
            break;
        }
        case 0x6: T_SET(R[n] > R[m]); break;
        case 0x7: T_SET((int32_t)R[n] > (int32_t)R[m]); break;
        case 0x8: R[n] -= R[m]; break;
        case 0xA: {
            uint32_t tmp1 = R[n] - R[m], tmp0 = R[n];
            R[n] = tmp1 - (T_GET() ? 1 : 0);
            T_SET(tmp0 < tmp1 || tmp1 < R[n]);
            break;
        }
        case 0xB: {
            int32_t a = (int32_t)R[n], b = (int32_t)R[m];
            int32_t r = (int32_t)((uint32_t)a - (uint32_t)b);
            T_SET(((a ^ b) & (a ^ r)) < 0);
            R[n] = (uint32_t)r;
            break;
        }
        case 0xC: R[n] += R[m]; break;
        case 0xD: {
            int64_t r = (int64_t)(int32_t)R[n] * (int32_t)R[m];
            c->mach = (uint32_t)((uint64_t)r >> 32); c->macl = (uint32_t)r; c->cycles += 1;
            break;
        }
        case 0xE: {
            uint32_t tmp1 = R[n] + R[m], tmp0 = R[n];
            R[n] = tmp1 + (T_GET() ? 1 : 0);
            T_SET(tmp0 > tmp1 || tmp1 > R[n]);
            break;
        }
        case 0xF: {
            int32_t a = (int32_t)R[n], b = (int32_t)R[m];
            int32_t r = (int32_t)((uint32_t)a + (uint32_t)b);
            T_SET((~(a ^ b) & (a ^ r)) < 0);
            R[n] = (uint32_t)r;
            break;
        }
        default: illegal(c, op, pc, in_delay); return;
        }
        break;

    case 0x4:
        switch (op & 0xFF) {
        case 0x00: T_SET(R[n] >> 31); R[n] <<= 1; break;                              /* SHLL */
        case 0x01: T_SET(R[n] & 1); R[n] >>= 1; break;                                 /* SHLR */
        case 0x02: R[n] -= 4; wr32(c, R[n], c->mach); break;
        case 0x03: R[n] -= 4; wr32(c, R[n], c->sr); c->cycles += 1; break;
        case 0x04: T_SET(R[n] >> 31); R[n] = (R[n] << 1) | (R[n] >> 31); break;       /* ROTL */
        case 0x05: T_SET(R[n] & 1); R[n] = (R[n] >> 1) | (R[n] << 31); break;         /* ROTR */
        case 0x06: c->mach = rd32(c, R[n]); R[n] += 4; break;
        case 0x07: c->sr = rd32(c, R[n]) & 0x3F3; R[n] += 4; c->cycles += 2; break;
        case 0x08: R[n] <<= 2; break;
        case 0x09: R[n] >>= 2; break;
        case 0x0A: c->mach = R[n]; break;
        case 0x0B:
            if (in_delay) { illegal(c, op, pc, 1); return; }
            c->pr = pc + 4; delay_branch(c, pc, R[n]); return;                         /* JSR */
        case 0x0E: c->sr = R[n] & 0x3F3; break;
        case 0x10: R[n] -= 1; T_SET(R[n] == 0); break;                                 /* DT */
        case 0x11: T_SET((int32_t)R[n] >= 0); break;                                   /* CMP/PZ */
        case 0x12: R[n] -= 4; wr32(c, R[n], c->macl); break;
        case 0x13: R[n] -= 4; wr32(c, R[n], c->gbr); c->cycles += 1; break;
        case 0x15: T_SET((int32_t)R[n] > 0); break;                                    /* CMP/PL */
        case 0x16: c->macl = rd32(c, R[n]); R[n] += 4; break;
        case 0x17: c->gbr = rd32(c, R[n]); R[n] += 4; c->cycles += 2; break;
        case 0x18: R[n] <<= 8; break;
        case 0x19: R[n] >>= 8; break;
        case 0x1A: c->macl = R[n]; break;
        case 0x1B: {                                                                    /* TAS.B */
            uint8_t v = rd8(c, R[n]);
            T_SET(v == 0);
            wr8(c, R[n], v | 0x80);
            c->cycles += 3;
            break;
        }
        case 0x1E: c->gbr = R[n]; break;
        case 0x20: T_SET(R[n] >> 31); R[n] <<= 1; break;                              /* SHAL */
        case 0x21: T_SET(R[n] & 1); R[n] = (uint32_t)((int32_t)R[n] >> 1); break;     /* SHAR */
        case 0x22: R[n] -= 4; wr32(c, R[n], c->pr); break;
        case 0x23: R[n] -= 4; wr32(c, R[n], c->vbr); c->cycles += 1; break;
        case 0x24: { uint32_t tb = T_GET() ? 1 : 0; T_SET(R[n] >> 31); R[n] = (R[n] << 1) | tb; break; }     /* ROTCL */
        case 0x25: { uint32_t tb = T_GET() ? 1u << 31 : 0; T_SET(R[n] & 1); R[n] = (R[n] >> 1) | tb; break; } /* ROTCR */
        case 0x26: c->pr = rd32(c, R[n]); R[n] += 4; break;
        case 0x27: c->vbr = rd32(c, R[n]); R[n] += 4; c->cycles += 2; break;
        case 0x28: R[n] <<= 16; break;
        case 0x29: R[n] >>= 16; break;
        case 0x2A: c->pr = R[n]; break;
        case 0x2B:
            if (in_delay) { illegal(c, op, pc, 1); return; }
            delay_branch(c, pc, R[n]); return;                                         /* JMP */
        case 0x2E: c->vbr = R[n]; break;
        default:
            if ((op & 0xF) == 0xF) { mac_w(c, n, m); break; }
            illegal(c, op, pc, in_delay); return;
        }
        break;

    case 0x5: R[n] = rd32(c, R[m] + (uint32_t)(op & 0xF) * 4); break;

    case 0x6:
        switch (op & 0xF) {
        case 0x0: R[n] = (uint32_t)(int8_t)rd8(c, R[m]); break;
        case 0x1: R[n] = (uint32_t)(int16_t)rd16(c, R[m]); break;
        case 0x2: R[n] = rd32(c, R[m]); break;
        case 0x3: R[n] = R[m]; break;
        case 0x4: t = (uint32_t)(int8_t)rd8(c, R[m]); if (n != m) R[m] += 1; R[n] = t; break;
        case 0x5: t = (uint32_t)(int16_t)rd16(c, R[m]); if (n != m) R[m] += 2; R[n] = t; break;
        case 0x6: t = rd32(c, R[m]); if (n != m) R[m] += 4; R[n] = t; break;
        case 0x7: R[n] = ~R[m]; break;
        case 0x8: R[n] = (R[m] & 0xFFFF0000u) | ((R[m] & 0xFF) << 8) | ((R[m] >> 8) & 0xFF); break;
        case 0x9: R[n] = (R[m] >> 16) | (R[m] << 16); break;
        case 0xA: {
            uint32_t tmp = 0 - R[m];
            R[n] = tmp - (T_GET() ? 1 : 0);
            T_SET(0 < tmp || tmp < R[n]);
            break;
        }
        case 0xB: R[n] = 0 - R[m]; break;
        case 0xC: R[n] = R[m] & 0xFF; break;
        case 0xD: R[n] = R[m] & 0xFFFF; break;
        case 0xE: R[n] = (uint32_t)(int8_t)R[m]; break;
        case 0xF: R[n] = (uint32_t)(int16_t)R[m]; break;
        }
        break;

    case 0x7: R[n] += (uint32_t)(int8_t)(op & 0xFF); break;

    case 0x8: {
        const uint32_t d8 = op & 0xFF, d4 = op & 0xF;
        switch (n) {
        case 0x0: wr8(c, R[m] + d4, (uint8_t)R[0]); break;
        case 0x1: wr16(c, R[m] + d4 * 2, (uint16_t)R[0]); break;
        case 0x4: R[0] = (uint32_t)(int8_t)rd8(c, R[m] + d4); break;
        case 0x5: R[0] = (uint32_t)(int16_t)rd16(c, R[m] + d4 * 2); break;
        case 0x8: T_SET(R[0] == (uint32_t)(int8_t)d8); break;
        case 0x9: if (T_GET()) { c->pc = pc + 4 + (uint32_t)((int8_t)d8 * 2); c->cycles += 2; return; } break;  /* BT */
        case 0xB: if (!T_GET()) { c->pc = pc + 4 + (uint32_t)((int8_t)d8 * 2); c->cycles += 2; return; } break; /* BF */
        case 0xD:                                                                       /* BT/S */
            if (in_delay) { illegal(c, op, pc, 1); return; }
            if (T_GET()) { delay_branch(c, pc, pc + 4 + (uint32_t)((int8_t)d8 * 2)); return; }
            break;
        case 0xF:                                                                       /* BF/S */
            if (in_delay) { illegal(c, op, pc, 1); return; }
            if (!T_GET()) { delay_branch(c, pc, pc + 4 + (uint32_t)((int8_t)d8 * 2)); return; }
            break;
        default: illegal(c, op, pc, in_delay); return;
        }
        break;
    }

    case 0x9: R[n] = (uint32_t)(int16_t)rd16(c, pc + 4 + (uint32_t)(op & 0xFF) * 2); break;

    case 0xA: {                                                                         /* BRA */
        if (in_delay) { illegal(c, op, pc, 1); return; }
        int32_t d = (int32_t)((uint32_t)(op & 0xFFF) << 20) >> 19;
        delay_branch(c, pc, pc + 4 + (uint32_t)d);
        return;
    }
    case 0xB: {                                                                         /* BSR */
        if (in_delay) { illegal(c, op, pc, 1); return; }
        int32_t d = (int32_t)((uint32_t)(op & 0xFFF) << 20) >> 19;
        c->pr = pc + 4;
        delay_branch(c, pc, pc + 4 + (uint32_t)d);
        return;
    }

    case 0xC: {
        const uint32_t d = op & 0xFF;
        switch (n) {
        case 0x0: wr8(c, c->gbr + d, (uint8_t)R[0]); break;
        case 0x1: wr16(c, c->gbr + d * 2, (uint16_t)R[0]); break;
        case 0x2: wr32(c, c->gbr + d * 4, R[0]); break;
        case 0x3:                                                                       /* TRAPA */
            if (in_delay) { illegal(c, op, pc, 1); return; }
            c->pc = pc + 2;
            sh2_exception(c, (int)d, -1);
            c->cycles -= 5;
            return;
        case 0x4: R[0] = (uint32_t)(int8_t)rd8(c, c->gbr + d); break;
        case 0x5: R[0] = (uint32_t)(int16_t)rd16(c, c->gbr + d * 2); break;
        case 0x6: R[0] = rd32(c, c->gbr + d * 4); break;
        case 0x7: R[0] = ((pc + 4) & ~3u) + d * 4; break;                               /* MOVA */
        case 0x8: T_SET((R[0] & d) == 0); break;
        case 0x9: R[0] &= d; break;
        case 0xA: R[0] ^= d; break;
        case 0xB: R[0] |= d; break;
        case 0xC: T_SET((rd8(c, c->gbr + R[0]) & d) == 0); c->cycles += 2; break;
        case 0xD: wr8(c, c->gbr + R[0], (uint8_t)(rd8(c, c->gbr + R[0]) & d)); c->cycles += 2; break;
        case 0xE: wr8(c, c->gbr + R[0], (uint8_t)(rd8(c, c->gbr + R[0]) ^ d)); c->cycles += 2; break;
        case 0xF: wr8(c, c->gbr + R[0], (uint8_t)(rd8(c, c->gbr + R[0]) | d)); c->cycles += 2; break;
        }
        break;
    }

    case 0xD: R[n] = rd32(c, ((pc + 4) & ~3u) + (uint32_t)(op & 0xFF) * 4); break;
    case 0xE: R[n] = (uint32_t)(int8_t)(op & 0xFF); break;

    case 0xF:
        if ((op & 0xFF00) == 0xFF00 && !in_delay && c->bus.hle) {
            c->pc = pc;
            if (!c->bus.hle(c->bus.ctx, c, op & 0xFF))
                c->pc = c->pr;               /* HLE routine returns like a leaf function */
            return;
        }
        illegal(c, op, pc, in_delay);
        return;
    }
    if (!in_delay) c->pc = pc + 2;
}

void sh2_step(sh2_t *c)
{
    if (check_interrupts(c)) return;
    if (c->sleeping) { c->cycles += 1; return; }
    uint32_t pc = c->pc;
    uint16_t op = fetch(c, pc);
    c->last_pc = pc;
    if (c->trace) {
        char buf[64];
        sh2_disasm(pc, op, buf, sizeof buf);
        fprintf(stderr, "%s %08x: %04x %s\n", c->name, pc, op, buf);
    }
    exec(c, op, pc, 0);
}

void sh2_run(sh2_t *c, int64_t until)
{
    while (c->cycles < until) {
        if (c->sleeping) {
            if (!check_interrupts(c)) { c->cycles = until; return; }
            continue;
        }
        sh2_step(c);
    }
}

void sh2_init(sh2_t *c, const sh2_bus_t *bus, int is_slave)
{
    memset(c, 0, sizeof *c);
    c->bus = *bus;
    c->is_slave = is_slave;
    c->name = is_slave ? "SSH2" : "MSH2";
}

void sh2_reset(sh2_t *c)
{
    memset(c->r, 0, sizeof c->r);
    c->sr = 0xF0;
    c->vbr = 0;
    c->gbr = c->mach = c->macl = c->pr = 0;
    c->pc = rd32(c, 0);
    R[15] = rd32(c, 4);
    c->sleeping = 0;
    c->irl = 0;
    c->tcr = 0; c->tier = 1; c->ftcsr = 0; c->frc = 0; c->ocra = c->ocrb = 0xFFFF;
    c->frc_base_cycles = c->cycles;
    c->ipra = c->iprb = 0; c->vcra = c->vcrb = c->vcrc = c->vcrd = 0;
}

/* ------------------------------------------------------------- disassembly */

void sh2_disasm(uint32_t pc, uint16_t op, char *o, int sz)
{
    const int n = (op >> 8) & 0xF, m = (op >> 4) & 0xF;
    const int d8 = op & 0xFF, d4 = op & 0xF;
    const int32_t d12 = (int32_t)((uint32_t)(op & 0xFFF) << 20) >> 19;
    static const char *const f0[16] = { 0 };
    (void)f0;
    switch (op >> 12) {
    case 0x1: snprintf(o, sz, "mov.l r%d,@(%d,r%d)", m, d4 * 4, n); return;
    case 0x5: snprintf(o, sz, "mov.l @(%d,r%d),r%d", d4 * 4, m, n); return;
    case 0x7: snprintf(o, sz, "add #%d,r%d", (int8_t)d8, n); return;
    case 0x9: snprintf(o, sz, "mov.w @(%08x),r%d", pc + 4 + d8 * 2, n); return;
    case 0xA: snprintf(o, sz, "bra %08x", pc + 4 + d12); return;
    case 0xB: snprintf(o, sz, "bsr %08x", pc + 4 + d12); return;
    case 0xD: snprintf(o, sz, "mov.l @(%08x),r%d", ((pc + 4) & ~3u) + d8 * 4, n); return;
    case 0xE: snprintf(o, sz, "mov #%d,r%d", (int8_t)d8, n); return;
    case 0x8:
        switch (n) {
        case 0x9: snprintf(o, sz, "bt %08x", pc + 4 + (int8_t)d8 * 2); return;
        case 0xB: snprintf(o, sz, "bf %08x", pc + 4 + (int8_t)d8 * 2); return;
        case 0xD: snprintf(o, sz, "bt/s %08x", pc + 4 + (int8_t)d8 * 2); return;
        case 0xF: snprintf(o, sz, "bf/s %08x", pc + 4 + (int8_t)d8 * 2); return;
        case 0x8: snprintf(o, sz, "cmp/eq #%d,r0", (int8_t)d8); return;
        default: break;
        }
        break;
    case 0x4:
        if ((op & 0xFF) == 0x0B) { snprintf(o, sz, "jsr @r%d", n); return; }
        if ((op & 0xFF) == 0x2B) { snprintf(o, sz, "jmp @r%d", n); return; }
        break;
    case 0x0:
        if (op == 0x000B) { snprintf(o, sz, "rts"); return; }
        if (op == 0x002B) { snprintf(o, sz, "rte"); return; }
        if (op == 0x0009) { snprintf(o, sz, "nop"); return; }
        break;
    default: break;
    }
    snprintf(o, sz, ".word 0x%04x (n=%d m=%d)", op, n, m);
}

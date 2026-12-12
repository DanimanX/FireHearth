/* FireHearth recomp: SCSP control side and the sound 68000.
 *
 * The 68000 (Musashi) runs the game's own driver (SDDRVS.BIN) from sound RAM. Here the SCSP
 * is modelled as far as the driver and the main CPU need it to make progress: register file,
 * timers A/B/C, the 68K and main-CPU interrupt controllers and the sample-interval tick.
 * Slot synthesis and the DSP come with the audio phase. */
#include "saturn.h"
#include "m68k.h"

#include <string.h>

static saturn_t *g_sat;         /* Musashi uses global callbacks; there is one machine */

#define SR(off) (s->scsp.regs[((off) & 0xFFF) >> 1])

enum { R_TIMA = 0x418, R_TIMB = 0x41A, R_TIMC = 0x41C, R_SCIEB = 0x41E, R_SCIPD = 0x420, R_SCIRE = 0x422,
       R_SCILV0 = 0x424, R_SCILV1 = 0x426, R_SCILV2 = 0x428, R_MCIEB = 0x42A, R_MCIPD = 0x42C, R_MCIRE = 0x42E };

static void key_on_off(saturn_t *s);

static void update_68k_irq(saturn_t *s)
{
    scsp_t *p = &s->scsp;
    uint16_t pend = p->scipd & p->scieb;
    int level = 0;
    for (int b = 10; b >= 0; b--) {
        if (!(pend >> b & 1)) continue;
        int bb = b > 7 ? 7 : b;                         /* bits 8-10 share the bit-7 level */
        int l = ((p->scilv[0] >> bb) & 1) | ((p->scilv[1] >> bb) & 1) << 1 | ((p->scilv[2] >> bb) & 1) << 2;
        if (l > level) level = l;
    }
    if (p->m68k_on) m68k_set_irq((unsigned)level);
}

static void update_main_irq(saturn_t *s)
{
    scsp_t *p = &s->scsp;
    if (p->mcipd & p->mcieb) scu_raise(s, SCU_SOUND);
}

static void raise_sound(saturn_t *s, int bit)
{
    s->scsp.scipd |= (uint16_t)(1u << bit);
    s->scsp.mcipd |= (uint16_t)(1u << bit);
    update_68k_irq(s);
    if (s->scsp.mcieb >> bit & 1) update_main_irq(s);
}

void scsp_reset(saturn_t *s)
{
    scsp_t *p = &s->scsp;
    memset(p, 0, sizeof *p);
    g_sat = s;
    m68k_init();
    m68k_set_cpu_type(M68K_CPU_TYPE_68000);
}

void scsp_set_68k(saturn_t *s, int on)
{
    scsp_t *p = &s->scsp;
    if (on && !p->m68k_on) {
        p->m68k_on = 1;
        m68k_pulse_reset();
    } else if (!on) {
        p->m68k_on = 0;
    }
}

uint16_t scsp_reg_read(saturn_t *s, uint32_t off)
{
    scsp_t *p = &s->scsp;
    off &= 0xFFE;
    switch (off) {
    case R_SCIEB: return p->scieb;
    case R_SCIPD: return p->scipd;
    case R_SCILV0: return p->scilv[0];
    case R_SCILV1: return p->scilv[1];
    case R_SCILV2: return p->scilv[2];
    case R_MCIEB: return p->mcieb;
    case R_MCIPD: return p->mcipd;
    case R_TIMA: return (uint16_t)((SR(R_TIMA) & 0x700) | (p->timer_count[0] & 0xFF));
    case R_TIMB: return (uint16_t)((SR(R_TIMB) & 0x700) | (p->timer_count[1] & 0xFF));
    case R_TIMC: return (uint16_t)((SR(R_TIMC) & 0x700) | (p->timer_count[2] & 0xFF));
    case 0x408: {                                       /* slot monitor: MSLC, CA, SGC/EG */
        int n = SR(0x408) >> 11;
        uint16_t v = SR(0x408) & 0xF800;
        if (p->slot[n].playing) v |= (uint16_t)(((p->slot[n].pos >> 28) & 0xF) << 7);
        else v |= 0x7F;                                 /* release, silent */
        return v;
    }
    default: return SR(off);
    }
}

void scsp_reg_write(saturn_t *s, uint32_t off, uint16_t v, uint16_t mask)
{
    scsp_t *p = &s->scsp;
    off &= 0xFFE;
    uint16_t old = SR(off);
    uint16_t nv = (uint16_t)((old & ~mask) | (v & mask));
    SR(off) = nv;
    if (off < 0x400 && (off & 0x1F) == 0 && (nv & 0x1000)) {    /* KYONEX */
        SR(off) = nv & (uint16_t)~0x1000;
        key_on_off(s);
        return;
    }
    switch (off) {
    case R_TIMA: p->timer_count[0] = nv & 0xFF; break;
    case R_TIMB: p->timer_count[1] = nv & 0xFF; break;
    case R_TIMC: p->timer_count[2] = nv & 0xFF; break;
    case R_SCIEB: p->scieb = nv & 0x7FF; update_68k_irq(s); break;
    case R_SCIPD:
        if (v & mask & 0x20) { p->scipd |= 0x20; update_68k_irq(s); }       /* CPU-requested interrupt */
        break;
    case R_SCIRE: p->scipd &= (uint16_t)~(v & mask); update_68k_irq(s); break;
    case R_SCILV0: p->scilv[0] = nv; update_68k_irq(s); break;
    case R_SCILV1: p->scilv[1] = nv; update_68k_irq(s); break;
    case R_SCILV2: p->scilv[2] = nv; update_68k_irq(s); break;
    case R_MCIEB: p->mcieb = nv & 0x7FF; update_main_irq(s); break;
    case R_MCIPD:
        if (v & mask & 0x20) { p->mcipd |= 0x20; update_main_irq(s); }
        break;
    case R_MCIRE: p->mcipd &= (uint16_t)~(v & mask); break;
    default: break;
    }
}

/* ----------------------------------------------------------- slots
 * Only the playback address is tracked for now: the sound driver reads it back through the
 * monitor register (MSLC/CA) to pace streamed PCM. */

static void key_on_off(saturn_t *s)
{
    for (int n = 0; n < 32; n++) {
        uint16_t r0 = SR(n * 0x20);
        int kb = (r0 >> 11) & 1;
        if (kb && !s->scsp.slot[n].playing) { s->scsp.slot[n].playing = 1; s->scsp.slot[n].pos = 0; }
        else if (!kb) s->scsp.slot[n].playing = 0;
    }
}

static void slots_tick(saturn_t *s)
{
    for (int n = 0; n < 32; n++) {
        if (!s->scsp.slot[n].playing) continue;
        uint16_t r0 = SR(n * 0x20), lsa = SR(n * 0x20 + 4), lea = SR(n * 0x20 + 6), pitch = SR(n * 0x20 + 0x10);
        int oct = (pitch >> 11) & 0xF;
        if (oct & 8) oct -= 16;
        uint32_t step = (uint32_t)(1024 + (pitch & 0x3FF)) << 6;          /* 16.16 at octave 0 */
        step = oct >= 0 ? step << oct : step >> -oct;
        uint32_t pos = s->scsp.slot[n].pos + step;
        if ((pos >> 16) > lea) {
            int lpctl = (r0 >> 5) & 3;
            if (lpctl == 0) { s->scsp.slot[n].playing = 0; pos = (uint32_t)lea << 16; }
            else pos = ((uint32_t)lsa << 16) + (pos - ((uint32_t)(lea + 1) << 16)) % (((uint32_t)(lea - lsa + 1)) << 16 ? ((uint32_t)(lea - lsa + 1)) << 16 : 1u);
        }
        s->scsp.slot[n].pos = pos;
    }
}

/* One scanline: 44100/15734 samples; timers count samples divided by their prescaler. */
void scsp_run_line(saturn_t *s)
{
    scsp_t *p = &s->scsp;
    static int frac;
    frac += 44100;
    int samples = frac / 15734;
    frac %= 15734;
    for (int n = 0; n < samples; n++) {
        slots_tick(s);
        for (int t = 0; t < 3; t++) {
            int presc = (SR(R_TIMA + t * 2) >> 8) & 7;
            if (++p->timer_sub[t] >= (1 << presc)) {
                p->timer_sub[t] = 0;
                if (++p->timer_count[t] > 0xFF) {
                    p->timer_count[t] = 0;
                    raise_sound(s, 6 + t);
                }
            }
        }
        if (p->scieb & 0x400) { p->scipd |= 0x400; update_68k_irq(s); }
    }
    if (p->m68k_on) {
        p->m68k_cycles += 717;                          /* 11.2896 MHz / 15734 lines */
        int run = (int)p->m68k_cycles;
        int done = m68k_execute(run);
        p->m68k_cycles -= done;
    }
}

/* ----------------------------------------------------------- 68K bus */

static unsigned rd(unsigned a, int size)
{
    saturn_t *s = g_sat;
    a &= 0xFFFFFF;
    if (a < 0x100000) {
        a &= 0x7FFFF;
        const uint8_t *m = s->scsp.ram;
        if (size == 1) return m[a];
        if (size == 2) return (unsigned)(m[a] << 8 | m[(a + 1) & 0x7FFFF]);
        return (unsigned)m[a] << 24 | m[(a + 1) & 0x7FFFF] << 16 | m[(a + 2) & 0x7FFFF] << 8 | m[(a + 3) & 0x7FFFF];
    }
    if (a < 0x100EE4) {
        uint32_t off = a & 0xFFF;
        if (size == 1) { uint16_t w = scsp_reg_read(s, off & ~1u); return (off & 1) ? (w & 0xFF) : (w >> 8); }
        if (size == 2) return scsp_reg_read(s, off);
        return (unsigned)scsp_reg_read(s, off) << 16 | scsp_reg_read(s, off + 2);
    }
    return 0;
}

static void wr(unsigned a, unsigned v, int size)
{
    saturn_t *s = g_sat;
    a &= 0xFFFFFF;
    if (a < 0x100000) {
        a &= 0x7FFFF;
        uint8_t *m = s->scsp.ram;
        if (size == 1) m[a] = (uint8_t)v;
        else if (size == 2) { m[a] = (uint8_t)(v >> 8); m[(a + 1) & 0x7FFFF] = (uint8_t)v; }
        else { m[a] = (uint8_t)(v >> 24); m[(a + 1) & 0x7FFFF] = (uint8_t)(v >> 16); m[(a + 2) & 0x7FFFF] = (uint8_t)(v >> 8); m[(a + 3) & 0x7FFFF] = (uint8_t)v; }
        return;
    }
    if (a < 0x100EE4) {
        uint32_t off = a & 0xFFF;
        if (size == 1) scsp_reg_write(s, off & ~1u, (off & 1) ? (uint16_t)(v & 0xFF) : (uint16_t)(v << 8), (off & 1) ? 0x00FF : 0xFF00);
        else if (size == 2) scsp_reg_write(s, off, (uint16_t)v, 0xFFFF);
        else { scsp_reg_write(s, off, (uint16_t)(v >> 16), 0xFFFF); scsp_reg_write(s, off + 2, (uint16_t)v, 0xFFFF); }
    }
}

unsigned int m68k_read_memory_8(unsigned int a) { return rd(a, 1); }
unsigned int m68k_read_memory_16(unsigned int a) { return rd(a, 2); }
unsigned int m68k_read_memory_32(unsigned int a) { return rd(a, 4); }
void m68k_write_memory_8(unsigned int a, unsigned int v) { wr(a, v, 1); }
void m68k_write_memory_16(unsigned int a, unsigned int v) { wr(a, v, 2); }
void m68k_write_memory_32(unsigned int a, unsigned int v) { wr(a, v, 4); }
unsigned int m68k_read_disassembler_8(unsigned int a) { return rd(a, 1); }
unsigned int m68k_read_disassembler_16(unsigned int a) { return rd(a, 2); }
unsigned int m68k_read_disassembler_32(unsigned int a) { return rd(a, 4); }

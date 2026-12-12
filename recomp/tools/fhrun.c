/* fhrun: run the Saturn machine headless (debugging and CI).
 *   fhrun disc.cue [--frames N] [--snap-every K] [--snap F] [--out DIR] [--press FROM-TO:BTN]
 *                  [--trace-from F] [--verbose N] [--dump-hwram F]
 *                  [--native | --verify] [--profile FILE] [--bios saturn_bios.bin]
 * --native runs the recompiled blocks; --verify also checks each one against the interpreter.
 * --profile writes the block entries of the boot program seen while interpreting (seeds for
 * tools/sh2recomp.py).
 * Buttons: up down left right start a b c x y z l r (frames are 0-based). */
#include "saturn.h"
#include "disc.h"
#include "m68k.h"
#include "native.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void write_ppm(const char *path, const uint32_t *px, int w, int h)
{
    FILE *f = fopen(path, "wb");
    if (!f) return;
    fprintf(f, "P6\n%d %d\n255\n", w, h);
    for (int i = 0; i < w * h; i++) {
        uint8_t rgb[3] = { (uint8_t)(px[i] >> 16), (uint8_t)(px[i] >> 8), (uint8_t)px[i] };
        fwrite(rgb, 1, 3, f);
    }
    fclose(f);
}

static uint16_t btn_bit(const char *n)
{
    /* standard pad word: byte1 R L D U St A C B, byte2 R X Y Z L 1 1 1 */
    static const struct { const char *n; uint16_t bit; } t[] = {
        {"right", 0x8000}, {"left", 0x4000}, {"down", 0x2000}, {"up", 0x1000}, {"start", 0x0800},
        {"a", 0x0400}, {"c", 0x0200}, {"b", 0x0100}, {"r", 0x0080}, {"x", 0x0040}, {"y", 0x0020},
        {"z", 0x0010}, {"l", 0x0008}};
    for (size_t i = 0; i < sizeof t / sizeof t[0]; i++) if (!strcmp(n, t[i].n)) return t[i].bit;
    return 0;
}

int main(int argc, char **argv)
{
    const char *disc_path = NULL, *out = ".";
    int frames = 600, snap_every = 0, trace_from = -1, verbose = 0, native = NATIVE_OFF;
    const char *profile = NULL, *bios = NULL;
    int snaps[64], nsnaps = 0, dumps[64], ndumps = 0;
    struct { int from, to; uint16_t bit; } press[64];
    int npress = 0;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--frames") && i + 1 < argc) frames = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--snap-every") && i + 1 < argc) snap_every = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--snap") && i + 1 < argc && nsnaps < 64) snaps[nsnaps++] = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--dump-hwram") && i + 1 < argc && ndumps < 64) dumps[ndumps++] = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--out") && i + 1 < argc) out = argv[++i];
        else if (!strcmp(argv[i], "--trace-from") && i + 1 < argc) trace_from = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--verbose") && i + 1 < argc) verbose = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--native")) native = NATIVE_ON;
        else if (!strcmp(argv[i], "--verify")) native = NATIVE_VERIFY;
        else if (!strcmp(argv[i], "--profile") && i + 1 < argc) profile = argv[++i];
        else if (!strcmp(argv[i], "--bios") && i + 1 < argc) bios = argv[++i];
        else if (!strcmp(argv[i], "--press") && i + 1 < argc && npress < 64) {
            char btn[16];
            if (sscanf(argv[++i], "%d-%d:%15s", &press[npress].from, &press[npress].to, btn) == 3) {
                press[npress].bit = btn_bit(btn);
                npress++;
            }
        } else if (argv[i][0] != '-') disc_path = argv[i];
    }
    if (!disc_path) { fprintf(stderr, "usage: fhrun disc.cue [options]\n"); return 2; }
    static disc_t disc;
    char err[256];
    if (disc_open(&disc, disc_path, err, sizeof err)) { fprintf(stderr, "%s\n", err); return 1; }
    saturn_t *s = saturn_create_ex(&disc, NULL, bios, err, sizeof err);
    if (!s) { fprintf(stderr, "%s\n", err); return 1; }
    s->verbose = verbose;
    if (native != NATIVE_OFF && native_attach(s, native, err, sizeof err)) { fprintf(stderr, "%s\n", err); return 1; }
    if (profile) {
        s->msh2.entry_base = s->boot_addr;
        s->msh2.entry_len = s->boot_size;
        s->msh2.entry_map = calloc(s->boot_size / 2 + 1, 1);
    }
    for (int f = 0; f < frames && !s->quit; f++) {
        uint16_t pad = 0xFFFF;
        for (int k = 0; k < npress; k++) if (f >= press[k].from && f <= press[k].to) pad &= (uint16_t)~press[k].bit;
        saturn_set_pad(s, 0, pad);
        if (f == trace_from) s->msh2.trace = verbose > 3 ? 2 : 1;
        saturn_run_frame(s);
        int snap = snap_every && (f % snap_every) == 0;
        for (int k = 0; k < nsnaps; k++) if (snaps[k] == f) snap = 1;
        if (snap) {
            char p[1200];
            snprintf(p, sizeof p, "%s/f%05d.ppm", out, f);
            write_ppm(p, s->vdp2.frame, s->vdp2.frame_w, s->vdp2.frame_h);
        }
        for (int k = 0; k < ndumps; k++) if (dumps[k] == f) {
            char p[1200];
            snprintf(p, sizeof p, "%s/hwram%05d.bin", out, f);
            FILE *fp = fopen(p, "wb");
            if (fp) { fwrite(s->wram_hi, 1, 0x100000, fp); fclose(fp); }
        }
        if (verbose && (f % 60) == 0)
            fprintf(stderr, "frame %d pc=%08x sr=%03x tvmd=%04x bgon=%04x ims=%04x cd=%02x/%u unm=%llu/%llu 68k=%d/%06x\n",
                    f, s->msh2.pc, s->msh2.sr, s->vdp2.regs[0], s->vdp2.regs[0x10], s->scu.ims,
                    s->cdb.status, s->cdb.fad, (unsigned long long)s->unmapped_reads, (unsigned long long)s->unmapped_writes, s->scsp.m68k_on, m68k_get_reg(NULL, M68K_REG_PC));
    }
    fprintf(stderr, "done: %lld frames, pc=%08x pr=%08x r15=%08x\n", (long long)s->frame_count, s->msh2.pc, s->msh2.pr, s->msh2.r[15]);
    if (verbose) {
        fprintf(stderr, "regs:");
        for (int i = 0; i < 16; i++) fprintf(stderr, " r%d=%08x", i, s->msh2.r[i]);
        fprintf(stderr, "\nstack code pointers:");
        for (uint32_t a = s->msh2.r[15]; a < s->msh2.r[15] + 0x200; a += 4) {
            uint32_t w = sat_rd32(s, a);
            if (w >= 0x06004000u && w < 0x060C0000u && !(w & 1)) fprintf(stderr, " [%x]=%08x", a - s->msh2.r[15], w);
        }
        fprintf(stderr, "\n");
    }
    if (native != NATIVE_OFF) {
        const native_stats_t *st = native_stats();
        fprintf(stderr, "native: %llu blocks (%llu instructions, %.2f%% of all), %llu stale", (unsigned long long)st->blocks,
                (unsigned long long)st->insns, 100.0 * (double)st->insns / (double)(st->insns + s->msh2.interp_insns + 1),
                (unsigned long long)st->stale);
        if (native == NATIVE_VERIFY)
            fprintf(stderr, "; verified %llu, unverifiable (MMIO) %llu, divergent %llu", (unsigned long long)st->verified,
                    (unsigned long long)st->unverified_io, (unsigned long long)st->divergent);
        fprintf(stderr, "\n");
    }
    if (profile) {
        FILE *f = fopen(profile, "a");
        int n = 0;
        if (f) {
            for (uint32_t k = 0; k < s->boot_size / 2; k++)
                if (s->msh2.entry_map[k]) { fprintf(f, "%08x\n", s->boot_addr + k * 2); n++; }
            fclose(f);
        }
        fprintf(stderr, "profile: %d block entries appended to %s\n", n, profile);
        free(s->msh2.entry_map);
    }
    int rc = (native == NATIVE_VERIFY && native_stats()->divergent) ? 3 : 0;
    saturn_destroy(s);
    disc_close(&disc);
    return rc;
}

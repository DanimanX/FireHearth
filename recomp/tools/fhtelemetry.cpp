// fhtelemetry: what the bezel reads from work RAM, for RAM dumps of fhrun --dump-hwram.
//   fhtelemetry hwram05201.bin [hwram05202.bin ...]
// The files are fed in order to the app's own TelemetryReader (src/host/telemetry.h), so a
// cast shows up as it would on the bezel. One line per file:
//   FILE valid active hp=a/A,b/B,c/C mp=... spells=n,n,n sel=s,s,s casting=k spell=s
#include "telemetry.h"
#include <cstdio>
#include <cstring>
#include <vector>

int main(int argc, char** argv) {
    if (argc < 2) { std::fprintf(stderr, "usage: fhtelemetry hwram.bin...\n"); return 2; }
    TelemetryReader reader;
    GameTelemetry t;
    std::vector<uint8_t> ram(1 << 20);
    for (int i = 1; i < argc; i++) {
        FILE* f = std::fopen(argv[i], "rb");
        if (!f || std::fread(ram.data(), 1, ram.size(), f) != ram.size()) {
            std::fprintf(stderr, "cannot read 1 MB from %s\n", argv[i]);
            if (f) std::fclose(f);
            return 1;
        }
        std::fclose(f);
        reader.update(ram.data(), t);
        std::printf("%s valid=%d active=%d hp=%d/%d,%d/%d,%d/%d mp=%d/%d,%d/%d,%d/%d spells=%d,%d,%d sel=%d,%d,%d "
                    "casting=%d spell=%d\n",
                    argv[i], t.valid, t.active, t.hp[0], t.hp_max[0], t.hp[1], t.hp_max[1], t.hp[2], t.hp_max[2],
                    t.mp[0], t.mp_max[0], t.mp[1], t.mp_max[1], t.mp[2], t.mp_max[2], t.spells[0], t.spells[1],
                    t.spells[2], t.spell_sel[0], t.spell_sel[1], t.spell_sel[2], t.casting, t.cast_spell);
    }
    return 0;
}

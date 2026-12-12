#pragma once
#include <cstdint>

// Game state the bezel reacts to. Filled from Saturn work RAM once the party addresses are
// mapped (found by diffing work RAM in tools/libretro_run.py captures, as done for the pad).
// While `valid` is false the bezel only plays its idle animation: nothing here is guessed.
struct GameTelemetry {
    bool valid = false;
    bool in_battle = false;
    int hp[3] = {0, 0, 0};          // Hikaru, Umi, Fuu
    int hp_max[3] = {0, 0, 0};
    int mp[3] = {0, 0, 0};
    int mp_max[3] = {0, 0, 0};
    int casting = -1;               // knight casting a spell right now, -1 = none

    float hp_frac(int k) const {
        if (!valid || hp_max[k] <= 0) return 1.0f;
        float f = (float)hp[k] / (float)hp_max[k];
        return f < 0 ? 0 : (f > 1 ? 1 : f);
    }
};

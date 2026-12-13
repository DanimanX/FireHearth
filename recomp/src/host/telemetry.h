#pragma once
#include <cstdint>

// Game state the bezel reacts to, read from Saturn work RAM every frame.
//
// The party table (found with the decomp, src/core/tu/tu_0601cf08.c and tu_0601d082.c, and
// checked by poking the bytes in a save state and watching the game's own HP/MP gauges):
//   0x060BFC4A + 10 * k, k = 0 Hikaru, 1 Umi, 2 Fuu; signed bytes:
//     +1 HP max, +2 HP (the game clamps it to 0..max), +3 MP max, +4 MP (clamped likewise)
//   0x060BFC30  knight being played (index above)
// A spell costs MP, so a knight's MP going down is taken as that knight casting.
struct GameTelemetry {
    bool valid = false;
    bool in_battle = false;
    int hp[3] = {0, 0, 0};          // Hikaru, Umi, Fuu
    int hp_max[3] = {0, 0, 0};
    int mp[3] = {0, 0, 0};
    int mp_max[3] = {0, 0, 0};
    int active = -1;                // knight being played, -1 = unknown
    int casting = -1;               // knight casting a spell right now, -1 = none
    int cast_spell = -1;            // the spell she cast (0..2), -1 = unknown
    int spells[3] = {0, 0, 0};      // spells learned per knight (0..3)
    int spell_sel[3] = {0, 0, 0};   // spell selected per knight (0..2)
    int spell_cost[3][3] = {};      // MP cost per knight and spell

    static float frac(int v, int max) {
        if (max <= 0) return 1.0f;
        const float f = (float)v / (float)max;
        return f < 0 ? 0 : (f > 1 ? 1 : f);
    }
    float hp_frac(int k) const { return valid ? frac(hp[k], hp_max[k]) : 1.0f; }
    float mp_frac(int k) const { return valid ? frac(mp[k], mp_max[k]) : 1.0f; }
};

// Fills GameTelemetry from the 1 MB of high work RAM (0x06000000, big-endian bytes).
class TelemetryReader {
public:
    static constexpr uint32_t kParty = 0x0BFC4A, kActive = 0x0BFC30, kSpellCost = 0x05DA88;
    static constexpr int kCastFrames = 75;  // how long a cast lights the bezel (60 fps)

    void update(const uint8_t* wram_hi, GameTelemetry& t) {
        GameTelemetry n;
        bool sane = true;
        for (int k = 0; k < 3; k++) {
            const uint8_t* r = wram_hi + kParty + 10 * k;
            n.hp_max[k] = (int8_t)r[1];
            n.hp[k] = (int8_t)r[2];
            n.mp_max[k] = (int8_t)r[3];
            n.mp[k] = (int8_t)r[4];
            n.spells[k] = (int8_t)r[6];
            n.spell_sel[k] = (int8_t)r[7];
            for (int s = 0; s < 3; s++) n.spell_cost[k][s] = (int8_t)wram_hi[kSpellCost + 9 * k + 3 * s];
            if (n.spells[k] < 0 || n.spells[k] > 3 || n.spell_sel[k] < 0 || n.spell_sel[k] > 2) sane = false;
            if (n.hp_max[k] <= 0 || n.hp[k] < 0 || n.hp[k] > n.hp_max[k] ||
                n.mp_max[k] < 0 || n.mp[k] < 0 || n.mp[k] > n.mp_max[k]) sane = false;
        }
        // Before New Game / a loaded save the table is all zeros: nothing to show.
        n.valid = sane;
        const int a = (int8_t)wram_hi[kActive];
        n.active = (a >= 0 && a < 3) ? a : -1;
        if (n.valid && was_valid_) {
            for (int k = 0; k < 3; k++)
                if (n.mp[k] < prev_mp_[k] && n.mp_max[k] == prev_mp_max_[k]) {
                    cast_knight_ = k;
                    cast_left_ = kCastFrames;
                    // the selected spell, if what was spent is its cost (the game takes exactly that)
                    const int s = n.spell_sel[k];
                    cast_spell_ = prev_mp_[k] - n.mp[k] == n.spell_cost[k][s] ? s : -1;
                }
        }
        if (cast_left_ > 0) cast_left_--;
        n.casting = (n.valid && cast_left_ > 0) ? cast_knight_ : -1;
        n.cast_spell = n.casting >= 0 ? cast_spell_ : -1;
        for (int k = 0; k < 3; k++) { prev_mp_[k] = n.mp[k]; prev_mp_max_[k] = n.mp_max[k]; }
        was_valid_ = n.valid;
        t = n;
    }
    void reset() { was_valid_ = false; cast_left_ = 0; }

private:
    bool was_valid_ = false;
    int prev_mp_[3] = {0, 0, 0}, prev_mp_max_[3] = {0, 0, 0};
    int cast_knight_ = -1, cast_left_ = 0, cast_spell_ = -1;
};

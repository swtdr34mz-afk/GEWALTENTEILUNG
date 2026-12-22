/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (GEWALTENTEILUNG) */
/* GEWALTENTEILUNG: three bands (split at 160 Hz and 2.8 kHz, 24 dB per octave, adding up to the input again), each
 * pressed from both sides: loud parts down, quiet parts up. LOW, MID and HIGH say how much each band gets of it, DEPTH how
 * much altogether - by the gain, not by mixing in the dry signal, so nothing is ever cancelled. */
#include "FxCore.h"
using namespace fx;

enum { LOW, MID, HIGH, DOWN, UP, TIME, DEPTH, OUTPUT };
const Spec &fxSpec()
{
    static const Spec s{
        "GEWALTENTEILUNG", "GEWALTENTEILUNG", "gewaltenteilung", "MULTIBAND COMPRESSOR", 0xffffa726u, 7, Lay::L1,
        {{"low", "Low", 0, 1, 0.5f}, {"mid", "Mid", 0, 1, 0.5f}, {"high", "High", 0, 1, 0.5f},
         {"down", "Down", 0, 1, 0.6f}, {"up", "Up", 0, 1, 0.4f},
         {"time", "Time", 0.25f, 4, 1, Unit::Plain, 1},
         {"depth", "Depth", 0, 1, 0.6f},
         {"output", "Output", -12, 12, 0, Unit::Db}},
        -1, "", {LOW, MID, HIGH, TIME, DEPTH}, {LOW, MID, HIGH, DOWN, UP, TIME, DEPTH, OUTPUT},
        {{"INIT", {}},
         {"MIX TIDY", {{LOW, 0.5f}, {MID, 0.35f}, {HIGH, 0.4f}, {DOWN, 0.6f}, {UP, 0.15f}, {TIME, 1.6f}, {DEPTH, 0.5f}}},
         {"MODERN BASS", {{LOW, 0.35f}, {MID, 0.85f}, {HIGH, 0.8f}, {DOWN, 0.7f}, {UP, 0.7f}, {DEPTH, 0.75f}}},
         {"EVERYTHING FORWARD", {{LOW, 0.8f}, {MID, 0.9f}, {HIGH, 1}, {DOWN, 0.9f}, {UP, 0.9f}, {TIME, 0.6f}, {DEPTH, 1}, {OUTPUT, -2}}}}};
    return s;
}
namespace
{
struct Three : Engine {
    double sr = 48000;
    Split a[2], b[2], turn[2];
    float env[3] = {}, gain[3] = {}; float msk = 0;
    Smooth sOut;
    void prepare(double r, int) override { sr = r; for (int c = 0; c < 2; c++) { a[c].set(160, sr); b[c].set(2800, sr); turn[c].set(2800, sr); } msk = 0; sOut.prepare(sr); reset(); }
    void reset() override { for (int c = 0; c < 2; c++) { a[c].reset(); b[c].reset(); turn[c].reset(); } for (int k = 0; k < 3; k++) env[k] = gain[k] = 0; sOut.first = true; }
    void process(float *L, float *R, int n, const float *p, const Host &) override
    {
        static const float at[] = {30, 12, 5}, re[] = {260, 180, 120}, hi[] = {-20, -24, -30}, lo[] = {-34, -36, -44}, floor_[] = {-66, -68, -72};
        float cA[3], cR[3], pw[3] = {}, dMax[3] = {}, uMax[3] = {};
        for (int k = 0; k < 3; k++) { cA[k] = coef(at[k] * p[TIME], sr); cR[k] = coef(re[k] * p[TIME], sr); }
        const float kg = coef(1.5f, sr), depth = p[DEPTH];
        for (int i = 0; i < n; i++) {
            float x[2][3], *io[2] = {L, R};
            for (int c = 0; c < 2; c++) { float up; a[c](io[c][i], x[c][0], up); x[c][0] = turn[c].whole(x[c][0]); b[c](up, x[c][1], x[c][2]); }
            float y[2] = {};
            const float o = db2lin(sOut(p[OUTPUT]));
            for (int k = 0; k < 3; k++) {
                const float e = std::max(x[0][k] * x[0][k], x[1][k] * x[1][k]);
                env[k] = e + (e > env[k] ? cA[k] : cR[k]) * (env[k] - e);
                const float dB = 10 * std::log10(env[k] + 1e-12f), amt = p[k] * 2 * depth;
                /* down: 4:1 and more above the upper line; up: towards the lower line, but never the noise floor */
                const float down = dB > hi[k] ? (dB - hi[k]) * 0.75f * p[DOWN] : 0;
                const float quiet = clamp((dB - floor_[k]) / 14, 0, 1);
                const float up = dB < lo[k] ? std::min(24.0f, lo[k] - dB) * 0.65f * p[UP] * quiet : 0;
                const float even = 0.40f * 0.75f * p[DOWN] * std::max(0.0f, -10 - hi[k]);   /* the fixed level match */
                const float want = clamp((up - down + even) * amt, -36, 24);
                gain[k] = want + kg * (gain[k] - want);
                const float g = db2lin(gain[k]);
                for (int c = 0; c < 2; c++) y[c] += x[c][k] * g;
                pw[k] = std::max(pw[k], env[k]); dMax[k] = std::max(dMax[k], std::min(down * amt, 36.0f)); uMax[k] = std::max(uMax[k], std::min(24.0f, up * amt));
            }
            L[i] = y[0] * o; R[i] = y[1] * o;
        }
        for (int k = 0; k < 3; k++) { m[(size_t)k] = 10 * std::log10(pw[k] + 1e-9f) + 90; m[(size_t)k + 3] = dMax[k]; m[(size_t)k + 6] = uMax[k]; }
    }
};
} // namespace
std::unique_ptr<Engine> fxMakeEngine() { return std::make_unique<Three>(); }

#include "fxtest.h"
static float meter(std::vector<float> v, double dB, double hz, int which, double sec = 3) { auto e = fxMakeEngine(); e->prepare(48000, 256); run(v, sine(48000, sec, hz, dB), 48000, 256, e.get()); return e->m[(size_t)which]; }
enum { LOW, MID, HIGH, DOWN, UP, TIME, DEPTH, OUTPUT };
void pluginTests()
{
    auto v = values(); v[DEPTH] = 0;
    for (double f : {40.0, 160.0, 500.0, 2800.0, 9000.0}) { auto in = sine(48000, 1, f, -12), o = run(v, in, 48000); const double d = rms(o.L, 24000) - rms(in.L, 24000); CHECK(std::fabs(d) < 0.05, "DEPTH 0: %.0f Hz changes by %.2f dB", f, d); }
    v = values();
    const double q = rms(run(v, sine(48000, 2, 900, -45), 48000).L, 48000) + 48.0, l = rms(run(v, sine(48000, 2, 900, -6), 48000).L, 48000) + 9.0; std::printf("  a quiet tone %+.1f dB, a loud one %+.1f dB\n", q, l); CHECK(q - l > 5, "does not bring loud and quiet together");
    CHECK(rms(run(v, sine(48000, 2, 900, -95), 48000).L, 48000) < -90, "lifts the noise floor");
    v[MID] = 0; { const double d = rms(run(v, sine(48000, 2, 700, -6), 48000).L, 48000) + 9.0; CHECK(std::fabs(d) < 1.2, "MID 0 still works on the middle (%.1f dB)", d); }
}

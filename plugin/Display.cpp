/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (GEWALTENTEILUNG) */
/* Three pillars, one per band: the light in them is the level, pressed from above and lifted from below. */
#include "FxCanvas.h"
using juce::Colour;

namespace
{
struct Pic : FxDisplay {
    float lvl[3] = {}, dn[3] = {}, up[3] = {}, shown = -1; int still = 0;
    bool advance(const fx::View &v) override
    {
        float s = 0; const float top[] = {84, 80, 74};
        for (int k = 0; k < 3; k++) { const float w = juce::jlimit(0.0f, 1.0f, (v.meter(k) - 34) / (top[k] - 34));
            lvl[k] += (w - lvl[k]) * (w > lvl[k] ? 0.6f : 0.18f); dn[k] += (v.meter(k + 3) - dn[k]) * 0.35f; up[k] += (v.meter(k + 6) - up[k]) * 0.25f; s += lvl[k] * 50 + dn[k] + up[k] * 1.3f; }
        still = std::abs(s - shown) < 0.01f ? still + 1 : 0; shown = s; return still < 3;
    }
    void draw(const fx::View &, const fx::Layer &layer) override
    {
        const char *nm[] = {"LOW", "MID", "HIGH"};
        const auto shade = [](int k) { return 0.45f + 0.55f * std::sin(fx::PI * ((float)k + 0.5f) / 9); };
        layer([&](fx::Canvas &c) {
            const auto stone = [&c](float l) { return c.a.interpolatedWith(Colour(0xff8a8f96), 0.45f).withMultipliedBrightness(l); };
            for (int i = 0; i < 3; i++) {
                const float X = c.A * (0.18f + 0.32f * (float)i), w = 19;
                juce::Path cap; cap.startNewSubPath(X - w * 1.5f, 6); cap.lineTo(X + w * 1.5f, 6); cap.lineTo(X + w * 1.3f, 10); cap.lineTo(X - w * 1.3f, 10); cap.closeSubPath(); c.fill(cap, stone(0.42f));
                for (float q : {-1.0f, 1.0f}) { c.dot(X + q * w * 1.02f, 13.4f, 3.9f, stone(0.36f)); c.dot(X + q * w * 1.02f, 13.4f, 1.7f, Colour(0xff0c0c10)); }
                c.rect(X - w, 10, 2 * w, 4, stone(0.30f));
                for (int k = 0; k < 9; k++) { const float f = 2 * w / 9, x = X - w + f * (float)k; c.g.setGradientFill(juce::ColourGradient(stone(0.05f), x, 0, stone(0.05f), x + f, 0, false)); juce::ColourGradient g(stone(0.05f), x, 0, stone(0.05f), x + f, 0, false); g.addColour(0.5, stone(0.26f * shade(k))); c.g.setGradientFill(g); c.g.fillRect(juce::Rectangle<float>(x, 17, f, 64)); }
                c.rect(X - w * 1.12f, 81, 2.24f * w, 3, stone(0.36f)); c.rect(X - w * 1.3f, 84, 2.6f * w, 3, stone(0.42f));
            }
        }, 0);
        layer([&](fx::Canvas &c) {
            for (int i = 0; i < 3; i++) {
                const float X = c.A * (0.18f + 0.32f * (float)i), w = 19, top = 81 - 64 * lvl[i], f = 2 * w / 9;
                if (lvl[i] < 0.005f) continue;
                for (int k = 0; k < 9; k++) { const float x = X - w + f * (float)k; c.g.setGradientFill({c.a.interpolatedWith(juce::Colours::white, 0.35f).withAlpha(shade(k)), 0, top, c.a.interpolatedWith(Colour(0xff050006), 0.55f).withAlpha(shade(k)), 0, 81, false}); c.g.fillRect(juce::Rectangle<float>(x + f * 0.2f, top, f * 0.6f, 81 - top)); }
                c.line(X - w, top, X + w, top, 0.8f, juce::Colours::white);
            }
        }, 0.7f);
        layer([&](fx::Canvas &c) {
            for (int i = 0; i < 3; i++) {
                const float X = c.A * (0.18f + 0.32f * (float)i), r = X + 28;
                c.text(nm[i], X, 96.5f, 10.4f, c.hi, 0.5f, true);
                c.text("DOWN", r, 32.5f, 5.4f, c.a); c.text(juce::String(dn[i] < 0.05f ? 0.0f : -dn[i], 1), r, 41.5f, 8.6f, c.hi);
                c.text("UP", r, 57.5f, 5.4f, c.a); c.text((up[i] < 0.05f ? "" : "+") + juce::String(up[i] < 0.05f ? 0.0f : up[i], 1), r, 66.5f, 8.6f, c.hi);
                if (i < 2) for (float y = 8; y < 92; y += 3) c.line(c.A * (0.34f + 0.32f * (float)i), y, c.A * (0.34f + 0.32f * (float)i), y + 1.5f, 0.35f, c.a.withAlpha(0.5f));
            }
        }, 0.5f);
    }
};
} // namespace
std::unique_ptr<FxDisplay> fxMakeDisplay() { return std::make_unique<Pic>(); }

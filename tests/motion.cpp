// Compile with Windhawk's editor stubs. All positions are synthetic and all
// drawing stays in a memory DIB. No mod, window or system pointer is changed.
#ifndef WH_EDITING
#error Run tests/run.ps1 with the Windhawk compiler
#endif
#include "../cursor-flow.wh.cpp"

#include <cassert>
#include <cstdio>
#include <random>

namespace {
using namespace flow;

Image Marker(const Settings& settings, int w = 1, int h = 1, Pixel color = 0xffffffff) {
    Sprite sprite;
    sprite.w = w;
    sprite.h = h;
    sprite.px.assign(size_t(w) * h, color);
    return PrepareSprite(std::move(sprite), settings);
}

struct Frame {
    Renderer renderer;
    Bounds box;

    explicit Frame(Settings s = {}) {
        renderer.s = s;
        renderer.exposure.Configure(s);
        renderer.lastImage = Marker(s);
    }

    void PointAt(double t, int x, int y, double energy = 1) {
        renderer.motion.history.push({t, double(x), double(y), energy});
    }

    bool Draw(double t, bool hide = false) {
        const auto& path = renderer.motion.history;
        const auto& p = path.at(path.count - 1);
        box = {};
        return renderer.Compose(t, {LONG(p.x), LONG(p.y)}, hide, box);
    }

    Pixel At(int x, int y) const {
        if (x < box.l || x >= box.r || y < box.t || y >= box.b) {
            return 0;
        }
        const auto& surface = renderer.surface;
        return surface.data[(y - box.t) * surface.w + x - box.l];
    }

    int Alpha(int x, int y) const { return int(channel(At(x, y), 24)); }

    unsigned CheckPixels() const {
        assert(!box.empty() && box.width() * box.height() <= renderer.s.budget);
        unsigned sum = 0;
        for (int y = box.t; y < box.b; ++y) {
            for (int x = box.l; x < box.r; ++x) {
                auto p = At(x, y);
                unsigned a = channel(p, 24);
                assert(channel(p, 0) <= a && channel(p, 8) <= a && channel(p, 16) <= a);
                sum += a;
            }
        }
        return sum;
    }
};

void TestExposure() {
    Settings s;
    s.shutter = Settings::Shutter::Uniform;
    s.opacity = 60;
    s.duration = 25;
    Frame a(s), b(s);
    a.PointAt(0, -130, -20);
    a.PointAt(.025, -30, -20);
    for (int i = 0; i <= 25; ++i) {
        b.PointAt(i * .001, -130 + 4 * i, -20);
    }
    assert(a.Draw(.025) && b.Draw(.025));
    assert(a.box.height() == 1);
    for (int x = -129; x < -30; ++x) {
        assert(a.Alpha(x, -20) == 153);
        assert(std::abs(a.Alpha(x, -20) - b.Alpha(x, -20)) <= 1);
    }
    auto before = a.CheckPixels();
    assert(a.Draw(.038) && a.CheckPixels() < before);
    assert(!a.Draw(.051));

    s.length = 32;
    s.gap = 4;
    Frame clipped(s);
    clipped.PointAt(0, 0, 0);
    clipped.PointAt(.025, 100, 0);
    assert(clipped.Draw(.025));
    assert(clipped.box.l == 68 && clipped.box.r == 97);
    assert(clipped.Alpha(67, 0) == 0 && clipped.Alpha(97, 0) == 0);
    std::puts("PASS density, negative coordinates, opacity, expiry, length and gap");
}

void TestPaths() {
    Frame corner;
    corner.PointAt(0, 0, 0);
    corner.PointAt(.010, 50, 0);
    corner.PointAt(.020, 50, 50);
    assert(corner.Draw(.020));
    assert(corner.Alpha(20, 0) && corner.Alpha(50, 25) && !corner.Alpha(25, 25));
    Frame reverse;
    reverse.PointAt(0, 0, 0);
    reverse.PointAt(.010, 50, 0);
    reverse.PointAt(.020, 0, 0);
    assert(reverse.Draw(.020));
    assert(reverse.Alpha(20, 0) > 0 && reverse.Alpha(20, 0) <= 140);
    Frame diagonal;
    diagonal.PointAt(0, -80, -80);
    diagonal.PointAt(.020, 0, 0);
    assert(diagonal.Draw(.020));
    for (int x = -79; x < 0; ++x) {
        assert(diagonal.Alpha(x, x) && !diagonal.Alpha(x, x + 2));
    }
    Frame fractional;
    fractional.renderer.lastImage = Marker({}, 3, 5, pack(110, 75, 2, 123));
    fractional.PointAt(0, 0, 0);
    fractional.PointAt(.020, 1, 120);
    assert(fractional.Draw(.020));
    assert(fractional.Alpha(0, 60) && fractional.Alpha(3, 60));
    assert(fractional.CheckPixels() > 0);
    std::puts("PASS corners, reversals, diagonal coverage, fractional offsets and color");
}

void TestTiming() {
    Settings s;
    s.mode = L"native";
    s.hideWhenFast = true;
    MotionTracker m;
    m.Observe({0, 0}, 0, s);
    m.Observe({16, 0}, .004, s);
    m.Observe({0, 0}, .009, s);
    assert(m.moved && m.fast && m.history.count == 3);
    m.Observe({0, 0}, .030, s);
    assert(!m.fast);
    m.Observe({1920, 0}, .032, s);
    assert(!m.history.count && !m.fast);
    m.Observe({1930, 0}, .132, s);
    assert(!m.history.count);
    s.hideWhenFast = false;
    for (int hz : {60, 120, 240, 500}) {
        MotionTracker tracker;
        for (int i = 0; i <= hz; ++i) {
            tracker.Observe({12000 * i / hz, 0}, double(i) / hz, s);
        }
        assert(std::abs(tracker.speed - 12000) < .1);
        assert(!tracker.fast && tracker.history.count < kHistory);
    }
    std::puts("PASS subframe reversal, stopping, warps, stalls and sampling rates");
}

void TestOptions() {
    std::mt19937 rng(104);
    for (int n = 0; n < 120; ++n) {
        Settings s;
        s.blur = std::array{L"motion", L"combined", L"box", L"gaussian"}[n % 4];
        s.style = std::array{L"film", L"ghost", L"comet"}[n % 3];
        s.budget = n % 5 ? 350000 : 40000;
        s.duration = 4 + rng() % 297;
        s.length = 8 + rng() % 1017;
        s.strength = n % 11 ? 1 + rng() % 125 : 0;
        s.softness = rng() % 101;
        s.gap = rng() % 101;
        s.opacity = 1 + rng() % 100;
        s.tint = rng() & 0xffffff;
        s.tintStrength = rng() % 101;
        Frame frame(s);
        frame.renderer.lastImage = Marker(s, 1 + rng() % 150, 1 + rng() % 150, 0x80541379);
        for (int i = 0; i < 20; ++i) {
            frame.PointAt(.002 * i, i * 23, int(rng() % 100));
        }
        if (frame.Draw(.038, n % 2)) {
            frame.CheckPixels();
        }
    }
    Settings s;
    Frame big(s);
    big.renderer.lastImage = Marker(s, 384, 384);
    big.PointAt(0, 0, 0);
    big.PointAt(.024, 100, 100);
    assert(big.Draw(.024, true) && big.CheckPixels());
    assert(big.renderer.VisibleAtPointer(big.box, {100, 100}));
    big.renderer.s.budget = 40000;
    assert(!big.Draw(.024, true));
    big.renderer.s.opacity = 0;
    assert(!big.Draw(.024));
    std::puts("PASS filter combinations, large images, tip visibility and budget limits");
}

void TestUnavailableSource() {
    Renderer r;
    r.s.mode = L"file";
    r.previousSource = 3;
    for (int i = 0; i < 3; ++i) {
        r.motion.history.push({i * .008, double(i * 20), 0, 1});
        assert(!r.ResolveCursor({i * 20, 0}, i * .008));
        assert(!r.motion.history.count);
    }
    r.file = Marker(r.s);
    assert(r.ResolveCursor({60, 0}, .024) == r.file);
    assert(!r.motion.history.count && r.previousSource == 3);
    std::puts("PASS unavailable source cannot replay hidden motion");
}
}  // namespace

int main() {
    TestExposure();
    TestPaths();
    TestTiming();
    TestOptions();
    TestUnavailableSource();
}

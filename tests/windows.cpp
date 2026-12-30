// Isolated integration tests for the real Windows paths. No mod is loaded.
#if !defined(WH_EDITING) || !defined(WH_MOD)
#error The smoke harness must use the Windhawk editor stubs.
#endif
#include <cstdio>
#include <cstdlib>
#include <stdexcept>
#include <roapi.h>

namespace sim {
POINT mouse{};
POINT origin{};
SIZE area{};
HCURSOR cursor = nullptr;
int presents = 0;
bool shown = false, failNext = false, havePosition = true;

BOOL Position(POINT* p) {
    *p = mouse;
    return havePosition;
}

BOOL Cursor(CURSORINFO* info) {
    info->flags = cursor ? CURSOR_SHOWING : 0;
    info->hCursor = cursor;
    info->ptScreenPos = mouse;
    return TRUE;
}

BOOL Present(HWND window, HDC dst, POINT* position, SIZE* size, HDC src,
             POINT* from, COLORREF key, BLENDFUNCTION* blend, DWORD flags) {
    if (failNext) {
        failNext = false;
        return FALSE;
    }
    if (::IsWindowVisible(window)) std::abort();
    if (!::UpdateLayeredWindow(window, dst, position, size, src, from, key, blend, flags)) {
        std::fprintf(stderr, "UpdateLayeredWindow failed (%lu)\n", GetLastError());
        return FALSE;
    }
    if (::IsWindowVisible(window)) std::abort();
    ++presents;
    origin = *position;
    area = *size;
    return TRUE;
}
}

// Disallow changes to the live desktop even if the code being tested changes.
#define SetSystemCursor(...) (std::abort(), FALSE)
#define SystemParametersInfoW(...) (std::abort(), FALSE)
#define SetCursorPos(...) (std::abort(), FALSE)
#define EnumWindows(...) (std::abort(), FALSE)
#define RegisterRawInputDevices(...) TRUE
#define GetCursorPos(...) sim::Position(__VA_ARGS__)
#define GetCursorInfo(...) sim::Cursor(__VA_ARGS__)
#define GetForegroundWindow() static_cast<HWND>(nullptr)
#define MonitorFromPoint(...) static_cast<HMONITOR>(nullptr)
#define ShowWindow(...) (sim::shown = false, TRUE)
#define SetWindowPos(...) (sim::shown = true, TRUE)
#define IsWindowVisible(...) (sim::shown ? TRUE : FALSE)
#define UpdateLayeredWindow(...) sim::Present(__VA_ARGS__)
#include "../cursor-flow.wh.cpp"
#undef IsWindowVisible
#undef UpdateLayeredWindow

namespace {
using namespace flow;

void Check(bool ok, const char* what) {
    if (!ok) {
        std::fprintf(stderr, "FAILED %s (Win32 error %lu)\n", what, GetLastError());
        throw std::runtime_error(what);
    }
}

void CheckImage(const Image& image) {
    Check(image && image->w > 0 && image->h > 0, "empty sprite");
    Check(image->px.size() == size_t(image->w) * image->h, "sprite size");
    unsigned peakAlpha = 0;
    for (auto p : image->px) {
        const auto alpha = channel(p, 24);
        Check(channel(p, 0) <= alpha && channel(p, 8) <= alpha && channel(p, 16) <= alpha,
              "premultiplied channels");
        peakAlpha = std::max(peakAlpha, alpha);
    }
    Check(peakAlpha > 0, "sprite has only transparent pixels");
}

Image Await(CursorCache& cache, HCURSOR cursor, double t) {
    bool ready = false;
    const auto deadline = GetTickCount64() + 3000;
    while (GetTickCount64() < deadline) {
        auto image = cache.Get(cursor, nullptr, t, ready, false);
        if (ready) {
            CheckImage(image);
            return image;
        }
        Sleep(1);
    }
    throw std::runtime_error("async cache timed out");
}

// System cursors can be replaced or temporarily blanked by a running mod.
// Private handles still exercise GetIconInfo and DrawIconEx deterministically.
struct TestCursor {
    HCURSOR handle = nullptr;

    explicit TestCursor(int width) {
        std::array<BYTE, 128> mask, color{};
        mask.fill(0xff);
        for (int y = 0; y < 24; ++y) {
            for (int x = 0; x < width; ++x) {
                int i = y * 4 + x / 8;
                BYTE bit = BYTE(0x80 >> (x % 8));
                mask[i] &= ~bit;
                if (y % 2) {
                    color[i] |= bit;
                }
            }
        }
        handle = CreateCursor(nullptr, 1, 2, 32, 32, mask.data(), color.data());
        Check(handle != nullptr, "CreateCursor");
    }

    TestCursor(const TestCursor&) = delete;
    TestCursor& operator=(const TestCursor&) = delete;
    ~TestCursor() { DestroyCursor(handle); }
};

void TestCache(Settings s, HCURSOR primary, HCURSOR alternate) {
    CursorCache cache;
    cache.Reset(s);
    bool ready = true;
    auto cold = cache.Get(primary, nullptr, 1., ready, false);
    Check(!ready && !cold, "cold get should queue and return");
    auto warm = Await(cache, primary, 1.);
    auto reused = cache.Get(primary, nullptr, 1.01, ready, true);
    Check(ready && reused == warm, "cached-only hit");

    // Reset while an old request is allowed to be in flight.
    cache.Get(alternate, nullptr, 1.02, ready, false);
    s.blur = L"combined";
    s.softness = 28;
    s.length = 540;
    s.tintStrength = 60;
    s.tint = 0xA082F0;
    s.scale = 150;
    cache.Reset(s);
    Check(!cache.Get(primary, nullptr, 2., ready, true) && !ready, "reset invalidates the old image");
    auto refreshed = Await(cache, primary, 2.);
    auto direct = ReadCursorImage(primary, s);
    CheckImage(direct);
    Check(refreshed->w == direct->w && refreshed->h == direct->h &&
              refreshed->hx == direct->hx && refreshed->hy == direct->hy &&
              refreshed->px == direct->px && refreshed->step == direct->step &&
              refreshed->color.size() == direct->color.size() && !refreshed->color.empty(),
          "worker uses current settings");
    std::puts("PASS asynchronous cache miss, reuse, invalidation, scaled/tinted pixels and hotspot");
}

void TestWindow(const Settings& custom) {
    HWND window = nullptr;
    {
        Renderer r;
        Check(r.Init(), "renderer Init");
        window = r.window;
        Check(window && !IsWindowVisible(window), "test window starts hidden");
        r.Apply(custom);
        CheckImage(r.file);

        // Exercise actual GDI presentation without calling Render or showing the window.
        const auto& sprite = *r.file;
        Check(r.surface.create(sprite.w, sprite.h), "allocate GDI DIB");
        std::copy(sprite.px.begin(), sprite.px.end(), r.surface.data);
        POINT dest{0, 0}, origin{0, 0};
        SIZE size{sprite.w, sprite.h};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        Check(UpdateLayeredWindow(window, nullptr, &dest, &size, r.surface.dc, &origin, 0,
                                  &blend, ULW_ALPHA) != FALSE, "hidden layered presentation");
        Check(!IsWindowVisible(window), "window stays hidden");
        Settings native = custom;
        native.mode = L"native";
        native.file.clear();
        r.Apply(native);
        Check(!r.file && !r.surface.data, "new settings replace old resources");
        Check(!r.pointer.Changing() && !r.overlay.capture.target, "no hiding or capture");
    }
    Check(!IsWindow(window), "teardown destroyed test window");
}

void TestFrames(Settings cfg, HCURSOR native) {
    Renderer r;
    Check(r.Init(), "frame renderer Init");
    cfg.pause = false;
    cfg.exclude.clear();
    cfg.fallback = L"dot";
    cfg.style = L"film";
    cfg.duration = 24;
    cfg.hideWhenFast = false;
    r.Apply(cfg);
    CheckImage(r.file);
    CheckImage(r.dot);
    const auto file = r.file;
    auto tick = [&](double ms, LONG x, LONG y, bool expectFrame) {
        sim::mouse = {x, y};
        const int before = sim::presents;
        r.Tick(10. + ms * .001);
        if (sim::presents != before + expectFrame) {
            std::fprintf(stderr, "At %.2f ms expected %d frames, got %d, source %d, path %d\n",
                         ms, int(expectFrame), sim::presents - before, r.previousSource,
                         r.motion.history.count);
        }
        Check(sim::presents == before + expectFrame, "expected presentation count");
        Check(r.visible == expectFrame && sim::shown == expectFrame, "simulated visibility");
        Check(!IsWindowVisible(r.window), "actual window stays hidden");
        Check(!r.overlay.capture.target && !r.pointer.Changing(), "no real capture or hiding");
        if (!expectFrame) return;
        auto size = sim::area;
        Check(size.cx > 0 && size.cy > 0 && size.cx <= r.surface.w && size.cy <= r.surface.h &&
              size.cx * size.cy <= cfg.budget, "GDI presented rectangle in bounds");
        unsigned peak = 0;
        for (int y = 0; y < size.cy; ++y) {
            auto row = r.surface.data + y * r.surface.w;
            for (int x = 0; x < size.cx; ++x) {
                unsigned a = channel(row[x], 24);
                peak = std::max(peak, a);
                Check(channel(row[x], 0) <= a && channel(row[x], 8) <= a &&
                      channel(row[x], 16) <= a, "presented color is premultiplied");
            }
        }
        Check(peak > 0, "non-empty frame");
    };
    tick(0, -200, -100, false);
    tick(8, -170, -100, true);
    Check(r.previousSource == 3 && r.lastImage == file, "file source");
    Check(sim::area.cx >= 30 && sim::area.cy == file->h, "horizontal sweep extent");
    Check(sim::origin.x < 0 && sim::origin.y < 0, "negative screen coordinates");
    r.motion.Observe({-166, -85}, 10.011, cfg);
    r.motion.Observe({-162, -80}, 10.013, cfg);
    tick(16, -170, -100, true);
    Check(sim::area.cy >= 20, "reversal between two frames retained");
    tick(24, -181, -114, true);
    r.file.reset();
    tick(32, -200, -114, false);
    Check(r.previousSource == 4 && r.lastImage == r.dot && !r.motion.history.count,
          "file to dot resets motion");
    tick(40, -220, -108, true);
    r.file = file;
    tick(48, -240, -108, false);
    Check(r.previousSource == 3 && r.lastImage == file && !r.motion.history.count,
          "dot to file resets motion");
    tick(56, -250, -108, true);
    sim::failNext = true;
    tick(64, -270, -108, false);
    tick(72, -295, -108, true);
    tick(80, -295, -108, true);
    tick(100, -295, -108, false);
    Check(!r.motion.history.count, "exposure fully expired");
    tick(108, -305, -108, true);
    tick(116, 2000, -108, false);
    Check(!r.motion.history.count, "warp clears history");
    tick(124, 2020, -108, true);
    r.displayChanged = true;
    tick(132, 2040, -108, false);
    tick(140, 2060, -108, true);
    sim::havePosition = false;
    tick(148, 2080, -108, false);
    sim::havePosition = true;
    tick(156, 2100, -108, false);
    tick(164, 2120, -108, true);
    tick(944, 2120, -108, false);
    Check(!r.lastImage && !r.surface.data, "release idle resources");
    tick(952, 2140, -108, true);
    r.paused = true;
    r.lastPauseCheck = 10.952;
    tick(960, 2160, -108, false);
    Check(!r.raw && !r.surface.data, "pause releases resources and raw input");
    tick(1152, 2180, -108, false);
    tick(1160, 2200, -108, true);
    cfg.opacity = 0;
    r.Apply(cfg);
    tick(1168, 2220, -108, false);
    Check(!r.raw && !r.surface.data, "zero opacity sleeps");
    cfg.opacity = 55;
    cfg.style = L"ghost";
    r.Apply(cfg);
    tick(1176, 2240, -108, false);
    tick(1184, 2260, -108, true);
    cfg.mode = L"auto";
    cfg.style = L"film";
    cfg.blur = L"combined";
    r.Apply(cfg);
    sim::cursor = native;
    tick(1192, 2280, -108, false);
    const auto cached = Await(r.cache, sim::cursor, 11.192);
    tick(1200, 2300, -108, true);
    Check(r.previousSource == 1 && r.lastImage == cached, "auto native cursor");
    sim::cursor = nullptr;
    tick(1208, 2320, -108, false);
    tick(1216, 2340, -108, true);
    Check(r.previousSource == 3 && r.lastImage == r.file, "auto fallback PNG");
    sim::cursor = native;
    tick(1224, 2360, -108, false);
    tick(1232, 2380, -108, true);
    Check(r.previousSource == 1 && r.lastImage == cached, "native return");
    tick(1280, 2380, -108, false);
    std::printf("PASS %d hidden presentations via Tick, turns, transitions, failures, pause, idle\n",
                sim::presents);
    cfg.mode = L"native";
    cfg.fallback = L"none";
    r.Apply(cfg);
    tick(1288, 2400, -108, false);
    Await(r.cache, sim::cursor, 11.288);
    tick(1296, 2420, -108, true);
    sim::cursor = nullptr;
    tick(1304, 2440, -108, false);
    tick(1312, 2460, -108, false);
    tick(1320, 2480, -108, false);
    sim::cursor = native;
    sim::mouse = {2500, -108};
    r.Tick(11.328);
    Check(r.motion.history.count <= 2 && r.lastImage && sim::area.cx <= r.lastImage->w + 20,
          "returning cursor cannot replay unavailable positions");
    std::puts("PASS native pointer reappears without drawing the hidden interval");
    tick(1368, 2500, -108, false);
}

void Run() {
    Settings s;
    s.mode = L"native";
    s.blur = L"motion";
    s.hideWhenFast = false;
    s.scale = 100;
    s.tintStrength = 0;
    TestCursor wide(24), thin(3);
    for (auto h : {wide.handle, thin.handle}) {
        auto image = ReadCursorImage(h, s);
        CheckImage(image);
        Check(image->w == (h == wide.handle ? 24 : 3) && image->h == 24 &&
                  image->hx == 1 && image->hy == 2, "private cursor geometry");
    }
    std::puts("PASS native cursor images and hotspots");
    TestCache(s, wide.handle, thin.handle);

    s.mode = L"file";
    s.file = L"fixture.png";
    s.hx = 5;
    s.hy = 4;
    auto png = LoadFileImage(s);
    CheckImage(png);
    Check(png->w == 6 && png->h == 5 && png->hx == 2 && png->hy == 2,
          "crop 13x9 PNG and preserve hotspot");
    Check(png->px[0] == pack(100, 40, 20, 128) && png->px[1] == 0 &&
              png->px[2 * png->w + 5] == pack(90, 60, 30, 255),
          "known PNG colors and premultiplication");
    std::puts("PASS WIC PNG transparency, exact semi-transparent color, crop and hotspot");

    TestFrames(s, wide.handle);
    TestWindow(s);
    const auto gdi = GetGuiResources(GetCurrentProcess(), GR_GDIOBJECTS);
    const auto user = GetGuiResources(GetCurrentProcess(), GR_USEROBJECTS);
    for (int i = 0; i < 10; ++i) {
        TestWindow(s);
    }
    Check(GetGuiResources(GetCurrentProcess(), GR_GDIOBJECTS) == gdi, "GDI object count changed");
    const auto after = GetGuiResources(GetCurrentProcess(), GR_USEROBJECTS);
    if (after != user) {
        std::fprintf(stderr, "USER handles before %lu after %lu\n", user, after);
    }
    Check(after == user, "USER object count changed");
    std::puts("PASS renderer Init, Apply twice, hidden UpdateLayeredWindow and teardown x11");
    std::puts("PASS stable GDI and USER handle counts after warm-up");
}
} // namespace

int main() {
    auto hr = RoInitialize(RO_INIT_MULTITHREADED);
    if (FAILED(hr)) {
        std::fprintf(stderr, "RoInitialize failed %08lx\n", hr);
        return 1;
    }
    int status = 0;
    try {
        Run();
    } catch (const std::exception& error) {
        std::fprintf(stderr, "%s\n", error.what());
        status = 1;
    }
    RoUninitialize();
    return status;
}

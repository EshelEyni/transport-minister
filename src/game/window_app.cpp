#include "game/window_app.hpp"

#include "core/fixed_timestep.hpp"
#include "core/frame_stats.hpp"
#include "core/map_camera.hpp"

#include <raylib.h>
#include <rlgl.h>

#include <algorithm>
#include <cmath>
#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace transport::game {

namespace {

// A calm, flat palette: pale paper for the land, soft gray-blue lines.
constexpr Color kBackground{236, 233, 224, 255};
constexpr Color kGridLine{208, 212, 218, 255};
constexpr Color kAxisLine{150, 160, 176, 255};
constexpr Color kHudText{48, 52, 64, 255};

constexpr int kWindowWidth = 1280;
constexpr int kWindowHeight = 800;

Vector2 toRaylib(core::Vec2 v) {
    return Vector2{v.x, v.y};
}

// RAII guard for the raylib window. The constructor opens it and the
// destructor closes it, so every way out of runWindowed() closes the window.
class WindowGuard {
public:
    // `hidden` opens the window without showing it and without keyboard
    // focus. --screenshot uses it: agents take many screenshots, and a
    // window that flashes up each time disturbs the person at the computer.
    // The GPU still draws into a hidden window's back buffer, so the
    // screenshot reads the same pixels as in a visible window.
    // `vsync` makes each frame wait for the monitor. --bench turns it off,
    // so its frame times show the game's own work, not the monitor's rate.
    WindowGuard(int width, int height, const char* title, bool hidden, bool vsync) {
        // The flags are bits in one number. "|" (bitwise OR) turns on each
        // flag's bit, so several flags travel in one value.
        unsigned int flags = FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE;
        if (vsync) {
            flags |= FLAG_VSYNC_HINT;
        }
        if (hidden) {
            flags |= FLAG_WINDOW_HIDDEN | FLAG_WINDOW_UNFOCUSED;
        }
        SetConfigFlags(flags);
        InitWindow(width, height, title);
    }
    ~WindowGuard() { CloseWindow(); }

    WindowGuard(const WindowGuard&) = delete;
    WindowGuard& operator=(const WindowGuard&) = delete;
    WindowGuard(WindowGuard&&) = delete;
    WindowGuard& operator=(WindowGuard&&) = delete;
};

// Reads the keyboard into an InputState. -1, 0, or +1 on each axis.
core::InputState readKeyboard() {
    core::InputState input;
    const auto axis = [](int negA, int negB, int posA, int posB) {
        float value = 0.0F;
        if (IsKeyDown(negA) || IsKeyDown(negB)) {
            value -= 1.0F;
        }
        if (IsKeyDown(posA) || IsKeyDown(posB)) {
            value += 1.0F;
        }
        return value;
    };
    input.panX = axis(KEY_A, KEY_LEFT, KEY_D, KEY_RIGHT);
    input.panY = axis(KEY_S, KEY_DOWN, KEY_W, KEY_UP);
    return input;
}

// Makes the CPU wait until the GPU has drawn everything sent so far.
// The GPU normally runs behind the CPU. A visible window holds the CPU
// back at the buffer swap, but a hidden one may not. Then --bench would
// only time how fast the CPU queues work. Reading back one pixel forces
// the wait, because that pixel is only known once all drawing is done.
void waitForGpu() {
    rlDrawRenderBatchActive(); // send raylib's queued shapes and text first
    // raylib allocates the pixel with C's calloc. The unique_ptr frees it
    // with MemFree when it goes out of scope.
    const std::unique_ptr<unsigned char, decltype(&MemFree)> pixel(rlReadScreenPixels(1, 1),
                                                                   &MemFree);
}

// Draws a background grid over the visible ground, so panning and zooming
// can be seen before there is a map. The x and y axes are darker.
void drawGrid(core::Vec2 focus, float viewHeight) {
    const float aspect =
        static_cast<float>(GetScreenWidth()) / static_cast<float>(std::max(1, GetScreenHeight()));
    const core::GroundBox view = core::groundInView(focus, viewHeight, aspect);
    const float spacing = core::gridSpacing(viewHeight);

    // Count grid lines with whole numbers, not by adding `spacing` to a
    // float again and again. Float sums drift, and the drift would make the
    // lines wobble as the camera moves. Line i sits at i * spacing.
    const auto first = [spacing](float edge) {
        return static_cast<long long>(std::floor(edge / spacing));
    };
    const auto last = [spacing](float edge) {
        return static_cast<long long>(std::ceil(edge / spacing));
    };
    for (long long i = first(view.min.x); i <= last(view.max.x); ++i) {
        const float x = static_cast<float>(i) * spacing;
        const Color color = (i == 0) ? kAxisLine : kGridLine;
        DrawLineV(toRaylib(core::groundToDraw({x, view.min.y})),
                  toRaylib(core::groundToDraw({x, view.max.y})), color);
    }
    for (long long i = first(view.min.y); i <= last(view.max.y); ++i) {
        const float y = static_cast<float>(i) * spacing;
        const Color color = (i == 0) ? kAxisLine : kGridLine;
        DrawLineV(toRaylib(core::groundToDraw({view.min.x, y})),
                  toRaylib(core::groundToDraw({view.max.x, y})), color);
    }
}

} // namespace

int runWindowed(core::World& world, const ScreenshotSettings& shot) {
    int framesDrawn = 0;
    const bool screenshotMode = !shot.path.empty();
    const bool benchMode = screenshotMode && shot.benchFrames > 0;
    const WindowGuard window(kWindowWidth, kWindowHeight, "Transport Minister", screenshotMode,
                             !benchMode);
    core::FixedTimestep timestep;
    float pendingZoom = 0.0F;

    // --screenshot: let the first frames settle, then save one frame and quit.
    // --bench times its frames after those warmup frames, so the shot waits.
    constexpr int kScreenshotFrame = 30;
    const int shotFrame = kScreenshotFrame + (benchMode ? shot.benchFrames : 0);
    std::vector<double> frameMs; // --bench: one time per timed frame, in ms
    frameMs.reserve(static_cast<std::size_t>(benchMode ? shot.benchFrames : 0));
    double lastFrameEnd = 0.0; // seconds, from raylib's clock

    while (!WindowShouldClose()) {
        // 1. Input: sample once per rendered frame.
        core::InputState input = readKeyboard();
        pendingZoom += GetMouseWheelMove();

        // 2. Simulation: zero or more fixed 60 Hz steps.
        const int steps = timestep.advance(static_cast<double>(GetFrameTime()));
        for (int i = 0; i < steps; ++i) {
            input.zoom = pendingZoom; // the wheel is applied once, in the first step
            pendingZoom = 0.0F;
            world.update(input);
        }

        // 3. Render: interpolate between the last two sim states.
        const auto alpha = static_cast<float>(timestep.alpha());
        const core::Vec2 focus =
            core::lerp(world.previousCameraFocus(), world.cameraFocus(), alpha);
        const float viewHeight = core::lerp(world.previousViewHeight(), world.viewHeight(), alpha);

        // raylib's 2D camera puts `target` (in drawing space) at `offset`
        // (in screen pixels), scaled by `zoom` pixels per meter.
        Camera2D camera{};
        camera.target = toRaylib(core::groundToDraw(focus));
        camera.offset = Vector2{static_cast<float>(GetScreenWidth()) / 2.0F,
                                static_cast<float>(GetScreenHeight()) / 2.0F};
        camera.zoom = core::pixelsPerMeter(GetScreenHeight(), viewHeight);

        BeginDrawing();
        ClearBackground(kBackground);
        BeginMode2D(camera);
        drawGrid(focus, viewHeight);
        EndMode2D();

        const std::string hud =
            std::format("Transport Minister   grid {:g} m   WASD pan, wheel zoom",
                        core::gridSpacing(viewHeight));
        DrawText(hud.c_str(), 12, 12, 20, kHudText);
        // The tick changes from run to run, so it sits at the top right with
        // the FPS counter. tools/compare_shots.py skips that corner.
        const std::string tick = std::format("tick {}", world.tick());
        DrawText(tick.c_str(), GetScreenWidth() - MeasureText(tick.c_str(), 20) - 12, 40, 20,
                 kHudText);
        DrawFPS(GetScreenWidth() - 100, 12);

        ++framesDrawn;
        if (screenshotMode && framesDrawn == shotFrame) {
            if (benchMode) {
                // raylib logs to stdout too. The fixed word at the start lets
                // agents find this line, as with HEADLESS_RESULT.
                std::cout << "BENCH_RESULT " << core::toJson(core::computeFrameStats(frameMs))
                          << '\n'
                          << std::flush;
            }
            rlDrawRenderBatchActive(); // flush queued 2D drawing before reading pixels
            const Image image = LoadImageFromScreen();
            const bool saved = ExportImage(image, shot.path.c_str());
            UnloadImage(image);
            EndDrawing();
            return saved ? 0 : 1;
        }
        if (benchMode) {
            waitForGpu(); // so the frame time below includes the GPU's work
        }
        EndDrawing();
        if (benchMode) {
            // A frame's time runs from the end of the frame before it to its
            // own end: input, simulation, drawing, and the buffer swap.
            const double now = GetTime();
            if (framesDrawn >= kScreenshotFrame) {
                frameMs.push_back((now - lastFrameEnd) * 1000.0);
            }
            lastFrameEnd = now;
        }
    }
    return 0;
}

} // namespace transport::game

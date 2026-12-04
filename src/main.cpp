#include "core/headless.hpp"
#include "core/options.hpp"
#include "core/world.hpp"
#include "game/window_app.hpp"

#include <cstdio>
#include <exception>
#include <iostream>
#include <span>
#include <string_view>
#include <vector>

namespace {

// Exit codes. CI and the playtester agent read these.
constexpr int kExitOk = 0;
constexpr int kExitInvariantBroken = 1;
constexpr int kExitBadArguments = 2;
constexpr int kExitCrash = 3;

// --look-at and --view-height move the camera before the first step.
// The world keeps the camera inside its area and the zoom limits. When it
// has to change a value, it says so. A screenshot that quietly shows
// another place would confuse the agent that asked for it.
// The clamp check lives in core, where a test covers it. Here we only print.
void placeStartCamera(transport::core::World& world, const transport::core::Options& options) {
    const transport::core::StartCameraClamps clamps =
        transport::core::placeStartCamera(world, options.lookAt, options.viewHeight);
    if (clamps.focus) {
        std::cerr << "note: --look-at is outside the camera area, so the camera looks at "
                  << clamps.focus->x << "," << clamps.focus->y << " instead\n";
    }
    if (clamps.viewHeight) {
        std::cerr << "note: --view-height is outside the zoom limits, so the camera shows "
                  << *clamps.viewHeight << " m instead\n";
    }
}

int run(int argc, char** argv) {
    using namespace transport;

    // Copy the C-style argv array into a vector of string views. A span gives
    // safe, bounds-aware access to the raw array.
    const std::span<char*> rawArgs(argv, static_cast<std::size_t>(argc));
    std::vector<std::string_view> args;
    for (std::size_t i = 1; i < rawArgs.size(); ++i) {
        args.emplace_back(rawArgs[i]);
    }

    const core::ParseResult parsed = core::parseOptions(args);
    if (!parsed.options) {
        std::cerr << "error: " << parsed.error << "\n\n" << core::usageText();
        return kExitBadArguments;
    }
    const core::Options& options = *parsed.options;
    if (options.showHelp) {
        std::cout << core::usageText();
        return kExitOk;
    }

    // Milestone 1 loads the Gush Dan map here, before the world is made.
    core::World world;
    placeStartCamera(world, options);

    if (options.headless) {
        const core::HeadlessReport report = core::runHeadless(world, options.frames);
        std::cout << "HEADLESS_RESULT " << core::toJson(report) << '\n';
        return report.ok ? kExitOk : kExitInvariantBroken;
    }
    return game::runWindowed(world,
                             game::ScreenshotSettings{options.screenshotPath, options.benchFrames});
}

} // namespace

// main() only catches errors. An exception that escapes main() ends the
// program with no message, so we report it and return an exit code instead.
int main(int argc, char** argv) {
    try {
        return run(argc, argv);
    } catch (const std::exception& e) {
        // C stdio here, because it never throws. A throw inside a catch
        // block would end the program anyway. (void) says we knowingly
        // ignore the return value.
        (void)std::fputs("fatal error: ", stderr);
        (void)std::fputs(e.what(), stderr);
        (void)std::fputs("\n", stderr);
    } catch (...) {
        (void)std::fputs("fatal error: unknown exception\n", stderr);
    }
    return kExitCrash;
}

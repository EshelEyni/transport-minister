#include "core/options.hpp"

#include <charconv>
#include <cmath>
#include <system_error>

namespace transport::core {

namespace {

// Reads a whole string as a positive integer. Returns nothing on any junk.
std::optional<std::uint64_t> parsePositive(std::string_view text) {
    std::uint64_t value = 0;
    const char* first = text.data();
    const char* last = text.data() + text.size();
    const auto [end, ec] = std::from_chars(first, last, value);
    if (ec != std::errc{} || end != last || value == 0) {
        return std::nullopt;
    }
    return value;
}

// Reads a whole string as a finite number, such as "-156.8" or "70".
std::optional<float> parseNumber(std::string_view text) {
    float value = 0.0F;
    const char* first = text.data();
    const char* last = text.data() + text.size();
    const auto [end, ec] = std::from_chars(first, last, value);
    // from_chars also reads "inf" and "nan". Neither is a place on the map.
    if (ec != std::errc{} || end != last || !std::isfinite(value)) {
        return std::nullopt;
    }
    return value;
}

// Reads "X,Y" as a ground point. There are no spaces, so the shell passes
// it as one argument.
std::optional<Vec2> parsePoint(std::string_view text) {
    const std::size_t comma = text.find(',');
    if (comma == std::string_view::npos) {
        return std::nullopt;
    }
    const auto x = parseNumber(text.substr(0, comma));
    const auto y = parseNumber(text.substr(comma + 1)); // a second comma makes this fail
    if (!x || !y) {
        return std::nullopt;
    }
    return Vec2{*x, *y};
}

} // namespace

ParseResult parseOptions(std::span<const std::string_view> args) {
    Options options;
    bool framesGiven = false;

    for (std::size_t i = 0; i < args.size(); ++i) {
        const std::string_view arg = args[i];
        if (arg == "--headless") {
            options.headless = true;

        } else if (arg == "--screenshot") {
            if (i + 1 >= args.size() || args[i + 1].empty()) {
                return {std::nullopt, "--screenshot needs a file path"};
            }
            ++i;
            options.screenshotPath = std::string(args[i]);
        } else if (arg == "--help" || arg == "-h") {
            options.showHelp = true;
        } else if (arg == "--frames") {
            if (i + 1 >= args.size()) {
                return {std::nullopt, "--frames needs a number"};
            }
            ++i;
            const auto frames = parsePositive(args[i]);
            if (!frames) {
                return {std::nullopt, "--frames needs a positive whole number, got '" +
                                          std::string(args[i]) + "'"};
            }
            options.frames = *frames;
            framesGiven = true;
        } else if (arg == "--look-at") {
            if (i + 1 >= args.size()) {
                return {std::nullopt, "--look-at needs a ground point X,Y in meters"};
            }
            ++i;
            const auto point = parsePoint(args[i]);
            if (!point) {
                return {std::nullopt, "--look-at needs a ground point X,Y in meters, such as "
                                      "-156.8,134.7, got '" +
                                          std::string(args[i]) + "'"};
            }
            options.lookAt = point;
        } else if (arg == "--view-height") {
            if (i + 1 >= args.size()) {
                return {std::nullopt, "--view-height needs a number of meters"};
            }
            ++i;
            const auto height = parseNumber(args[i]);
            if (!height || *height <= 0.0F) {
                return {std::nullopt, "--view-height needs a positive number of meters, got '" +
                                          std::string(args[i]) + "'"};
            }
            options.viewHeight = height;
        } else if (arg == "--bench") {
            if (i + 1 >= args.size()) {
                return {std::nullopt, "--bench needs a number of frames"};
            }
            ++i;
            const auto frames = parsePositive(args[i]);
            if (!frames || *frames > static_cast<std::uint64_t>(kMaxBenchFrames)) {
                return {std::nullopt, "--bench needs a whole number from 1 to " +
                                          std::to_string(kMaxBenchFrames) + ", got '" +
                                          std::string(args[i]) + "'"};
            }
            // The check above keeps the value small enough for an int.
            options.benchFrames = static_cast<int>(*frames);
        } else {
            return {std::nullopt, "unknown option '" + std::string(arg) + "'"};
        }
    }

    if (options.headless && !options.screenshotPath.empty()) {
        return {std::nullopt, "--screenshot needs a window, so it cannot be used with --headless"};
    }
    if (framesGiven && !options.headless) {
        return {std::nullopt, "--frames only works with --headless"};
    }
    if (options.benchFrames > 0 && options.screenshotPath.empty()) {
        return {std::nullopt, "--bench only works with --screenshot"};
    }
    return {options, {}};
}

std::string_view usageText() {
    return "Usage: transport_minister [--headless [--frames N]]\n"
           "               [--look-at X,Y] [--view-height M]\n"
           "               [--screenshot PATH [--bench N]] [--help]\n"
           "\n"
           "  --headless   Run the simulation without a window.\n"
           "  --frames N   Number of 60 Hz simulation frames in headless mode (default 600).\n"
           "  --look-at X,Y\n"
           "               Start the camera over the ground point (X, Y), in map meters.\n"
           "               X points east and Y points north. No spaces around the comma.\n"
           "  --view-height M\n"
           "               Start with M meters of ground from the top of the screen to\n"
           "               the bottom (default 30000). Values outside the zoom limits\n"
           "               (200 to 500000) are clamped.\n"
           "  --screenshot PATH\n"
           "               Open a hidden window, save one frame as a PNG file, and quit.\n"
           "  --bench N    With --screenshot: turn vsync off and time N frames before\n"
           "               the shot. Each timed frame waits for the GPU to finish.\n"
           "               Prints one line: BENCH_RESULT, then JSON with the frame\n"
           "               count and the median, p95 and max frame time in ms.\n"
           "  --help       Show this text.\n"
           "\n"
           "Example: a screenshot and frame times, 5 km wide around the origin:\n"
           "  transport_minister --look-at 0,0 --view-height 5000"
           " --screenshot shot.png --bench 600\n"
           "\n"
           "Map data (c) OpenStreetMap contributors, ODbL.\n";
}

} // namespace transport::core

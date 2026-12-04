#pragma once

#include "core/map_camera.hpp"
#include "core/math.hpp"

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace transport::core {

// Player input for one simulation step. The game fills this from the
// keyboard and mouse; headless mode fills it from a script.
struct InputState {
    float panX = 0.0F; // -1 west .. +1 east
    float panY = 0.0F; // -1 south .. +1 north
    float zoom = 0.0F; // wheel notches, positive zooms in
};

// Until a map is loaded, the camera may roam this far from the origin, in
// meters. Milestone 1 replaces it with the map's own bounds.
inline constexpr float kDefaultAreaHalfSize = 50000.0F;

// The whole game state. For now it holds only the camera and a step
// counter. The traffic model, the budget and the clock come later.
class World {
public:
    World() = default;

    // Advances the world by exactly one fixed simulation step.
    void update(const InputState& input);

    [[nodiscard]] std::uint64_t tick() const { return tick_; }

    // The rectangle the camera focus may move in, in meters.
    [[nodiscard]] Vec2 areaMin() const { return areaMin_; }
    [[nodiscard]] Vec2 areaMax() const { return areaMax_; }

    // Camera state now and one step ago, so the renderer can interpolate.
    [[nodiscard]] Vec2 cameraFocus() const { return cameraFocus_; }
    [[nodiscard]] Vec2 previousCameraFocus() const { return previousCameraFocus_; }
    [[nodiscard]] float viewHeight() const { return viewHeight_; }
    [[nodiscard]] float previousViewHeight() const { return previousViewHeight_; }

    // Moves the camera at once. The focus stays inside the area and the
    // view height stays inside the zoom limits. The previous state is set
    // too, so the renderer does not glide from the old place.
    // --look-at and --view-height use it before the first step.
    void placeCamera(Vec2 focus, float viewHeight);

    // Returns a list of broken rules. An empty list means the world is healthy.
    [[nodiscard]] std::vector<std::string> checkInvariants() const;

private:
    Vec2 areaMin_{-kDefaultAreaHalfSize, -kDefaultAreaHalfSize};
    Vec2 areaMax_{kDefaultAreaHalfSize, kDefaultAreaHalfSize};
    std::uint64_t tick_ = 0;
    Vec2 cameraFocus_;
    Vec2 previousCameraFocus_;
    float viewHeight_ = kViewDefaultHeight;
    float previousViewHeight_ = kViewDefaultHeight;
};

// What placeStartCamera() had to change. A field is set only when its option
// was given and the world moved it to stay inside the area or zoom limits.
// It then holds the value the camera really uses.
struct StartCameraClamps {
    std::optional<Vec2> focus;       // used instead of --look-at
    std::optional<float> viewHeight; // used instead of --view-height
};

// Applies --look-at and --view-height to a new world. An option that is not
// given keeps the world's own start. main() prints a note for each clamped
// value, so the user knows the camera is not where they asked.
StartCameraClamps placeStartCamera(World& world, std::optional<Vec2> lookAt,
                                   std::optional<float> viewHeight);

} // namespace transport::core

#include "core/world.hpp"

#include "core/fixed_timestep.hpp"

#include <algorithm>
#include <cmath>

namespace transport::core {

namespace {

constexpr float kStep = static_cast<float>(kSimStepSeconds);

// Pan speed grows with the view, so one second of panning crosses the same
// share of the screen at any zoom.
constexpr float kPanScreensPerSecond = 0.8F;

} // namespace

void World::update(const InputState& input) {
    previousCameraFocus_ = cameraFocus_;
    previousViewHeight_ = viewHeight_;

    viewHeight_ = applyZoom(viewHeight_, input.zoom);

    const float panX = std::clamp(input.panX, -1.0F, 1.0F);
    const float panY = std::clamp(input.panY, -1.0F, 1.0F);
    const float speed = viewHeight_ * kPanScreensPerSecond; // meters per second
    cameraFocus_.x = std::clamp(cameraFocus_.x + (panX * speed * kStep), areaMin_.x, areaMax_.x);
    cameraFocus_.y = std::clamp(cameraFocus_.y + (panY * speed * kStep), areaMin_.y, areaMax_.y);

    ++tick_;
}

void World::placeCamera(Vec2 focus, float viewHeight) {
    cameraFocus_ = {std::clamp(focus.x, areaMin_.x, areaMax_.x),
                    std::clamp(focus.y, areaMin_.y, areaMax_.y)};
    viewHeight_ = std::clamp(viewHeight, kViewMinHeight, kViewMaxHeight);
    previousCameraFocus_ = cameraFocus_;
    previousViewHeight_ = viewHeight_;
}

StartCameraClamps placeStartCamera(World& world, std::optional<Vec2> lookAt,
                                   std::optional<float> viewHeight) {
    StartCameraClamps clamps;
    if (!lookAt && !viewHeight) {
        return clamps; // the normal start
    }
    // value_or() keeps the world's own start for the option that was not given.
    world.placeCamera(lookAt.value_or(world.cameraFocus()),
                      viewHeight.value_or(world.viewHeight()));
    // Exact == is right here. std::clamp returns its input unchanged when it
    // is in range, so any difference means the value really was clamped.
    const Vec2 focus = world.cameraFocus();
    if (lookAt && (focus.x != lookAt->x || focus.y != lookAt->y)) {
        clamps.focus = focus;
    }
    if (viewHeight && world.viewHeight() != *viewHeight) {
        clamps.viewHeight = world.viewHeight();
    }
    return clamps;
}

std::vector<std::string> World::checkInvariants() const {
    std::vector<std::string> broken;
    if (!isFinite(cameraFocus_) || cameraFocus_.x < areaMin_.x || cameraFocus_.x > areaMax_.x ||
        cameraFocus_.y < areaMin_.y || cameraFocus_.y > areaMax_.y) {
        broken.emplace_back("camera focus is outside the area or not finite");
    }
    if (!std::isfinite(viewHeight_) || viewHeight_ < kViewMinHeight ||
        viewHeight_ > kViewMaxHeight) {
        broken.emplace_back("camera view height is out of range");
    }
    return broken;
}

} // namespace transport::core

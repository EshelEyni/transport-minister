#include "core/map_camera.hpp"

#include <algorithm>
#include <cmath>

namespace transport::core {

float applyZoom(float viewHeight, float zoomInput) {
    constexpr float kZoomStep = 0.12F; // 12% closer or farther per wheel notch
    // pow() makes zoom multiply, not add. Two notches in shrink the view to
    // 0.88 * 0.88 of its size, and two notches out undo it exactly.
    const float scaled = viewHeight * std::pow(1.0F - kZoomStep, zoomInput);
    return std::clamp(scaled, kViewMinHeight, kViewMaxHeight);
}

float pixelsPerMeter(int screenHeightPixels, float viewHeight) {
    if (!(viewHeight > 0.0F)) { // also catches NaN, which fails every comparison
        return 0.0F;
    }
    return static_cast<float>(screenHeightPixels) / viewHeight;
}

GroundBox groundInView(Vec2 focus, float viewHeight, float aspect) {
    const float halfHeight = viewHeight / 2.0F;
    const float halfWidth = halfHeight * aspect;
    return {{focus.x - halfWidth, focus.y - halfHeight},
            {focus.x + halfWidth, focus.y + halfHeight}};
}

float gridSpacing(float viewHeight) {
    const float clamped = std::clamp(viewHeight, kViewMinHeight, kViewMaxHeight);
    // log10 counts the digits before the decimal point, minus one. floor()
    // rounds down to a whole power of ten. Dividing by 4 first makes sure
    // at least 4 lines fit on the screen.
    const float exponent = std::floor(std::log10(clamped / 4.0F));
    return std::pow(10.0F, exponent);
}

} // namespace transport::core

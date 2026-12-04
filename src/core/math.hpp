#pragma once

#include <cmath>

namespace transport::core {

// A point or direction on the ground, in meters. x points east, y points north.
struct Vec2 {
    float x = 0.0F;
    float y = 0.0F;
};

// An axis-aligned box on the ground, in meters.
struct GroundBox {
    Vec2 min; // south-west corner
    Vec2 max; // north-east corner
};

// True when the boxes share some area, or touch.
[[nodiscard]] constexpr bool overlaps(const GroundBox& a, const GroundBox& b) {
    return a.min.x <= b.max.x && b.min.x <= a.max.x && a.min.y <= b.max.y && b.min.y <= a.max.y;
}

// Linear interpolation: t = 0 gives a, t = 1 gives b.
[[nodiscard]] constexpr float lerp(float a, float b, float t) {
    return a + ((b - a) * t);
}

[[nodiscard]] constexpr Vec2 lerp(Vec2 a, Vec2 b, float t) {
    return {lerp(a.x, b.x, t), lerp(a.y, b.y, t)};
}

[[nodiscard]] inline bool isFinite(Vec2 v) {
    return std::isfinite(v.x) && std::isfinite(v.y);
}

// Maps a ground point to raylib's 2D drawing space. raylib's y axis points
// DOWN the screen, but our y points north. Flipping y puts north at the top.
[[nodiscard]] constexpr Vec2 groundToDraw(Vec2 ground) {
    return {ground.x, -ground.y};
}

} // namespace transport::core

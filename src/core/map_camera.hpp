#pragma once

#include "core/math.hpp"

namespace transport::core {

// The map is flat and seen from straight above. So the camera only needs
// two numbers: the ground point at the screen center (its focus), and how
// many meters of ground fit from the top of the screen to the bottom (its
// view height). A small view height means we are zoomed in.

// The game opens showing about 30 km of ground top to bottom: roughly
// Gush Dan from Herzliya to Rishon LeZion.
inline constexpr float kViewDefaultHeight = 30000.0F;

// Zoom limits. 200 m shows a few street blocks. 500 km fits all of Israel,
// which is about 420 km from north to south.
inline constexpr float kViewMinHeight = 200.0F;
inline constexpr float kViewMaxHeight = 500000.0F;

// Applies a zoom input (positive zooms in) and keeps the view height in range.
// Each unit of zoom changes the view by a fixed fraction, so zoom feels the
// same whether you look at one street or the whole country.
[[nodiscard]] float applyZoom(float viewHeight, float zoomInput);

// How many screen pixels one meter of ground takes. raylib's Camera2D calls
// this number its "zoom". A zero or negative view height gives 0.
[[nodiscard]] float pixelsPerMeter(int screenHeightPixels, float viewHeight);

// The ground the camera sees: a box around `focus`. `aspect` is the window
// width divided by its height.
[[nodiscard]] GroundBox groundInView(Vec2 focus, float viewHeight, float aspect);

// The distance between the lines of the background grid, in meters. It is
// a power of ten (10 m, 100 m, 1 km, ...), picked so that about 4 to 40
// lines cross the screen from top to bottom at any zoom.
[[nodiscard]] float gridSpacing(float viewHeight);

} // namespace transport::core

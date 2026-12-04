#include "core/map_camera.hpp"

#include <doctest/doctest.h>

#include <limits>

using namespace transport::core;

TEST_CASE("zoom in shrinks the view and zoom out undoes it") {
    const float closer = applyZoom(10000.0F, 1.0F);
    CHECK(closer == doctest::Approx(8800.0F)); // 12% less ground
    CHECK(applyZoom(closer, -1.0F) == doctest::Approx(10000.0F));
    CHECK(applyZoom(10000.0F, 0.0F) == doctest::Approx(10000.0F));
}

TEST_CASE("zoom stays inside the limits") {
    CHECK(applyZoom(kViewMinHeight, 50.0F) == doctest::Approx(kViewMinHeight));
    CHECK(applyZoom(kViewMaxHeight, -50.0F) == doctest::Approx(kViewMaxHeight));
}

TEST_CASE("pixels per meter fits the view height on the screen") {
    CHECK(pixelsPerMeter(800, 400.0F) == doctest::Approx(2.0F));
    CHECK(pixelsPerMeter(800, 0.0F) == 0.0F);
    CHECK(pixelsPerMeter(800, -5.0F) == 0.0F);
    CHECK(pixelsPerMeter(800, std::numeric_limits<float>::quiet_NaN()) == 0.0F);
}

TEST_CASE("the ground in view is centered on the focus") {
    const GroundBox box = groundInView({100.0F, -50.0F}, 200.0F, 1.5F);
    CHECK(box.min.x == doctest::Approx(-50.0F)); // half width = 100 * 1.5 = 150
    CHECK(box.max.x == doctest::Approx(250.0F));
    CHECK(box.min.y == doctest::Approx(-150.0F));
    CHECK(box.max.y == doctest::Approx(50.0F));
}

TEST_CASE("the grid spacing is a power of ten with 4 to 40 lines on screen") {
    CHECK(gridSpacing(30000.0F) == doctest::Approx(1000.0F));
    CHECK(gridSpacing(200.0F) == doctest::Approx(10.0F));
    CHECK(gridSpacing(400.0F) == doctest::Approx(100.0F));
    CHECK(gridSpacing(500000.0F) == doctest::Approx(100000.0F));
    for (float view = kViewMinHeight; view <= kViewMaxHeight; view *= 1.7F) {
        const float lines = view / gridSpacing(view);
        CHECK(lines >= 4.0F);
        CHECK(lines < 40.0F + 1e-3F);
    }
}

TEST_CASE("ground points flip y for drawing, so north is up") {
    constexpr Vec2 drawn = groundToDraw({3.0F, 4.0F});
    CHECK(drawn.x == 3.0F);
    CHECK(drawn.y == -4.0F);
}

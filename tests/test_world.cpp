#include "core/world.hpp"

#include <doctest/doctest.h>

using namespace transport::core;

TEST_CASE("a new world starts healthy at the origin") {
    const World world;
    CHECK(world.tick() == 0);
    CHECK(world.cameraFocus().x == 0.0F);
    CHECK(world.cameraFocus().y == 0.0F);
    CHECK(world.viewHeight() == kViewDefaultHeight);
    CHECK(world.checkInvariants().empty());
}

TEST_CASE("panning east moves the focus east and keeps the last state") {
    World world;
    world.update({.panX = 1.0F});
    CHECK(world.tick() == 1);
    CHECK(world.cameraFocus().x > 0.0F);
    CHECK(world.cameraFocus().y == 0.0F);
    CHECK(world.previousCameraFocus().x == 0.0F);
}

TEST_CASE("the focus never leaves the area") {
    World world;
    for (int i = 0; i < 10000; ++i) {
        world.update({.panX = 1.0F, .panY = -1.0F, .zoom = -1.0F});
    }
    CHECK(world.cameraFocus().x == world.areaMax().x);
    CHECK(world.cameraFocus().y == world.areaMin().y);
    CHECK(world.viewHeight() == kViewMaxHeight);
    CHECK(world.checkInvariants().empty());
}

TEST_CASE("pan input beyond -1..1 is clamped") {
    World fast;
    World normal;
    fast.update({.panX = 50.0F});
    normal.update({.panX = 1.0F});
    CHECK(fast.cameraFocus().x == normal.cameraFocus().x);
}

TEST_CASE("placeStartCamera reports only the values it had to change") {
    World world;
    const StartCameraClamps none = placeStartCamera(world, Vec2{1000.0F, -2000.0F}, 5000.0F);
    CHECK_FALSE(none.focus);
    CHECK_FALSE(none.viewHeight);
    CHECK(world.cameraFocus().x == 1000.0F);
    CHECK(world.viewHeight() == 5000.0F);
    // The jump is instant: no glide from the old place.
    CHECK(world.previousCameraFocus().x == 1000.0F);
    CHECK(world.previousViewHeight() == 5000.0F);

    const StartCameraClamps both = placeStartCamera(world, Vec2{1e9F, 0.0F}, 1.0F);
    REQUIRE(both.focus);
    CHECK(both.focus->x == world.areaMax().x);
    REQUIRE(both.viewHeight);
    CHECK(*both.viewHeight == kViewMinHeight);
}

TEST_CASE("placeStartCamera with no options keeps the normal start") {
    World world;
    const StartCameraClamps clamps = placeStartCamera(world, std::nullopt, std::nullopt);
    CHECK_FALSE(clamps.focus);
    CHECK_FALSE(clamps.viewHeight);
    CHECK(world.viewHeight() == kViewDefaultHeight);
}

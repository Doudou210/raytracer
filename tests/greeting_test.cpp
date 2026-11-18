#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include "raytracer/greeting.hpp"

TEST_CASE("The demo greets the world") {
    CHECK(raytracer::greeting() == "Hello, World!");
}

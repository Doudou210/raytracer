#include <doctest/doctest.h>

#include "../src/vector.h"

TEST_CASE("Adding two vectors adds their coordinates") {
    const Vector first(3, 4, 0);
    const Vector second(4, -3, 0);
    const Vector result = first.add(second);

    CHECK(result.x() == 7);
    CHECK(result.y() == 1);
    CHECK(result.z() == 0);
}


#include <catch2/catch_test_macros.hpp>

#include "RandomGenerator.hpp"

constexpr const char* fileTag = "[util]";

TEST_CASE("RandomGenerator picks A choice when p(A) = 1", fileTag)
{
    CHECK(Util::MakeRandomChoice(1.0, true, false));
}
TEST_CASE("RandomGenerator picks B choice when p(A) = 0", fileTag)
{
    CHECK(!Util::MakeRandomChoice(.0, true, false));
}

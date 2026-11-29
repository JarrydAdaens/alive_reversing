#include "../data_conversion/relive_tlvs_conversion.hpp"

#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

TEST(WellMovieConversion, ResolvesEachOddyseeDestinationAndRoundTripsIt)
{
    AO::Path_WellExpress original{};
    original.mOffLevelOrDestX.level = AO::LevelIds::eLines_2;
    original.mOnDestLevel = AO::LevelIds::eDesert_8;
    original.mMovieId = 8;

    const auto well = relive::Path_WellExpress_Converter::From(original, Guid{});
    EXPECT_EQ(well.mMovie1, "L1P1P2.DDV");
    ASSERT_TRUE(well.mOnMovies.has_value());
    EXPECT_EQ(well.mOnMovies->front(), "SCRAB.DDV");

    nlohmann::json path = well;
    const auto restored = path.get<relive::Path_WellExpress>();
    EXPECT_EQ(restored.mOnMovies, well.mOnMovies);

    path.erase("on_movies");
    const auto legacy = path.get<relive::Path_WellExpress>();
    EXPECT_FALSE(legacy.mOnMovies.has_value());
    EXPECT_EQ(legacy.mMovie1, well.mMovie1);
}

/// @file
/// @brief Tests sysgfx/sub_bitmap.hpp.

#include <gtest/gtest.h>
#include <tr/sysgfx/bitmap.hpp>
#include <tr/sysgfx/pixel_iterator.hpp>
#include <tr/sysgfx/pixel_proxy.hpp>
#include <tr/sysgfx/sub_bitmap.hpp>

using rgba8 = tr::rgba<tr::u8>;
namespace rs = std::ranges;
namespace vs = std::views;

//

/// @brief Tests whether a default-constructed sub-bitmap is empty.
TEST(SubBitmapTest, DefaultConstructsEmpty)
{
	const tr::sub_bitmap empty;
	EXPECT_TRUE(empty.empty());
	EXPECT_EQ(empty.begin(), empty.end());
	EXPECT_EQ(empty.size(), glm::ivec2(0, 0));
	EXPECT_EQ(empty.data(), nullptr);
}

/// @brief Tests whether a sub-bitmap accesses elements.
TEST(SubBitmapTest, AccessesElements)
{
	const tr::bitmap bitmap{tr::create_checkerboard({16, 16})};
	const tr::sub_bitmap sub_bitmap{bitmap.sub({4, 4, 8, 8})};
	EXPECT_FALSE(sub_bitmap.empty());
	EXPECT_EQ(sub_bitmap.size(), glm::ivec2(8, 8));

	EXPECT_TRUE(rs::all_of(vs::enumerate(sub_bitmap), [](std::tuple<std::size_t, tr::const_pixel_proxy> value) {
		const auto& [index, pixel]{value};
		return rgba8(pixel) == ((index % 8 >= 4) ^ (index / 8 >= 4) ? rgba8{255, 0, 255, 255} : rgba8{0, 0, 0, 255});
	}));

	for (int i = 0; i < 8; ++i) {
		for (int j = 0; j < 8; ++j) {
			EXPECT_TRUE(rgba8(sub_bitmap[i, j]) == ((i >= 4) ^ (j >= 4) ? rgba8{255, 0, 255, 255} : rgba8{0, 0, 0, 255}));
		}
	}
}

/// @brief Tests whether a sub-bitmap can return a sub-bitmap of itself.
TEST(SubBitmapTest, ReturnsSubBitmap)
{
	constexpr tr::rectangle<int> outer_region{128, 128, 128, 128};
	constexpr tr::rectangle<int> inner_region{192, 192, 64, 64};
	constexpr rgba8 outer_region_color{255, 0, 0, 255};
	constexpr rgba8 inner_region_color{255, 255, 0, 255};

	tr::bitmap bitmap{{256, 256}};
	bitmap.fill(outer_region, outer_region_color);
	bitmap.fill(inner_region, inner_region_color);

	const tr::sub_bitmap outer_sub_bitmap{bitmap.sub(outer_region)};
	const tr::sub_bitmap inner_sub_bitmap{outer_sub_bitmap.sub({{64, 64}, inner_region.size})};
	EXPECT_FALSE(inner_sub_bitmap.empty());
	EXPECT_EQ(inner_sub_bitmap.size(), inner_region.size);
	EXPECT_EQ(inner_sub_bitmap.pitch(), outer_sub_bitmap.pitch());
	EXPECT_EQ(inner_sub_bitmap.format(), outer_sub_bitmap.format());
	EXPECT_TRUE(rs::all_of(inner_sub_bitmap, [&](rgba8 color) { return color == inner_region_color; }));
}
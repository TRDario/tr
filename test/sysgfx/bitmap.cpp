/// @file
/// @brief Tests sysgfx/bitmap.hpp.

#include <gtest/gtest.h>
#include <tr/sysgfx/bitmap.hpp>
#include <tr/sysgfx/pixel_iterator.hpp>
#include <tr/sysgfx/pixel_proxy.hpp>
#include <tr/sysgfx/sub_bitmap.hpp>
#include <tr/utility/temporary_file.hpp>

using rgba8 = tr::rgba<tr::u8>;
namespace rs = std::ranges;
namespace vs = std::views;

//

/// @brief Tests whether a default-constructed bitmap is empty.
TEST(BitmapTest, DefaultConstructsEmpty)
{
	const tr::bitmap empty;
	EXPECT_TRUE(empty.empty());
	EXPECT_EQ(empty.begin(), empty.end());
	EXPECT_EQ(empty.size(), glm::ivec2(0, 0));
	EXPECT_EQ(empty.data(), nullptr);
}

/// @brief Tests whether a sized bitmap constructs properly.
TEST(BitmapTest, ConstructsSized)
{
	const tr::bitmap sized{{256, 256}, tr::pixel_format::r8};
	EXPECT_FALSE(sized.empty());
	EXPECT_EQ(rs::distance(sized.begin(), sized.end()), 256 * 256);
	EXPECT_EQ(sized.size(), glm::ivec2(256, 256));
	EXPECT_EQ(sized.format(), tr::pixel_format::r8);
}

/// @brief Tests whether a non-owning bitmap constructs properly.
TEST(BitmapTest, ConstructsNonOwning)
{
	std::array<tr::u8, 12> data{255, 127, 0, 64, 127, 255, 127, 0, 255, 0, 127, 255};
	const tr::bitmap non_owning{reinterpret_cast<std::byte*>(data.data()), 6, glm::vec2{2, 2}, tr::pixel_format::rgb24};
	EXPECT_FALSE(non_owning.empty());
	ASSERT_EQ(non_owning.size(), glm::ivec2(2, 2));
	EXPECT_EQ(non_owning.pitch(), 6);
	EXPECT_EQ(non_owning.format(), tr::pixel_format::rgb24);
	EXPECT_EQ(rgba8(non_owning[0, 0]), rgba8(255, 127, 0, 255));
	EXPECT_EQ(rgba8(non_owning[1, 0]), rgba8(64, 127, 255, 255));
	EXPECT_EQ(rgba8(non_owning[0, 1]), rgba8(127, 0, 255, 255));
	EXPECT_EQ(rgba8(non_owning[1, 1]), rgba8(0, 127, 255, 255));
}

/// @brief Tests whether a checkerboard bitmap constructs properly.
TEST(BitmapTest, ConstructsCheckerboard)
{
	constexpr rgba8 black{0, 0, 0, 255};
	constexpr rgba8 magenta{255, 0, 255, 255};

	const tr::bitmap first{tr::create_checkerboard({16, 16})};
	EXPECT_FALSE(first.empty());
	ASSERT_EQ(first.size(), glm::ivec2(16, 16));
	EXPECT_EQ(rgba8(first[7, 7]), black);
	EXPECT_EQ(rgba8(first[8, 7]), magenta);
	EXPECT_EQ(rgba8(first[7, 8]), magenta);
	EXPECT_EQ(rgba8(first[8, 8]), black);

	const tr::bitmap second{tr::create_checkerboard({15, 7})};
	EXPECT_FALSE(second.empty());
	ASSERT_EQ(second.size(), glm::ivec2(15, 7));
	EXPECT_EQ(rgba8(second[6, 2]), black);
	EXPECT_EQ(rgba8(second[7, 2]), magenta);
	EXPECT_EQ(rgba8(second[6, 3]), magenta);
	EXPECT_EQ(rgba8(second[7, 3]), black);
}

/// @brief Tests whether a cloned bitmap constructs properly.
TEST(BitmapTest, Clones)
{
	using tr::rgba;
	using tr::u8;

	tr::bitmap original{{256, 256}, tr::pixel_format::rgba32};
	original.fill(tr::rectangle{128, 128}, {255, 127, 0, 255});
	ASSERT_EQ(rgba8(original[0, 0]), rgba8(255, 127, 0, 255));
	ASSERT_EQ(rgba8(original[255, 255]), rgba8(0, 0, 0, 0));

	const tr::bitmap cloned{original, tr::pixel_format::rgb24};
	EXPECT_EQ(original.size(), cloned.size());
	EXPECT_EQ(cloned.format(), tr::pixel_format::rgb24);
	EXPECT_EQ(rgba8(cloned[0, 0]), rgba8(255, 127, 0, 255));
	EXPECT_EQ(rgba8(cloned[255, 255]), rgba8(0, 0, 0, 255));

	const tr::bitmap sub_cloned{original.sub(tr::rectangle{129, 129})};
	EXPECT_EQ(sub_cloned.size(), (glm::ivec2{129, 129}));
	EXPECT_EQ(sub_cloned.format(), tr::pixel_format::rgba32);
	EXPECT_EQ(rgba8(sub_cloned[0, 0]), rgba8(255, 127, 0, 255));
	EXPECT_EQ(rgba8(sub_cloned[128, 128]), rgba8(0, 0, 0, 0));
}

/// @brief Tests whether moving leaves the right-hand bitmap empty.
TEST(BitmapTest, MoveLeavesRhsEmpty)
{
	tr::bitmap first{{256, 256}};
	ASSERT_FALSE(first.empty());

	tr::bitmap second{std::move(first)};
	EXPECT_TRUE(first.empty());
	EXPECT_FALSE(second.empty());
	EXPECT_EQ(second.size(), glm::ivec2(256, 256));

	first = std::move(second);
	EXPECT_FALSE(first.empty());
	EXPECT_TRUE(second.empty());
}

/// @brief Tests whether a bitmap can be blitted to.
TEST(BitmapTest, Blits)
{
	std::array<tr::u8, 12> data{255, 127, 0, 64, 127, 255, 127, 0, 255, 0, 127, 255};
	const tr::bitmap source{reinterpret_cast<std::byte*>(data.data()), 6, glm::vec2{2, 2}, tr::pixel_format::rgb24};

	tr::bitmap destination{{16, 16}};
	ASSERT_TRUE(rs::all_of(destination, [](rgba8 value) { return value == rgba8{0, 0, 0, 0}; }));

	destination.blit({0, 0}, tr::sub_bitmap{});
	destination.blit({4, 4}, source);
	EXPECT_TRUE(rs::all_of(vs::enumerate(destination), [&](std::tuple<std::size_t, rgba8> value) {
		const auto& [index, color]{value};
		if (index / 16 >= 4 && index / 16 < 6 && index % 16 >= 4 && index % 16 < 6) {
			return color == rgba8(*(source.begin() + glm::ivec2{index % 16 - 4, index / 16 - 4}));
		}
		else {
			return color == rgba8{0, 0, 0, 0};
		}
	}));
}

/// @brief Tests whether a region of a bitmap can be filled.
TEST(BitmapTest, Fills)
{
	tr::bitmap filled{{256, 256}};
	ASSERT_TRUE(rs::all_of(filled, [](rgba8 value) { return value == rgba8{0, 0, 0, 0}; }));

	filled.fill(tr::rectangle{0, 0, 0, 0}, rgba8{255, 0, 0, 255});
	filled.fill(tr::rectangle{64, 64, 64, 64}, rgba8{255, 0, 0, 255});
	EXPECT_TRUE(rs::all_of(vs::enumerate(filled), [](std::tuple<std::size_t, rgba8> value) {
		const auto& [index, color]{value};
		if (index / 256 >= 64 && index / 256 < 128 && index % 256 >= 64 && index % 256 < 128) {
			return color == rgba8{255, 0, 0, 255};
		}
		else {
			return color == rgba8{0, 0, 0, 0};
		}
	}));
}

/// @brief Tests whether a bitmap can return a sub-bitmap of itself.
TEST(BitmapTest, ReturnsSubBitmap)
{
	constexpr tr::rectangle<int> region{128, 128, 128, 128};
	constexpr rgba8 region_color{255, 0, 0, 255};

	tr::bitmap bitmap{{256, 256}};
	bitmap.fill(region, region_color);

	const tr::sub_bitmap sub_bitmap{bitmap.sub(region)};
	EXPECT_FALSE(sub_bitmap.empty());
	EXPECT_EQ(sub_bitmap.size(), region.size);
	EXPECT_EQ(bitmap.pitch(), sub_bitmap.pitch());
	EXPECT_EQ(bitmap.format(), sub_bitmap.format());
	EXPECT_TRUE(rs::all_of(sub_bitmap, [&](rgba8 color) { return color == region_color; }));
}

/// @brief Tests whether bitmaps can be saved and loaded from file.
TEST(BitmapTest, SavesAndLoads)
{
	const tr::temporary_file file{"BitmapTest_SavesAndLoads", ".png"};

	std::array<tr::u8, 12> data{255, 127, 0, 64, 127, 255, 127, 0, 255, 0, 127, 255};
	const tr::bitmap source{reinterpret_cast<std::byte*>(data.data()), 6, glm::vec2{2, 2}, tr::pixel_format::rgb24};
	source.save(file.path());
	ASSERT_TRUE(std::filesystem::exists(file.path()));

	const tr::bitmap loaded{tr::load_bitmap_file(file.path())};
	EXPECT_TRUE(rs::all_of(vs::zip(source, loaded), [](std::tuple<tr::const_pixel_proxy, tr::const_pixel_proxy> value) {
		return rgba8(std::get<0>(value)) == rgba8(std::get<1>(value));
	}));
}

/// @brief Tests whether a bitmap can be loaded from an embedded file.
TEST(BitmapTest, LoadsEmbeddedFile)
{
	// 4x4 red-yellow checkerboard texture encoded as PNG.
	constexpr std::array<tr::u8, 201> png_data{
		0x89, 0x50, 0x4e, 0x47, 0x0d, 0x0a, 0x1a, 0x0a, 0x00, 0x00, 0x00, 0x0d, 0x49, 0x48, 0x44, 0x52, 0x00, 0x00, 0x00, 0x04, 0x00,
		0x00, 0x00, 0x04, 0x08, 0x02, 0x00, 0x00, 0x00, 0x26, 0x93, 0x09, 0x29, 0x00, 0x00, 0x00, 0x01, 0x73, 0x52, 0x47, 0x42, 0x01,
		0xd9, 0xc9, 0x2c, 0x7f, 0x00, 0x00, 0x00, 0x04, 0x67, 0x41, 0x4d, 0x41, 0x00, 0x00, 0xb1, 0x8f, 0x0b, 0xfc, 0x61, 0x05, 0x00,
		0x00, 0x00, 0x20, 0x63, 0x48, 0x52, 0x4d, 0x00, 0x00, 0x7a, 0x26, 0x00, 0x00, 0x80, 0x84, 0x00, 0x00, 0xfa, 0x00, 0x00, 0x00,
		0x80, 0xe8, 0x00, 0x00, 0x75, 0x30, 0x00, 0x00, 0xea, 0x60, 0x00, 0x00, 0x3a, 0x98, 0x00, 0x00, 0x17, 0x70, 0x9c, 0xba, 0x51,
		0x3c, 0x00, 0x00, 0x00, 0x09, 0x70, 0x48, 0x59, 0x73, 0x00, 0x00, 0x2e, 0x23, 0x00, 0x00, 0x2e, 0x23, 0x01, 0x78, 0xa5, 0x3f,
		0x76, 0x00, 0x00, 0x00, 0x07, 0x74, 0x49, 0x4d, 0x45, 0x07, 0xea, 0x0c, 0x18, 0x07, 0x25, 0x1a, 0x3b, 0x88, 0x3f, 0x2d, 0x00,
		0x00, 0x00, 0x1f, 0x49, 0x44, 0x41, 0x54, 0x08, 0xd7, 0x63, 0xfc, 0xcf, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xf0, 0x9f, 0x81, 0x81,
		0x81, 0x81, 0x89, 0x01, 0x09, 0xb0, 0x40, 0xc4, 0x18, 0x18, 0x31, 0x64, 0x00, 0x77, 0xd3, 0x03, 0x08, 0xf7, 0x89, 0x8d, 0xa1,
		0x00, 0x00, 0x00, 0x00, 0x49, 0x45, 0x4e, 0x44, 0xae, 0x42, 0x60, 0x82,
	};

	const tr::bitmap loaded{tr::load_embedded_bitmap(png_data)};
	EXPECT_FALSE(loaded.empty());
	EXPECT_EQ(loaded.size(), glm::ivec2(4, 4));
	EXPECT_EQ(rgba8(loaded[0, 0]), rgba8(255, 0, 0, 255));
	EXPECT_EQ(rgba8(loaded[{0, 0}]), rgba8(255, 0, 0, 255));
	EXPECT_EQ(rgba8(loaded[3, 0]), rgba8(255, 255, 0, 255));
	EXPECT_EQ(rgba8(loaded[{3, 0}]), rgba8(255, 255, 0, 255));
}
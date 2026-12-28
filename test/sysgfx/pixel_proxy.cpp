/// @file
/// @brief Tests sysgfx/pixel_proxy.hpp.

#include <gtest/gtest.h>
#include <tr/sysgfx/bitmap.hpp>
#include <tr/sysgfx/pixel_iterator.hpp>
#include <tr/sysgfx/pixel_proxy.hpp>

using rgba8 = tr::rgba<tr::u8>;

//

/// @brief Test fixture used to test pixel proxies.
class PixelProxyTest : public testing::Test
{
  protected:
	/// @brief 2x2 8-bit RGB bitmap pixel data padded with a pitch of 8 bytes.
	std::array<tr::u8, 16> data{255, 127, 0, 64, 127, 255, 0, 0, 127, 0, 255, 0, 127, 255, 0, 0};

	/// @brief Bitmap used for the pixel proxy tests.
	tr::bitmap bitmap{reinterpret_cast<std::byte*>(data.data()), 8, glm::ivec2{2, 2}, tr::pixel_format::rgb24};
};

//

/// @brief Tests whether a pixel proxy points to a pixel in the bitmap and matches the bitmap's format.
TEST_F(PixelProxyTest, PointsToPixel)
{
	const tr::pixel_proxy first{bitmap[0, 0]};
	EXPECT_EQ(first.data(), bitmap.data());
	EXPECT_EQ(first.format(), bitmap.format());

	const tr::const_pixel_proxy second{bitmap[1, 1]};
	EXPECT_EQ(second.data(), bitmap.data() + 11);
	EXPECT_EQ(second.format(), bitmap.format());
}

/// @brief Tests whether a pixel proxy correctly converts to a color value.
TEST_F(PixelProxyTest, ConvertsToValue)
{
	EXPECT_EQ(rgba8(bitmap[0, 0]), rgba8(255, 127, 0, 255));
	EXPECT_EQ(rgba8(bitmap[1, 0]), rgba8(64, 127, 255, 255));
	EXPECT_EQ(rgba8(bitmap[0, 1]), rgba8(127, 0, 255, 255));
	EXPECT_EQ(rgba8(bitmap[1, 1]), rgba8(0, 127, 255, 255));
}

/// @brief Tests whether a pixel proxy correctly sets the pixel's color value.
TEST_F(PixelProxyTest, SetsValue)
{
	bitmap[0, 0] = rgba8{1, 2, 3, 4};
	EXPECT_EQ(rgba8(bitmap[0, 0]), rgba8(1, 2, 3, 255));
}
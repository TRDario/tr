/// @file
/// @brief Tests sysgfx/pixel_format.hpp.

#include <gtest/gtest.h>
#include <tr/sysgfx/pixel_format.hpp>

//

/// @brief Tests whether `tr::pixel_bytes` correctly returns the number of bytes for a pixel of each pixel format.
TEST(PixelFormatTest, GetsPixelBytes)
{
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::r8), 1);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::index8), 1);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::rgb_p332), 1);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::xrgb_p4444), 2);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::xbgr_p4444), 2);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::xrgb_p1555), 2);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::xbgr_p1555), 2);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::argb_p4444), 2);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::rgba_p4444), 2);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::abgr_p4444), 2);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::bgra_p4444), 2);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::argb_p1555), 2);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::rgba_p5551), 2);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::abgr_p1555), 2);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::bgra_p5551), 2);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::rgb_p565), 2);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::bgr_p565), 2);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::rgb24), 3);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::bgr24), 3);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::bgrx32), 4);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::xbgr32), 4);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::rgbx32), 4);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::xrgb32), 4);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::bgra32), 4);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::abgr32), 4);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::rgba32), 4);
	EXPECT_EQ(tr::pixel_bytes(tr::pixel_format::argb32), 4);
}
/// @file
/// @brief Tests sysgfx/pixel_iterator.hpp.

#include <gtest/gtest.h>
#include <tr/sysgfx/bitmap.hpp>
#include <tr/sysgfx/pixel_iterator.hpp>
#include <tr/sysgfx/pixel_proxy.hpp>

using rgba8 = tr::rgba<tr::u8>;
namespace rs = std::ranges;

//

/// @brief Test fixture used to test pixel iterators.
class PixelIteratorTest : public testing::Test
{
  protected:
	/// @brief 2x2 8-bit RGB bitmap pixel data padded with a pitch of 8 bytes.
	std::array<tr::u8, 16> data{255, 127, 0, 64, 127, 255, 0, 0, 127, 0, 255, 0, 127, 255, 0, 0};

	/// @brief Equivalent pixel data to `data`.
	std::array<rgba8, 4> pixels{{{255, 127, 0, 255}, {64, 127, 255, 255}, {127, 0, 255, 255}, {0, 127, 255, 255}}};

	/// @brief Bitmap used for the pixel proxy tests.
	tr::bitmap bitmap{reinterpret_cast<std::byte*>(data.data()), 8, glm::ivec2{2, 2}, tr::pixel_format::rgb24};
};

//

/// @brief Tests whether a bitmap can be iterated through forwards.
TEST_F(PixelIteratorTest, IteratesForwards)
{
	tr::pixel_iterator it{bitmap.begin()};
	tr::const_pixel_iterator cit{bitmap.cbegin()};
	std::array<rgba8, 4>::iterator pit{pixels.begin()};
	while (pit != pixels.end()) {
		EXPECT_EQ(rgba8(*it), *pit);
		EXPECT_EQ(rgba8(*cit), *pit);
		++it, ++cit, ++pit;
	}
	EXPECT_EQ(it, bitmap.end());
	EXPECT_EQ(cit, bitmap.end());
}

/// @brief Tests whether a bitmap can be iterated through backwards.
TEST_F(PixelIteratorTest, IteratesBackwards)
{
	tr::pixel_iterator it{bitmap.end()};
	tr::const_pixel_iterator cit{bitmap.cend()};
	std::array<rgba8, 4>::iterator pit{pixels.end()};
	while (pit != pixels.begin()) {
		EXPECT_EQ(rgba8(*rs::prev(it)), *rs::prev(pit));
		EXPECT_EQ(rgba8(*rs::prev(cit)), *rs::prev(pit));
		--it, --cit, --pit;
	}
	EXPECT_EQ(it, bitmap.begin());
	EXPECT_EQ(cit, bitmap.begin());
}

/// @brief Tests whether pixel iterators can be advanced multiple steps.
TEST_F(PixelIteratorTest, Advances)
{
	tr::pixel_iterator it{bitmap.begin()};
	tr::pixel_iterator cit{bitmap.begin()};
	ASSERT_EQ(rs::distance(bitmap.begin(), it), 0);
	ASSERT_EQ(rs::distance(bitmap.begin(), cit), 0);
	ASSERT_EQ(it.position(), glm::ivec2(0, 0));
	ASSERT_EQ(cit.position(), glm::ivec2(0, 0));
	ASSERT_EQ(rgba8(*it), pixels[0]);
	ASSERT_EQ(rgba8(*cit), pixels[0]);

	it += 2, cit += 2;
	EXPECT_EQ(rs::distance(bitmap.begin(), it), 2);
	EXPECT_EQ(it.position(), glm::ivec2(0, 1));
	EXPECT_EQ(rgba8(*it), pixels[2]);
	EXPECT_GT(it, bitmap.begin());
	EXPECT_GT(cit, bitmap.begin());
	EXPECT_LT(it, bitmap.end());
	EXPECT_LT(cit, bitmap.end());

	it -= 2, cit -= 2;
	EXPECT_EQ(rs::distance(bitmap.begin(), it), 0);
	EXPECT_EQ(rs::distance(bitmap.begin(), cit), 0);

	it += glm::ivec2{1, 1}, cit += glm::ivec2{1, 1};
	EXPECT_EQ(rs::distance(bitmap.begin(), it), 3);
	EXPECT_EQ(rs::distance(bitmap.begin(), cit), 3);
	EXPECT_EQ(it.position(), glm::ivec2(1, 1));
	EXPECT_EQ(cit.position(), glm::ivec2(1, 1));
	EXPECT_EQ(rgba8(*it), pixels[3]);
	EXPECT_EQ(rgba8(*cit), pixels[3]);

	it -= glm::ivec2{0, 1}, cit -= glm::ivec2{0, 1};
	EXPECT_EQ(rs::distance(bitmap.begin(), it), 1);
	EXPECT_EQ(rs::distance(bitmap.begin(), cit), 1);
	EXPECT_EQ(it.position(), glm::ivec2(1, 0));
	EXPECT_EQ(cit.position(), glm::ivec2(1, 0));
	EXPECT_EQ(rgba8(*it), pixels[1]);
	EXPECT_EQ(rgba8(*cit), pixels[1]);
}
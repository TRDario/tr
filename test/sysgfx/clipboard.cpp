/// @file
/// @brief Tests sysgfx/clipboard.hpp

#include "application_test.hpp"
#include <gtest/gtest.h>
#include <tr/sysgfx/clipboard.hpp>

//

/// @brief Tests whether clipboard text can be set and gotten.
TR_APPLICATION_TEST(ClipboardTest, SetsAndGetsClipboardText)
{
	tr::set_clipboard_text("");
	EXPECT_TRUE(tr::clipboard_empty());
	EXPECT_TRUE(tr::clipboard_text().empty());

	tr::set_clipboard_text("Foo Bar Baz");
	EXPECT_FALSE(tr::clipboard_empty());
	EXPECT_EQ(tr::clipboard_text(), "Foo Bar Baz");
}
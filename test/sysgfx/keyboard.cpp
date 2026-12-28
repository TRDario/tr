/// @file
/// @brief Tests sysgfx/keyboard.hpp.

#include "application_test.hpp"
#include <gtest/gtest.h>
#include <tr/sysgfx/keyboard.hpp>
#include <tr/utility/hash_concepts.hpp>

using namespace tr::keyboard_literals;

//

/// @brief Tests whether tr::scancode is hashable.
static_assert(tr::hash_keylike<tr::scancode, tr::scancode, std::hash<tr::scancode>, std::equal_to<tr::scancode>>,
			  "tr::scancode should be hashable, but isn't!");

/// @brief Tests whether tr::keycode is hashable.
static_assert(tr::hash_keylike<tr::keycode, tr::keycode, std::hash<tr::keycode>, std::equal_to<tr::keycode>>,
			  "tr::keycode should be hashable, but isn't!");

//

/// @brief Tests whether a string converts properly to a scancode.
static_assert(tr::to_scancode("A") == tr::scancode::a, "tr::to_scancode(\"A\") should return tr::scancode::a, but doesn't!");

/// @brief Tests whether a string converts properly to a scancode.
static_assert(tr::to_scancode("0") == tr::scancode::top_row_0,
			  "tr::to_scancode(\"0\") should return tr::scancode::top_row_0, but doesn't!");

/// @brief Tests whether a string converts properly to a scancode.
static_assert(tr::to_scancode("Delete") == tr::scancode::delete_,
			  "tr::to_scancode(\"Delete\") should return tr::scancode::delete_, but doesn't!");

/// @brief Tests whether an invalid string converts properly to tr::scancode::unknown.
static_assert(tr::to_scancode("") == tr::scancode::unknown, "tr::to_scancode(\"\") should return tr::scancode::unknown, but doesn't!");

/// @brief Tests whether an invalid string converts properly to tr::scancode::unknown.
static_assert(tr::to_scancode("foobar") == tr::scancode::unknown,
			  "tr::to_scancode(\"foobar\") should return tr::scancode::unknown, but doesn't!");

/// @brief Tests whether a string converts properly to a scancode.
static_assert("A"_scan == tr::scancode::a, "\"A\"_scan should return tr::scancode::a, but doesn't!");

/// @brief Tests whether a string converts properly to a scancode.
static_assert("0"_scan == tr::scancode::top_row_0, "\"0\"_scan should return tr::scancode::top_row_0, but doesn't!");

/// @brief Tests whether a string converts properly to a scancode.
static_assert("Delete"_scan == tr::scancode::delete_, "\"Delete\"_scan should return tr::scancode::delete_, but doesn't!");

//

/// @brief Tests whether a string converts properly to a keycode.
static_assert(tr::to_keycode("A") == tr::keycode{'a'}, "tr::to_keycode(\"A\") should return tr::keycode{'a'}, but doesn't!");

/// @brief Tests whether a string converts properly to a keycode.
static_assert(tr::to_keycode("Č") == tr::keycode{u'č'}, "tr::to_keycode(\"Č\") should return tr::keycode{'č'}, but doesn't!");

/// @brief Tests whether a string converts properly to a keycode.
static_assert(tr::to_keycode("Left") == tr::keycode::left, "tr::to_keycode(\"Left\") should return tr::keycode::left, but doesn't!");

/// @brief Tests whether an invalid string converts properly to tr::keycode::unknown.
static_assert(tr::to_keycode("") == tr::keycode::unknown, "tr::keycode(\"\") should return tr::keycode::unknown, but doesn't!");

/// @brief Tests whether an invalid string converts properly to tr::keycode::unknown.
static_assert(tr::to_keycode("foobar") == tr::keycode::unknown, "tr::keycode(\"foobar\") should return tr::keycode::unknown, but doesn't!");

/// @brief Tests whether a string converts properly to a keycode.
static_assert("A"_key == tr::keycode{'a'}, "\"A\"_key should return tr::keycode{'a'}, but doesn't!");

/// @brief Tests whether a string converts properly to a keycode.
static_assert("Č"_key == tr::keycode{u'č'}, "\"Č\"_key should return tr::keycode{'č'}, but doesn't!");

/// @brief Tests whether a string converts properly to a keycode.
static_assert("Left"_key == tr::keycode::left, "\"Left\"_key should return tr::keycode::left, but doesn't!");

//

/// @brief Tests whether scancode and keycode name are obtainable.
TR_APPLICATION_TEST(KeyboardTest, GetsCodeName)
{
	EXPECT_EQ(tr::name(tr::scancode::a), "A");
	EXPECT_EQ(tr::name(tr::scancode::top_row_0), "0");
	EXPECT_EQ(tr::name(tr::scancode::escape), "Escape");
	EXPECT_EQ(tr::name(tr::scancode::delete_), "Delete");
	EXPECT_EQ(tr::name(tr::scancode::unknown), "");
	EXPECT_EQ(tr::localized_name(tr::scancode::escape), "Escape");
	EXPECT_EQ(tr::localized_name(tr::scancode::delete_), "Delete");
	EXPECT_EQ(tr::name(tr::keycode{'a'}), "A");
	EXPECT_EQ(tr::name(tr::keycode{0x010D}), "č");
	EXPECT_EQ(tr::name(tr::keycode::left), "Left");
}

/// @brief Tests whether scancodes and keycodes are formattable.
TR_APPLICATION_TEST(KeyboardTest, FormatsCode)
{
	EXPECT_EQ(std::format("{}", tr::scancode::a), "A");
	EXPECT_EQ(std::format("{}", tr::scancode::top_row_0), "0");
	EXPECT_EQ(std::format("{}", tr::scancode::escape), "Escape");
	EXPECT_EQ(std::format("{}", tr::scancode::delete_), "Delete");
	EXPECT_EQ(std::format("{}", tr::scancode::unknown), "");
	EXPECT_EQ(std::format("{:L}", tr::scancode::escape), "Escape");
	EXPECT_EQ(std::format("{:L}", tr::scancode::delete_), "Delete");
	EXPECT_EQ(std::format("{}", tr::keycode{'a'}), "A");
	EXPECT_EQ(std::format("{}", tr::keycode{0x010D}), "č");
	EXPECT_EQ(std::format("{}", tr::keycode::left), "Left");
}
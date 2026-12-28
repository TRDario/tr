/// @file
/// @brief Tests utility/unicode.hpp.

#include <gtest/gtest.h>
#include <tr/utility/unicode.hpp>

//

/// @brief Tests whether a code-point case folds successfully.
static_assert(tr::case_folded(u'A') == u'a', "'A' should case-fold to 'a', but doesn't!");

/// @brief Tests whether a code-point case folds successfully.
static_assert(tr::case_folded(u'0') == u'0', "'0' should case-fold to '0', but doesn't!");

/// @brief Tests whether a code-point case folds successfully.
static_assert(tr::case_folded(u'č') == u'č', "'č' should case-fold to 'č', but doesn't!");

/// @brief Tests whether a code-point case folds successfully.
static_assert(tr::case_folded(u'Č') == u'č', "'Č' should case-fold to 'č', but doesn't!");

/// @brief Tests whether a code-point case folds successfully.
static_assert(tr::case_folded(u'Σ') == u'σ', "'Σ' should case-fold to 'σ', but doesn't!");

/// @brief Tests whether a code-point case folds successfully.
static_assert(tr::case_folded(u'ς') == u'σ', "'ς' should case-fold to 'σ', but doesn't!");

//

/// @brief Tests whether strings case-fold correctly.
TEST(UnicodeTest, CaseFoldsString)
{
	EXPECT_EQ(tr::case_folded("ŠčeĐrÖ"), "ščeđrö");
	EXPECT_EQ(tr::case_folded("ΔαΡιΟ"), "δαριο");
	EXPECT_EQ(tr::case_folded("ЖЁсьЯ"), "жёсья");
}
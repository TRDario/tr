/// @file
/// @brief Provides Unicode character manipulation utilities.

#pragma once
#include <generated/case_folding_table.hpp>
#include <tr/utility/utf8.hpp>

/// @ingroup utility
/// @defgroup unicode Unicode
/// @brief Contains Unicode character manipulation utilities.

//

namespace tr
{
	/// @ingroup unicode
	/// @brief Performs case folding on a single codepoint.
	/// @note Unlike `tr::case_folded()` with a string, this function does not perform folds that result in multiple characters.
	/// @param cp Codepoint to case-fold.
	/// @return Case-folded equivalent of `cp`.
	[[nodiscard]] constexpr codepoint case_folded(codepoint cp) noexcept
	{
		const auto it{std::ranges::lower_bound(internal::case_folding_table, cp, {}, &internal::case_folding_table_entry::key)};
		if (it != std::ranges::end(internal::case_folding_table) && it->key == cp && it->case_folded[1] == 0) {
			return it->case_folded[0];
		}
		else {
			return cp;
		}
	}

	/// @ingroup unicode
	/// @brief Builds a case-folded equivalent to a string.
	/// @tparam OutputString Output string type.
	/// @param string String to case-fold.
	/// @complexity Linear with respect to the length of `string`.
	/// @exceptionsafety This function does not throw exceptions outside of those thrown by `OutputString` operations.
	/// @return String holding the case-folded equivalent to `string`.
	template <utf8::output_string OutputString = std::string>
	[[nodiscard]] constexpr OutputString case_folded(std::string_view string)
	{
		OutputString out;
		for (codepoint cp : utf8::range(string)) {
			const auto it{std::ranges::lower_bound(internal::case_folding_table, cp, {}, &internal::case_folding_table_entry::key)};
			if (it != std::ranges::end(internal::case_folding_table) && it->key == cp) {
				for (codepoint folded_cp : it->case_folded) {
					if (folded_cp == 0) {
						break;
					}
					utf8::insert(out, out.end(), folded_cp);
				}
			}
			else {
				utf8::insert(out, out.end(), cp);
			}
		}
		return out;
	}
} // namespace tr
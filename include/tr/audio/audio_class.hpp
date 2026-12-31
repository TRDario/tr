/// @file
/// @brief Provides types and definitions pertaining to audio classes.

#pragma once
#include <tr/utility/integer.hpp>

//

namespace tr
{
	/// @ingroup audio
	/// @brief Audio class identifier in the range [0, `audio_class_count`).
	using audio_class_id = u8;

	/// @ingroup audio
	/// @brief Maximum number of audio classes.
	inline constexpr usize audio_class_count{32};

	//

	/// @ingroup audio
	/// @brief Bitmask of audio class IDs.
	using audio_class_mask = std::bitset<audio_class_count>;
} // namespace tr
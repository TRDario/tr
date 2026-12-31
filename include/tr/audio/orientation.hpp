/// @file
/// @brief Provides `tr::orientation`.

#pragma once
#include <tr/utility/common.hpp>

//

namespace tr
{
	/// @ingroup audio
	/// @brief Listener orientation.
	struct orientation
	{
		/// @brief Orientation view vector.
		glm::vec3 view;

		/// @brief Orientation up vector.
		glm::vec3 up;

		//

		/// @brief Checks whether two orientations are equal.
		/// @param lhs, rhs Orientations to compare.
		/// @return `true` if the orientations are equal, `false` otherwise.
		[[nodiscard]] friend bool operator==(const orientation& lhs, const orientation& rhs) noexcept = default;
	};
} // namespace tr
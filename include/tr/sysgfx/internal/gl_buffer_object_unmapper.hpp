/// @file
/// @brief Provides `tr::internal::gl_buffer_object_unmapper`.

#pragma once
#include <tr/utility/ref.hpp>

namespace tr
{
	class graphics_context;
}

//

namespace tr::internal
{
	/// @ingroup buffer
	/// @brief OpenGL buffer object unmapper.
	struct gl_buffer_object_unmapper
	{
		/// @brief Reference to the graphics context the mapped graphics buffer is on.
		ref<graphics_context> context;

		//

		/// @brief Unmaps a buffer object.
		/// @param handle OpenGL buffer object handle.
		void operator()(unsigned int id) const noexcept;
	};
} // namespace tr::internal
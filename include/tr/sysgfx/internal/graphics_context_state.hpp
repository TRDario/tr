/// @file
/// @brief Provides `tr::internal::graphics_context_state`.

#pragma once
#include <tr/sysgfx/blending.hpp>
#include <tr/sysgfx/internal/graphics_object_id.hpp>
#include <tr/utility/rectangle.hpp>

namespace tr::internal
{
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	class graphics_object_registry;
#endif
} // namespace tr::internal

//

namespace tr::internal
{
	/// @brief Structure tracking the state of a graphics context.
	struct graphics_context_state
	{
		/// @brief Flag tracking whether wireframe mode is enabled.
		bool wireframe_mode_enabled{false};

		/// @brief Flag tracking whether face culling is enabled.
		bool face_culling_enabled{false};

		/// @brief Flag tracking whether depth testing is enabled.
		bool depth_testing_enabled{false};

		/// @brief Flag tracked whether blending is enabled.
		bool blending_enabled{false};

		/// @brief ID of the set framebuffer.
		/// @details 'invalid' is a valid value representing the backbuffer.
		graphics_object_id framebuffer{graphics_object_id::invalid};

		/// @brief Active viewport.
		rectangle<u16> viewport;

		/// @brief Active scissor box.
		rectangle<u16> scissor_box;

		/// @brief ID of the set shader pipeline.
		graphics_object_id shader_pipeline{graphics_object_id::invalid};

		/// @brief ID of the set shader.
		graphics_object_id shader{graphics_object_id::invalid};

		/// @brief Active blending mode.
		blending_mode blending_mode{blend_multiplier::one, blend_fn::add, blend_multiplier::zero,
									blend_multiplier::one, blend_fn::add, blend_multiplier::zero};

		/// @brief ID of the set vertex array.
		graphics_object_id vertex_array{graphics_object_id::invalid};

		/// @name Operations
		/// @{

#ifdef TR_ENABLE_CHECKED_GRAPHICS
		/// @brief Asserts that the state is valid for a non-indexed drawing operation.
		/// @param registry Registry of valid object IDs to check against.
		void assert_draw(const graphics_object_registry& registry) const noexcept;
#endif

		/// @}
	};
} // namespace tr::internal
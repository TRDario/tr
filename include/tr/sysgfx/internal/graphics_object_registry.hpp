/// @file
/// @brief Provides `tr::internal::graphics_object_registry`.

#pragma once
#include <tr/sysgfx/internal/graphics_object_id.hpp>

//

namespace tr::internal
{
	/// @ingroup context
	/// @brief Graphics object types.
	enum class graphics_object_type
	{
		/// @brief Graphics buffer object.
		buffer,

		/// @brief Framebuffer object.
		framebuffer,

		/// @brief Shader program object.
		shader,

		/// @brief Shader program pipeline object.
		shader_pipeline,

		/// @brief Vertex format object.
		vertex_array
	};

	/// @ingroup context
	/// @brief Registry holding IDs associated with valid graphics objects.
	class graphics_object_registry
	{
	  public:
		/// @name Modifiers
		/// @{

		/// @brief Registers an object ID.
		/// @param id ID to register.
		/// @param type Type of the graphics object associated with the ID.
		/// @exceptionsafety If an exception is thrown, this function has no effect.
		void register_id(graphics_object_id id, graphics_object_type type);

		/// @brief Unregisters an object ID.
		/// @param id ID to unregister.
		void unregister_id(graphics_object_id id) noexcept;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Checks whether the registry is empty.
		/// @return `true` if no objects are registered, `false` otherwise.
		[[nodiscard]] bool empty() const noexcept;

		/// @brief Checks if a graphics object ID is registered with a specific type.
		/// @param id ID to check.
		/// @param type Expected object type associated with the ID.
		/// @return `true` if an ID is registered with an associated type matching `type`, `false` otherwise.
		[[nodiscard]] bool registered(graphics_object_id id, graphics_object_type type) const noexcept;

		/// @}
	  private:
		/// @brief Map holding the registered objects.
		boost::unordered_flat_map<graphics_object_id, graphics_object_type> m_registry;
	};
} // namespace tr::internal
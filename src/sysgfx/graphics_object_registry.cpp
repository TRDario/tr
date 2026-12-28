/// @file
/// @brief Implements internal/graphics_object_registry.hpp.

#include <tr/sysgfx/internal/graphics_object_registry.hpp>

//

void tr::internal::graphics_object_registry::register_id(graphics_object_id id, graphics_object_type type)
{
	m_registry.emplace(id, type);
}

void tr::internal::graphics_object_registry::unregister_id(graphics_object_id id) noexcept
{
	m_registry.erase(id);
}

//

bool tr::internal::graphics_object_registry::empty() const noexcept
{
	return m_registry.empty();
}

bool tr::internal::graphics_object_registry::registered(graphics_object_id id, graphics_object_type type) const noexcept
{
	const decltype(m_registry)::const_iterator it{m_registry.find(id)};
	return it != m_registry.end() && it->second == type;
}
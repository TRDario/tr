/// @file
/// @brief Provides `tr::texture_view`.

#pragma once

//

namespace tr
{
	/// @ingroup texture
	/// @brief Non-owning view to a texture accessible to shaders.
	/// @details
	/// `tr::texture_view` objects act as lightweight references to textures managed by `tr::texture` and similar objects, and are intended
	/// to be passed around by value.
	///
	/// `tr::texture_view` objects may be empty, in which case they are not pointing to any specific texture. This is unrelated to the
	/// concept of empty texture objects; a non-empty texture view may point to an empty texture object.
	/// @invalidation A texture view is invalidated when an operation invalidates the texture it refers to.
	class texture_view
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an empty texture view.
		[[nodiscard]] constexpr texture_view() noexcept = default;

		/// @cond gl_interop
		/// @brief Constructs a texture view.
		/// @param handle Handle to an OpenGL texture.
		[[nodiscard]] explicit texture_view(unsigned int handle) noexcept;
		/// @endcond

		/// @brief Constructs a texture view by copying from another texture view.
		/// @details Texture views are trivially copyable.
		/// @param rhs Texture view to copy from.
		[[nodiscard]] constexpr texture_view(const texture_view& rhs) noexcept = default;

		/// @brief Replaces the texture view with a view to another texture.
		/// @details Texture views are trivially copyable.
		/// @param rhs Texture view to copy from.
		/// @return Reference to `*this`.
		texture_view& operator=(const texture_view& rhs) noexcept = default;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Checks whether the texture view is empty.
		/// @return `true` if the texture view is empty, `false` otherwise.
		[[nodiscard]] bool empty() const noexcept;

		/// @cond gl_interop
		/// @brief Returns a handle to the underlying OpenGL texture.
		/// @return Handle to the underlying OpenGL texture.
		[[nodiscard]] unsigned int gl_texture() const noexcept;
		/// @endcond

		/// @}
		/// @name Comparison
		/// @{

		/// @brief Compares whether two texture views point to the same texture (or are both empty).
		/// @details Texture views are trivially equality-comparable.
		/// @return `true` if the views point to the same texture (or are both empty), `false` otherwise.
		[[nodiscard]] friend bool operator==(texture_view, texture_view) noexcept = default;

		/// @}

	  private:
		/// @brief Handle to an OpenGL texture.
		unsigned int m_texture{0};
	};
} // namespace tr
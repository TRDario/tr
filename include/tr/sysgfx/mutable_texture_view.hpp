/// @file
/// @brief Provides `tr::mutable_texture_view`.

#pragma once

namespace tr
{
	enum class pixel_format : int;
	class texture_view;
} // namespace tr

//

namespace tr
{
	/// @ingroup texture
	/// @brief Non-owning mutable view to a texture accessible to shaders.
	/// @details
	/// `tr::mutable_texture_view` objects act as lightweight references to textures managed by `tr::texture` and similar objects, and are
	/// intended to be passed around by value.
	///
	/// `tr::mutable_texture_view` objects may be empty, in which case they are not pointing to any specific texture. This is unrelated to
	/// the concept of empty texture objects; a non-empty texture view may point to an empty texture object.
	/// @invalidation A texture view is invalidated when an operation invalidates the texture it refers to.
	class mutable_texture_view
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an empty texture view.
		[[nodiscard]] constexpr mutable_texture_view() noexcept = default;

		/// @cond gl_interop
		/// @brief Constructs a mutable texture view.
		/// @param handle Handle to an OpenGL texture.
		/// @param format Pixel format of the texture.
		[[nodiscard]] explicit mutable_texture_view(unsigned int handle, pixel_format format) noexcept;
		/// @endcond

		/// @brief Constructs a mutable texture view by copying from another mutable texture view.
		/// @details Mutable texture views are trivially copyable.
		/// @param rhs Mutable texture view to copy from.
		[[nodiscard]] constexpr mutable_texture_view(const mutable_texture_view& rhs) noexcept = default;

		/// @brief Replaces the texture view with a view to another texture.
		/// @details Mutable texture views are trivially copyable.
		/// @param rhs Mutable texture view to copy from.
		/// @return Reference to `*this`.
		mutable_texture_view& operator=(const mutable_texture_view& rhs) noexcept = default;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Checks whether the texture view is empty.
		/// @return `true` if the texture view is empty, `false` otherwise.
		[[nodiscard]] bool empty() const noexcept;

		/// @brief Returns the pixel format of the texture.
		/// @pre The texture view must not be empty.
		/// @return Pixel format of the texture.
		[[nodiscard]] pixel_format format() const noexcept;

		/// @brief Returns an immutable texture view equivalent to `*this`.
		/// @return Immutable texture view equivalent to `*this`.
		[[nodiscard]] operator texture_view() const noexcept;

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
		[[nodiscard]] friend bool operator==(mutable_texture_view, mutable_texture_view) noexcept = default;

		/// @}

	  private:
		/// @brief Handle to an OpenGL texture.
		unsigned int m_texture{0};

		/// @brief Pixel format of the texture.
		pixel_format m_format;
	};
} // namespace tr
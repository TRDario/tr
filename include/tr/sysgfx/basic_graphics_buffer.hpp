/// @file
/// @brief Provides `tr::basic_graphics_buffer`.

#pragma once
#include <tr/sysgfx/graphics_buffer_map.hpp>
#include <tr/sysgfx/graphics_buffer_view.hpp>
#include <tr/sysgfx/internal/graphics_object_id.hpp>
#include <tr/utility/enum.hpp>
#include <tr/utility/ref.hpp>
#include <tr/utility/unique_handle.hpp>

namespace tr
{
	class graphics_context;
	class sized_graphics_buffer_view;
	struct vertex_attribute;
	class vertex_buffer_view;
} // namespace tr

//

namespace tr
{
	/// @ingroup buffer
	/// @brief Graphics buffer storage attribute.
	/// @details Multiple graphics buffer storage attributes may be ORed together.
	enum class graphics_buffer_storage_attribute : unsigned int
	{
		/// @brief No special buffer storage attributes.
		/// @hideinitializer
		none = 0,

		/// @brief Whether readable maps can be created for the buffer.
		/// @hideinitializer
		readable_map = 1,

		/// @brief Whether writable maps can be created for the buffer.
		/// @hideinitializer
		writable_map = 2,

		/// @brief Whether the buffer can be updated through `copy()`.
		/// @hideinitializer
		dynamic = 256,
	};

	/// @cond implementation_details
	TR_DEFINE_ENUM_BITMASK_OPERATORS(graphics_buffer_storage_attribute);
	/// @endcond

	//

	/// @ingroup buffer
	/// @brief Object managing a buffer on the graphics device.
	/// @details
	/// Graphics buffers represent a memory allocation on the graphics device. Such allocations are primarily intended for use in graphical
	/// operations and do not model a standard container by default. When that is required, graphics buffers may be mapped to allow CPU-side
	/// access to their content. Empty buffers cannot be mapped, and only one map may be associated with a buffer at any time.
	///
	/// `tr::graphics_buffer` is the typed version of `tr::basic_graphics_buffer`.
	///
	/// Graphics buffers may be empty, i.e. in a state where they are not associated with a graphics device memory allocation. They remain
	/// mostly usable in this state, other than mapping.
	///
	/// `tr::basic_graphics_buffer` objects are associated with a graphics context and are not allowed to outlive their parent context.
	class basic_graphics_buffer
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an empty graphics buffer.
		/// @param context Graphics context to create the buffer on.
		/// @param label Initial label of the buffer.
		[[nodiscard]] explicit basic_graphics_buffer(graphics_context& context, std::string_view label = {}) noexcept;

		/// @brief Graphics buffers are not copyable.
		basic_graphics_buffer(const basic_graphics_buffer&) = delete;

		/// @brief Graphics buffers are not copyable.
		basic_graphics_buffer& operator=(const basic_graphics_buffer&) = delete;

		/// @brief Constructs a graphics buffer by moving the contents of `rhs`.
		/// @param rhs Graphics buffer to move from.
		/// @invalidation All views, maps, and bindings previously associated with `rhs` remain valid, but are now associated with `*this`.
		/// @post `rhs` is empty after the move.
		[[nodiscard]] basic_graphics_buffer(basic_graphics_buffer&& rhs) noexcept;

		/// @brief Replaces the graphics buffer with one moved from `rhs`.
		/// @param rhs Graphics buffer to move from.
		/// @pre `*this` must not be mapped.
		/// @invalidation
		/// All views and bindings previously associated with `*this` are invalidated.
		///
		/// All views, maps, and bindings previously associated with `rhs` remain valid, but are now associated with `*this`.
		/// @post `rhs` is empty after the move.
		/// @return Reference to `*this`.
		basic_graphics_buffer& operator=(basic_graphics_buffer&& rhs) noexcept;

		/// @brief Destroys the graphics buffer.
		/// @pre The buffer must not be mapped.
		~basic_graphics_buffer() noexcept;

		/// @}
		/// @name Element access
		/// @{

		/// @brief Returns a view to the buffer.
		/// @return View to the buffer.
		[[nodiscard]] operator graphics_buffer_view() const noexcept;

		/// @brief Returns a sized view to the buffer.
		/// @return Sized view to the buffer.
		[[nodiscard]] operator sized_graphics_buffer_view() const noexcept;

		/// @brief Returns a vertex buffer view to the buffer.
		/// @param offset Starting offset within the buffer.
		/// @param stride Stride between the elements of the buffer.
		/// @pre `offset` must be less than the size of the buffer.
		/// @return Vertex buffer view to the buffer.
		[[nodiscard]] tr::vertex_buffer_view vertex_buffer_view(usize offset, usize stride) const noexcept;

		/// @cond implementation_details
		/// @brief Returns a vertex buffer view to the buffer.
		/// @param offset Starting offset within the buffer.
		/// @param stride Stride between the elements of the buffer.
		/// @param attributes Vertex attributes of the buffer.
		/// @pre `offset` must be less than the size of the buffer.
		/// @return Vertex buffer view to the buffer.
		[[nodiscard]] tr::vertex_buffer_view vertex_buffer_view(usize offset, usize stride,
																std::span<const vertex_attribute> attributes) const noexcept;
		/// @endcond

		/// @}
		/// @name Modifiers
		/// @{

		/// @brief Allocates a new storage for the buffer.
		/// @param size Size of the buffer in bytes.
		/// @param attributes Attributes of the buffer storage.
		/// @pre The buffer must not be mapped.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void allocate(usize size, graphics_buffer_storage_attribute attributes);

		/// @brief Allocates a new storage for the buffer and uploads initial data into it.
		/// @param data Data to upload into the buffer.
		/// @param attributes Attributes of the buffer storage.
		/// @pre The buffer must not be mapped.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void upload(std::span<const std::byte> data, graphics_buffer_storage_attribute attributes);

		/// @brief Invalidates the data of the buffer when it is no longer needed.
		/// @details This may allow the graphics driver to optimize for performance by allocating a fresh block of memory for the buffer.
		/// This does not invalidate any views or bindings.
		/// @pre The buffer must not be mapped.
		void invalidate() noexcept;

		/// @brief Uploads data to a region of the buffer.
		/// @param offset Starting offset within the buffer in bytes.
		/// @param data Data to upload into the buffer.
		/// @pre
		/// The entire region from `offset` to `offset + %data.size()` must be within the bounds of the buffer.
		///
		/// The buffer must not be mapped.
		void upload_region(usize offset, std::span<const std::byte> data) noexcept;

		/// @brief Maps the buffer to CPU memory.
		/// @param attributes Attributes of the map.
		/// @pre
		/// The buffer must not be empty.
		///
		/// The buffer must not already be mapped.
		///
		/// `attributes` must be compatible with the storage attributes of the buffer.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Map of the buffer in CPU memory.
		[[nodiscard]] graphics_buffer_map<std::byte> map(graphics_buffer_map_attribute attributes);

		/// @brief Maps a region of the buffer to CPU memory.
		/// @param offset Offset to the beginning of the mapped region in bytes.
		/// @param size Size of the mapped region in bytes.
		/// @param attributes Attributes of the map.
		/// @pre
		/// The buffer must not be empty.
		///
		/// `%size` must be greater than 0 and the entire region from `offset` to `offset + %size` must be within the bounds of the buffer.
		///
		/// The buffer must not already be mapped.
		///
		/// `attributes` must be compatible with the storage attributes of the buffer.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Map of a region of the buffer in CPU memory.
		[[nodiscard]] graphics_buffer_map<std::byte> map_region(usize offset, usize size, graphics_buffer_map_attribute attributes);

		/// @brief Sets the label of the buffer.
		/// @param label Label of the buffer.
		void set_label(std::string_view label) noexcept;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns a reference to the graphics context the buffer is on.
		/// @return Reference to the graphics context the buffer is on.
		[[nodiscard]] graphics_context& context() const noexcept;

		/// @brief Checks whether the buffer is empty.
		/// @return `true` if the buffer is empty, `false` otherwise.
		[[nodiscard]] bool empty() const noexcept;

		/// @brief Returns the size of the buffer.
		/// @return Size of the buffer in bytes.
		[[nodiscard]] usize size() const noexcept;

		/// @brief Checks whether the buffer is mapped.
		/// @return `true` if the buffer is mapped, `false` otherwise.
		[[nodiscard]] bool mapped() const noexcept;

		/// @brief Returns the label of the buffer.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Label of the buffer, or "<unnamed>".
		[[nodiscard]] std::string label() const;

		/// @}
	  private:
		/// @brief OpenGL buffer object deleter.
		struct gl_buffer_object_deleter
		{
			/// @brief Reference to the context the buffer is on.
			ref<graphics_context> context;

			/// @brief ID uniquely identifying the buffer.
			unique_handle<internal::graphics_object_id, internal::graphics_object_id::invalid> id{internal::generate_graphics_object_id()};

			//

			/// @brief Destroys a buffer object.
			/// @param buffer OpenGL buffer object handle.
			void operator()(unsigned int buffer) const noexcept;
		};

		//

		/// @brief Managed handle to an OpenGL buffer object.
		mutable unique_handle<unsigned int, 0, gl_buffer_object_deleter> m_buffer;

		/// @brief Size of the buffer allocation.
		usize m_size;

#ifdef TR_ENABLE_CHECKED_GRAPHICS
		/// @brief Attributes of the storage of the buffer.
		graphics_buffer_storage_attribute m_storage_attributes;
#endif

		/// @name Observers
		/// @{

		/// @cond gl_interop
		/// @brief Returns a handle to the underlying OpenGL buffer object.
		/// @return Handle to the underlying OpenGL buffer object.
		[[nodiscard]] unsigned int gl_buffer() const noexcept;
		/// @endcond

		/// @cond implementation_details
		/// @brief Returns the ID uniquely identifying the buffer.
		/// @return ID uniquely identifying the buffer.
		[[nodiscard]] internal::graphics_object_id id() const noexcept;
		/// @endcond

		/// @}
	};
} // namespace tr

//

/// @ingroup buffer
/// @brief Basic graphics buffer formatter.
template <>
struct std::formatter<tr::basic_graphics_buffer>
{
	/// @brief Parses the format specification.
	/// @tparam ParseContext Parsing context type.
	/// @param context Parsing context.
	/// @return Iterator to the end of the parsed specification.
	template <typename ParseContext>
	constexpr ParseContext::iterator parse(ParseContext& context)
	{
		if (context.begin() != context.end() && *context.begin() != '}') {
			throw std::format_error{"Invalid basic graphics buffer format specification."};
		}
		return context.begin();
	}

	/// @brief Formats a basic graphics buffer.
	/// @tparam FormatContext Formatting context type.
	/// @param buffer Graphics buffer to format.
	/// @param context Formatting context.
	/// @return Iterator to the end of the output range.
	template <typename FormatContext>
	FormatContext::iterator format(const tr::basic_graphics_buffer& buffer, FormatContext& context) const
	{
		return std::format_to(context.out(), "{}", tr::graphics_buffer_view{buffer});
	}
};
/// @file
/// @brief Provides `tr::graphics_context` and related functionality.

/// @ingroup graphics
/// @defgroup context Context
/// @brief Contains `tr::graphics_context` and related functionality.

#pragma once
#include <tr/sysgfx/blending.hpp>
#include <tr/sysgfx/internal/graphics_context_state.hpp>
#include <tr/sysgfx/internal/opengl.hpp>
#include <tr/sysgfx/logger.hpp>
#include <tr/sysgfx/render_target.hpp>
#include <tr/sysgfx/vertex_array.hpp>
#include <tr/utility/zstring_view.hpp>
#ifdef TR_ENABLE_CHECKED_GRAPHICS
#include <tr/sysgfx/internal/graphics_object_registry.hpp>
#endif

struct SDL_GLContextState;
struct SDL_Window;
namespace tr
{
	class compute_shader;
	class shader_pipeline;
	class window_view;
} // namespace tr

//

namespace tr
{
	/// @ingroup context
	/// @brief Draw call primitive type.
	enum class primitive
	{
		/// @brief Vertices are interpreted as a list of individually drawn points.
		points,

		/// @brief Vertices are interpreted as a list of pairs of points defining drawn lines.
		lines,

		/// @brief Vertices are interpreted as a list of points defining a continuous line loop.
		line_loop,

		/// @brief Vertices are interpreted as a list of points defining a continuous line strip.
		line_strip,

		/// @brief Vertices are interpreted as a list of groups of three points defining drawn triangles.
		triangles,

		/// @brief Vertices are interpreted as a list of points defining a continuous triangle strip.
		triangle_strip,

		/// @brief Vertices are interpreted as a list of points defining a continuous triangle fan.
		triangle_fan,
	};

	/// @ingroup context
	/// @brief Information about a graphics context.
	/// @invalidation A graphics context info structure is invalidated when an operation invalidates the graphics context it refers to.
	struct graphics_context_info
	{
		/// @brief Context vendor name.
		zstring_view vendor;

		/// @brief Context renderer name.
		zstring_view renderer;

		/// @brief Context OpenGL version.
		zstring_view gl_version;
	};

	/// @ingroup context
	/// @brief Error thrown when graphics context initialization fails.
	class graphics_context_init_error final : public exception
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a graphics context initialization error.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		[[nodiscard]] graphics_context_init_error();

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns the name of the error.
		/// @return `"Graphics context opening error"`.
		[[nodiscard]] std::string_view name() const noexcept override;

		/// @brief Returns the description of the error.
		/// @return Description of the error.
		[[nodiscard]] std::string_view description() const noexcept override;

		/// @brief Returns further details about the error.
		/// @return Always empty.
		[[nodiscard]] std::string_view details() const noexcept override;

		/// @}

	  private:
		/// @brief Description of the error.
		std::string m_description;
	};

	/// @ingroup context
	/// @brief Object managing a window graphics context.
	/// @details
	/// Graphics contexts are objects managing OpenGL context and state. All other graphical objects are ultimately stored on and associated
	/// with a graphics context. Graphics contexts themselves, on the other hand, are associated with a window and their properties depend
	/// on the graphics properties set during window construction.
	///
	/// `tr::graphics_context` objects are associated with a window and are not allowed to outlive their parent window.
	class graphics_context
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a graphics context.
		/// @param window Window to create the graphics context on.
		/// @exception graphics_context_init_error If creating the graphics context failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		[[nodiscard]] graphics_context(window_view window);

		/// @brief Graphics contexts are not copyable.
		graphics_context(const graphics_context&) = delete;

		/// @brief Graphics contexts are not copyable.
		graphics_context& operator=(const graphics_context&) = delete;

		/// @brief Graphics contexts are not movable.
		graphics_context(graphics_context&&) = delete;

		/// @brief Graphics contexts are not movable.
		graphics_context& operator=(graphics_context&&) = delete;

		/// @}
		/// @name Modifiers
		/// @{

		/// @brief Sets whether rendering should be done as a wireframe.
		/// @details If the desired state change matches the current state, this function does nothing.
		/// @param enabled `true` to enable wireframe rendering, `false` otherwise.
		void set_wireframe_mode(bool enabled) noexcept;

		/// @brief Sets whether face culling should be used.
		/// @details If the desired state change matches the current state, this function does nothing.
		/// @param enabled `true` to enable face culling, `false` otherwise.
		void set_face_culling(bool enabled) noexcept;

		/// @brief Sets whether depth testing should be used.
		/// @details If the desired state change matches the current state, this function does nothing.
		/// @param enabled `true` to enable depth testing, `false` otherwise.
		void set_depth_testing(bool enabled) noexcept;

		/// @brief Sets whether blending is enabled.
		/// @details If the desired state change matches the current state, this function does nothing.
		/// @param enabled `true` to enable blending, `false` otherwise.
		void set_blending(bool enabled) noexcept;

		/// @brief Sets the active blending mode.
		/// @details If the desired state change matches the current state, this function does nothing.
		/// @param blending_mode Blending mode to set as active.
		void set_blending_mode(const blending_mode& blending_mode) noexcept;

		/// @brief Sets the active render target.
		/// @details If the desired state change matches the current state, this function does nothing.
		/// @param target Render target to set as active.
		/// @pre `target` must refer to a valid render target associated with this context.
		void set_render_target(render_target target) noexcept;

		/// @brief Sets the active shader pipeline.
		/// @details If the desired state change matches the current state, this function does nothing.
		/// @param pipeline Pipeline to set as active.
		/// @pre `pipeline` must be complete and associated with this context.
		void set_shader_pipeline(const shader_pipeline& pipeline) noexcept;

		/// @brief Sets the active vertex array.
		/// @details If the desired state change matches the current state, this function does nothing.
		/// @param array Vertex array to set as active.
		/// @pre `array` must not be empty and must be associated with this context.
		void set_vertex_array(const vertex_array& array) noexcept;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns a structure holding info strings about the context.
		/// @return Structure holding info strings about the context.
		[[nodiscard]] graphics_context_info info() const noexcept;

		/// @brief Returns a view to the window the context is on.
		/// @return View to the window the context is on.
		[[nodiscard]] window_view window() const noexcept;

		/// @brief Returns a render target spanning the entire backbuffer.
		/// @return Render target spanning the entire backbuffer.
		[[nodiscard]] render_target backbuffer() const noexcept;

		/// @brief Checks whether wireframe rendering is enabled.
		/// @details `false` by default.
		/// @return `true` if wireframe rendering is enabled, `false` otherwise.
		[[nodiscard]] bool wireframe_mode_enabled() const noexcept;

		/// @brief Checks whether face culling is enabled.
		/// @details `false` by default.
		/// @return `true` if face culling is enabled, `false` otherwise.
		[[nodiscard]] bool face_culling_enabled() const noexcept;

		/// @brief Checks whether depth testing is enabled.
		/// @details `false` by default.
		/// @return `true` if depth testing is enabled, `false` otherwise.
		[[nodiscard]] bool depth_testing_enabled() const noexcept;

		/// @brief Checks whether blending is enabled.
		/// @details `false` by default.
		/// @return `true` if blending is enabled, `false` otherwise.
		[[nodiscard]] bool blending_enabled() const noexcept;

		/// @brief Returns the active blending mode.
		/// @return Active blending mode.
		[[nodiscard]] const blending_mode& active_blending_mode() const noexcept;

		/// @cond sdl_interop
		/// @brief Returns a pointer to the underlying SDL OpenGL context.
		/// @return Pointer to the underlying SDL OpenGL context.
		[[nodiscard]] SDL_GLContextState* sdl_context() const noexcept;
		/// @endcond

		/// @cond implementation_details
		/// @brief Sets the context as current and returns a reference to a structure holding the OpenGL API.
		/// @return Reference to a structure holding the OpenGL API.
		[[nodiscard]] const internal::opengl& gl() const noexcept;

#ifdef TR_ENABLE_CHECKED_GRAPHICS
		/// @brief Returns the registry holding IDs associated with valid graphics objects.
		/// @return Registry holding IDs associated with valid graphics objects.
		[[nodiscard]] internal::graphics_object_registry& registry() noexcept;

		/// @brief Returns the registry holding IDs associated with valid graphics objects.
		/// @return Registry holding IDs associated with valid graphics objects.
		[[nodiscard]] const internal::graphics_object_registry& registry() const noexcept;
#endif
		/// @endcond

		/// @}
		/// @name Operations
		/// @{

		/// @brief Clears the set render target.
		/// @param color Color to clear the render target to.
		void clear(rgba<float> color = {0, 0, 0, 0}) noexcept;

		/// @brief Clears the set render target.
		/// @param color Color to clear the render target to.
		/// @param depth Depth to clear the render target to.
		/// @param stencil Stencil to clear the render target to.
		void clear(rgba<float> color, double depth, int stencil) noexcept;

		/// @brief Draws a mesh from a vertex buffer to the set render target.
		/// @param type Primitive type to draw.
		/// @param offset Starting offset within the vertex buffer.
		/// @param vertices Number of vertices to draw.
		/// @pre The context must be in a valid state for a drawing operation. This includes having a valid set render target, shader
		/// pipeline, and vertex array.
		void draw(primitive type, usize offset, usize vertices) noexcept;

		/// @brief Draws an instanced mesh from a vertex buffer to the set render target.
		/// @param type Primitive type to draw.
		/// @param offset Starting offset within the vertex buffer.
		/// @param vertices Number of vertices to draw.
		/// @param instances Number of instances to draw.
		/// @pre The context must be in a valid state for a drawing operation. This includes having a valid set render target, shader
		/// pipeline, and vertex array.
		void draw_instances(primitive type, usize offset, usize vertices, int instances) noexcept;

		/// @brief Draws an indexed mesh to the set render target.
		/// @param type Primitive type to draw.
		/// @param offset Starting offset within the index buffer.
		/// @param indices Number of indices to draw.
		/// @pre The context must be in a valid state for an indexed drawing operation. This includes having a valid set render target,
		/// shader pipeline, and vertex array.
		void draw_indexed(primitive type, usize offset, usize indices) noexcept;

		/// @brief Draws an instanced indexed mesh to the set render target.
		/// @param type Primitive type to draw.
		/// @param offset Starting offset within the index buffer.
		/// @param indices Number of indices to draw.
		/// @param instances Number of instances to draw.
		/// @pre The context must be in a valid state for an indexed drawing operation. This includes having a valid set render target,
		/// shader pipeline, and vertex array.
		void draw_indexed_instances(primitive type, usize offset, usize indices, int instances) noexcept;

		/// @brief Dispatches a compute shader.
		/// @param shader Compute shader to dispatch.
		/// @param groups Number of groups to launch in all 3 dimensions.
		/// @pre `shader` must not be empty and must be associated with this context.
		void dispatch_compute_shader(const compute_shader& shader, glm::uvec3 groups) noexcept;

		/// @}
		/// @name Allocators
		/// @{

		/// @cond implementation_details
		/// @brief Allocates a texture unit.
		/// @pre There cannot already be 80 allocated texture units.
		/// @return Allocated texture unit index.
		[[nodiscard]] int allocate_texture_unit() noexcept;

		/// @brief Allocates an image unit.
		/// @pre There cannot already be 80 allocated image units.
		/// @return Allocated image unit index.
		[[nodiscard]] unsigned int allocate_image_unit() noexcept;

		/// @brief Frees a texture unit.
		/// @param texture_unit Index of the texture unit.
		/// @pre `texture_unit` must be a texture unit previously allocated with `allocate_texture_unit()` that hasn't already been freed.
		void free_texture_unit(int texture_unit) noexcept;

		/// @brief Frees an image unit.
		/// @param image_unit Index of the image unit.
		/// @pre `image_unit` must be an image unit previously allocated with `allocate_image_unit()` that hasn't already been freed.
		void free_image_unit(unsigned int image_unit) noexcept;
		/// @endcond

		/// @}

	  private:
		/// @brief SDL OpenGL context deleter.
		struct sdl_gl_context_deleter
		{
#ifdef TR_ENABLE_CHECKED_GRAPHICS
			/// @brief Registry holding IDs associated with valid graphics objects.
			internal::graphics_object_registry registry;
#endif

			//

			/// @brief Destroys a graphics context.
			/// @param context Pointer to the SDL OpenGL context.
			void operator()(SDL_GLContextState* context) const noexcept;
		};

		//

		/// @brief Pointer to the SDL window the context was created on.
		SDL_Window* m_window;

		/// @brief Managed pointer to the SDL OpenGL context.
		std::unique_ptr<SDL_GLContextState, sdl_gl_context_deleter> m_context;

		/// @brief OpenGL function pointers.
		internal::opengl m_gl;

		/// @brief Bitset tracking which texture units are allocated.
		std::bitset<80> m_allocated_texture_units;

		/// @brief Bitset tracking which image units are allocated.
		std::bitset<80> m_allocated_image_units;

		/// @brief Tracked context state.
		internal::graphics_context_state m_state;
	};
} // namespace tr
/// @file
/// @brief Implements shader_pipeline.hpp.

#include "internal/checked_graphics_assert.hpp"
#include "internal/opengl_definitions.hpp"
#include <tr/sysgfx/graphics_context.hpp>
#include <tr/sysgfx/shader.hpp>
#include <tr/sysgfx/shader_pipeline.hpp>
#include <tr/utility/hash_map.hpp>
#include <tr/utility/out_handle.hpp>

//

tr::shader_pipeline::shader_pipeline(graphics_context& context, std::string_view label) noexcept
	: m_pipeline{gl_program_pipeline_object_deleter{context}}
{
	context.gl().create_program_pipelines(1, out_handle{m_pipeline});
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	context.registry().register_id(id(), internal::graphics_object_type::shader_pipeline);
#endif
	if (!label.empty()) {
		set_label(label);
	}
}

tr::shader_pipeline::shader_pipeline(graphics_context& context, const vertex_shader& vertex_shader, const fragment_shader& fragment_shader,
									 std::string_view label) noexcept
	: shader_pipeline{context, label}
{
	set_shaders(vertex_shader, fragment_shader);
}

tr::shader_pipeline::shader_pipeline(shader_pipeline&& rhs) noexcept
	: m_pipeline{std::move(rhs.m_pipeline)}
	, m_vertex_shader_id{std::exchange(rhs.m_vertex_shader_id, internal::graphics_object_id::invalid)}
	, m_fragment_shader_id{std::exchange(rhs.m_fragment_shader_id, internal::graphics_object_id::invalid)}
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	, m_vertex_shader_outputs{std::move(rhs.m_vertex_shader_outputs)}
	, m_fragment_shader_inputs{std::move(rhs.m_fragment_shader_inputs)}
#endif
{
}

tr::shader_pipeline& tr::shader_pipeline::operator=(shader_pipeline&& rhs) noexcept
{
	m_pipeline = std::move(rhs.m_pipeline);
	m_vertex_shader_id = std::exchange(rhs.m_vertex_shader_id, internal::graphics_object_id::invalid);
	m_fragment_shader_id = std::exchange(rhs.m_fragment_shader_id, internal::graphics_object_id::invalid);
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	m_vertex_shader_outputs = std::move(rhs.m_vertex_shader_outputs);
	m_fragment_shader_inputs = std::move(rhs.m_fragment_shader_inputs);
#endif
	return *this;
}

void tr::shader_pipeline::gl_program_pipeline_object_deleter::operator()(unsigned int handle) const noexcept
{
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	context->registry().unregister_id(id.get());
#endif
	context->gl().delete_program_pipelines(1, &handle);
}

//

void tr::shader_pipeline::set_shaders(const vertex_shader& vertex_shader, const fragment_shader& fragment_shader) noexcept
{
	TR_ASSERT(!vertex_shader.empty(), "Tried to set empty vertex shader to shader pipeline {}.", *this);
	TR_ASSERT(!fragment_shader.empty(), "Tried to set empty fragment shader to pipeline {}.", *this);
	TR_ASSERT(&vertex_shader.context() == &context(),
			  "Tried to set vertex shader {} to pipeline {} despite them not being on the same graphics context.", vertex_shader, *this);
	TR_ASSERT(&fragment_shader.context() == &context(),
			  "Tried to set fragment shader {} to pipeline {} despite them not being on the same graphics context.", fragment_shader,
			  *this);
	TR_CHECKED_GRAPHICS_ASSERT(vertex_shader.outputs().size() == fragment_shader.inputs().size(),
							   "Tried to set mismatched shaders to shader pipeline {}:\n"
							   "Vertex shader {} has {} outputs, fragment shader {} has {} inputs.",
							   *this, vertex_shader, vertex_shader.outputs().size(), fragment_shader, fragment_shader.inputs().size());
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	for (const auto& [location, info] : vertex_shader.outputs()) {
		TR_CHECKED_GRAPHICS_ASSERT(fragment_shader.inputs().contains(location),
								   "Tried to set mismatched shaders to shader pipeline {}:\n"
								   "Vertex shader {} has output '{}' at location {} that was not found in fragment shader {}'s inputs.",
								   *this, vertex_shader, info, location, fragment_shader);

		const internal::glsl_variable& frag_info{get(fragment_shader.inputs(), location)};
		TR_CHECKED_GRAPHICS_ASSERT(frag_info.type == info.type && frag_info.array_size == info.array_size,
								   "Tried to set mismatched shaders to shader pipeline {}:\n"
								   "Vertex shader {} has output '{}' at location {}, but the input '{}' at the same location in fragment "
								   "shader {} is not compatible with it.",
								   *this, vertex_shader, info, location, get(fragment_shader.inputs(), location), fragment_shader);
	}
#endif

	const unsigned int gl_pipeline{this->gl_pipeline()};
	const internal::opengl& gl{context().gl()};
	if (internal::graphics_object_id id{vertex_shader.id()}; m_vertex_shader_id != id) {
		TR_LOG_TRACE("gfx", "Setting vertex shader {} on shader pipeline {}.", vertex_shader, *this);
		gl.use_program_stages(gl_pipeline, GL_VERTEX_SHADER_BIT, vertex_shader.gl_program());
		m_vertex_shader_id = id;
#ifdef TR_ENABLE_CHECKED_GRAPHICS
		m_vertex_shader_outputs = vertex_shader.outputs();
#endif
	}
	if (internal::graphics_object_id id{fragment_shader.id()}; m_fragment_shader_id != id) {
		TR_LOG_TRACE("gfx", "Setting fragment shader {} on shader pipeline {}.", vertex_shader, *this);
		gl.use_program_stages(gl_pipeline, GL_FRAGMENT_SHADER_BIT, fragment_shader.gl_program());
		m_fragment_shader_id = id;
#ifdef TR_ENABLE_CHECKED_GRAPHICS
		m_fragment_shader_inputs = fragment_shader.inputs();
#endif
	}
}

void tr::shader_pipeline::set_vertex_shader(const vertex_shader& vertex_shader) noexcept
{
	graphics_context& context{this->context()};

	TR_ASSERT(!vertex_shader.empty(), "Tried to set empty vertex shader to pipeline {}.", *this);
	TR_ASSERT(&vertex_shader.context() == &context,
			  "Tried to set vertex shader {} to pipeline {} despite them not being on the same graphics context.", vertex_shader, *this);
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	if (m_fragment_shader_id != internal::graphics_object_id::invalid) {
		TR_ASSERT(vertex_shader.outputs().size() == m_fragment_shader_inputs.size(),
				  "Tried to set mismatched shaders to shader pipeline {}:\n"
				  "Vertex shader {} has {} outputs, set fragment shader has {} inputs.",
				  *this, vertex_shader, vertex_shader.outputs().size(), m_fragment_shader_inputs.size());
		for (const auto& [location, info] : vertex_shader.outputs()) {
			TR_ASSERT(m_fragment_shader_inputs.contains(location),
					  "Tried to set mismatched shaders to shader pipeline {}:\n"
					  "Vertex shader {} has output '{}' at location {} that was not found in the set fragment shader's inputs.",
					  *this, vertex_shader, info, location);

			const internal::glsl_variable& frag_info{get(m_fragment_shader_inputs, location)};
			TR_ASSERT(frag_info.type == info.type && frag_info.array_size == info.array_size,
					  "Tried to set mismatched shaders to shader pipeline {}:\n"
					  "Vertex shader {} has output '{}' at location {}, but the input '{}' at the same location in the set fragment shader "
					  "is not compatible with it.",
					  *this, vertex_shader, info, location, get(m_fragment_shader_inputs, location));
		}
	}
#endif

	if (const internal::graphics_object_id id{vertex_shader.id()}; m_vertex_shader_id != id) {
		TR_LOG_TRACE("gfx", "Setting vertex shader {} on shader pipeline {}.", vertex_shader, *this);
		context.gl().use_program_stages(gl_pipeline(), GL_VERTEX_SHADER_BIT, vertex_shader.gl_program());
		m_vertex_shader_id = id;
#ifdef TR_ENABLE_CHECKED_GRAPHICS
		m_vertex_shader_outputs = vertex_shader.outputs();
#endif
	}
}

void tr::shader_pipeline::set_fragment_shader(const fragment_shader& fragment_shader) noexcept
{
	graphics_context& context{this->context()};

	TR_ASSERT(!fragment_shader.empty(), "Tried to set empty fragment shader to pipeline {}.", *this);
	TR_ASSERT(&fragment_shader.context() == &context,
			  "Tried to set fragment shader {} to pipeline {} despite them not being on the same graphics context.", fragment_shader,
			  *this);
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	if (m_vertex_shader_id != internal::graphics_object_id::invalid) {
		TR_ASSERT(m_vertex_shader_outputs.size() == fragment_shader.inputs().size(),
				  "Tried to set mismatched shaders to shader pipeline {}:\n"
				  "Set vertex shader has {} outputs, fragment shader {} has {} inputs.",
				  *this, m_vertex_shader_outputs.size(), fragment_shader, fragment_shader.inputs().size());
		for (const auto& [location, info] : m_vertex_shader_outputs) {
			TR_ASSERT(fragment_shader.inputs().contains(location),
					  "Tried to set mismatched shaders to shader pipeline {}:\n"
					  "Set vertex shader has output '{}' at location {} that was not found in fragment shader {}'s inputs.",
					  *this, info, location, fragment_shader);

			const internal::glsl_variable& frag_info{get(fragment_shader.inputs(), location)};
			TR_ASSERT(frag_info.type == info.type && frag_info.array_size == info.array_size,
					  "Tried to set mismatched shaders to shader pipeline {}:\n"
					  "Set vertex shader has output '{}' at location {}, but the input '{}' at the same location in fragment shader {} is "
					  "not compatible with it.",
					  *this, info, location, get(fragment_shader.inputs(), location), fragment_shader);
		}
	}
#endif

	if (const internal::graphics_object_id id{fragment_shader.id()}; m_fragment_shader_id != id) {
		TR_LOG_TRACE("gfx", "Setting fragment shader {} on shader pipeline {}.", fragment_shader, *this);
		context.gl().use_program_stages(gl_pipeline(), GL_FRAGMENT_SHADER_BIT, fragment_shader.gl_program());
		m_fragment_shader_id = id;
#ifdef TR_ENABLE_CHECKED_GRAPHICS
		m_fragment_shader_inputs = fragment_shader.inputs();
#endif
	}
}

void tr::shader_pipeline::set_label(std::string_view label) noexcept
{
	context().gl().set_object_label(GL_PROGRAM_PIPELINE, gl_pipeline(), static_cast<int>(label.size()), label.data());
}

//

tr::graphics_context& tr::shader_pipeline::context() const noexcept
{
	return m_pipeline.get_deleter().context;
}

std::string tr::shader_pipeline::label() const
{
	const unsigned int gl_pipeline{this->gl_pipeline()};
	const internal::opengl& gl{context().gl()};

	int label_length;
	gl.get_object_label(GL_PROGRAM_PIPELINE, gl_pipeline, 0, &label_length, nullptr);
	if (label_length > 0) {
		std::string label_string(label_length, '\0');
		gl.get_object_label(GL_PROGRAM_PIPELINE, gl_pipeline, label_length + 1, nullptr, label_string.data());
		return label_string;
	}
	else {
		return "<unnamed>";
	}
}

unsigned int tr::shader_pipeline::gl_pipeline() const noexcept
{
	if (!m_pipeline) {
		context().gl().create_program_pipelines(1, out_handle{m_pipeline});
	}
	return m_pipeline.get();
}

tr::internal::graphics_object_id tr::shader_pipeline::id() const noexcept
{
	unique_handle<internal::graphics_object_id, internal::graphics_object_id::invalid>& id_handle{m_pipeline.get_deleter().id};
	if (!id_handle) {
		id_handle.reset(internal::generate_graphics_object_id());
#ifdef TR_ENABLE_CHECKED_GRAPHICS
		context().registry().register_id(id_handle.get(), internal::graphics_object_type::shader_pipeline);
#endif
	}
	return id_handle.get();
}

tr::internal::graphics_object_id tr::shader_pipeline::vertex_shader_id() const noexcept
{
	return m_vertex_shader_id;
}

tr::internal::graphics_object_id tr::shader_pipeline::fragment_shader_id() const noexcept
{
	return m_fragment_shader_id;
}

#ifdef TR_ENABLE_CHECKED_GRAPHICS
const boost::unordered_flat_map<unsigned int, tr::internal::glsl_variable>& tr::shader_pipeline::vertex_shader_outputs() const noexcept
{
	return m_vertex_shader_outputs;
}

const boost::unordered_flat_map<unsigned int, tr::internal::glsl_variable>& tr::shader_pipeline::fragment_shader_inputs() const noexcept
{
	return m_fragment_shader_inputs;
}
#endif
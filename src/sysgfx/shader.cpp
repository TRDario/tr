/// @file
/// @brief Implements shader.hpp.

#include "internal/checked_graphics_assert.hpp"
#include "internal/opengl_definitions.hpp"
#include <tr/sysgfx/graphics_buffer_view.hpp>
#include <tr/sysgfx/graphics_context.hpp>
#include <tr/sysgfx/mutable_texture_view.hpp>
#include <tr/sysgfx/shader.hpp>
#include <tr/sysgfx/sized_graphics_buffer_view.hpp>
#include <tr/sysgfx/texture_view.hpp>
#include <tr/utility/hash_map.hpp>
#include <tr/utility/iostream.hpp>

//

tr::shader_load_error::shader_load_error(std::string_view path, std::string&& details)
	: m_description{std::format("Failed to load shader from '{}'", path)}
	, m_details{std::move(details)}
{
}

std::string_view tr::shader_load_error::name() const noexcept
{
	return "Shader loading error";
}

std::string_view tr::shader_load_error::description() const noexcept
{
	return m_description;
}

std::string_view tr::shader_load_error::details() const noexcept
{
	return m_details;
}

//

tr::shader::gl_program_object_deleter::gl_program_object_deleter(graphics_context& context) noexcept
	: context{context}
	, id{internal::generate_graphics_object_id()}
{
}

//

tr::shader::shader(graphics_context& context, zstring_view source, unsigned int type, std::string_view label)
	: m_program{context.gl().create_shader_program_v(type, 1, reinterpret_cast<const char**>(&source)), gl_program_object_deleter{context}}
{
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	context.registry().register_id(id(), internal::graphics_object_type::shader);
#endif

	const internal::opengl& gl{context.gl()};

	int linked;
	gl.get_program_iv(gl_program(), GL_LINK_STATUS, &linked);
	if (!linked) {
		int info_log_buffer_size;
		gl.get_program_iv(gl_program(), GL_INFO_LOG_LENGTH, &info_log_buffer_size);
		std::string info_log_buffer(info_log_buffer_size, '\0');
		gl.get_program_info_log(gl_program(), info_log_buffer_size, nullptr, info_log_buffer.data());
		throw shader_load_error{"(Embedded)", std::format("Failed to compile/link a shader\n{}", info_log_buffer)};
	}
	if (!label.empty()) {
		set_label(label);
	}

#ifdef TR_ENABLE_CHECKED_GRAPHICS
	find_uniforms(gl);
	find_inputs(gl);
	find_outputs(gl);
#endif
}

#ifdef TR_ENABLE_CHECKED_GRAPHICS

void tr::shader::find_uniforms(const internal::opengl& gl)
{
	/// Properties queried for uniforms.
	constexpr std::array<unsigned int, 5> uniform_properties{GL_BLOCK_INDEX, GL_TYPE, GL_ARRAY_SIZE, GL_NAME_LENGTH, GL_LOCATION};

	int uniforms{0};
	gl.get_program_interface_iv(gl_program(), GL_UNIFORM, GL_ACTIVE_RESOURCES, &uniforms);
	for (int i = 0; i < uniforms; ++i) {
		std::array<int, uniform_properties.size()> values;
		const auto& [block_index, var_type, array_size, name_length, location]{values};
		gl.get_program_resource_iv(gl_program(), GL_UNIFORM, i, static_cast<int>(uniform_properties.size()), uniform_properties.data(),
								   static_cast<int>(values.size()), NULL, values.data());

		if (block_index != -1) {
			continue;
		}

		std::string uniform_name_buffer(name_length, '\0');
		gl.get_program_resource_name(gl_program(), GL_UNIFORM, i, static_cast<int>(uniform_name_buffer.size()), NULL,
									 uniform_name_buffer.data());
		m_uniforms.insert({
			static_cast<unsigned int>(location),
			{std::move(uniform_name_buffer), static_cast<internal::glsl_type>(var_type), array_size},
		});
	}
}

void tr::shader::find_inputs(const internal::opengl& gl)
{
	/// Properties queried for inputs.
	constexpr std::array<unsigned int, 4> input_properties{GL_TYPE, GL_ARRAY_SIZE, GL_NAME_LENGTH, GL_LOCATION};

	int inputs{0};
	gl.get_program_interface_iv(gl_program(), GL_PROGRAM_INPUT, GL_ACTIVE_RESOURCES, &inputs);
	for (int i = 0; i < inputs; ++i) {
		std::array<int, input_properties.size()> values;
		const auto& [var_type, array_size, name_length, location]{values};
		gl.get_program_resource_iv(gl_program(), GL_PROGRAM_INPUT, i, static_cast<int>(input_properties.size()), input_properties.data(),
								   static_cast<int>(values.size()), NULL, values.data());

		std::string input_name_buffer(name_length, '\0');
		gl.get_program_resource_name(gl_program(), GL_PROGRAM_INPUT, i, static_cast<int>(input_name_buffer.size()), NULL,
									 input_name_buffer.data());
		if (!input_name_buffer.starts_with("gl_")) {
			m_inputs.insert({
				static_cast<unsigned int>(location),
				{std::move(input_name_buffer), static_cast<internal::glsl_type>(var_type), array_size},
			});
		}
	}
}

void tr::shader::find_outputs(const internal::opengl& gl)
{
	/// Properties queried for outputs.
	constexpr std::array<unsigned int, 4> output_properties{GL_TYPE, GL_ARRAY_SIZE, GL_NAME_LENGTH, GL_LOCATION};

	int inputs{0};
	gl.get_program_interface_iv(gl_program(), GL_PROGRAM_OUTPUT, GL_ACTIVE_RESOURCES, &inputs);
	for (int i = 0; i < inputs; ++i) {
		std::array<int, output_properties.size()> values;
		const auto& [var_type, array_size, name_length, location]{values};
		gl.get_program_resource_iv(gl_program(), GL_PROGRAM_OUTPUT, i, static_cast<int>(output_properties.size()), output_properties.data(),
								   static_cast<int>(values.size()), NULL, values.data());

		std::string output_name_buffer(name_length, '\0');
		gl.get_program_resource_name(gl_program(), GL_PROGRAM_OUTPUT, i, static_cast<int>(output_name_buffer.size()), NULL,
									 output_name_buffer.data());
		if (!output_name_buffer.starts_with("gl_")) {
			m_outputs.insert({
				static_cast<unsigned int>(location),
				{std::move(output_name_buffer), static_cast<internal::glsl_type>(var_type), array_size},
			});
		}
	}
}

/// Asserts that a shader uniform exists and is of the correct type.
#define TR_ASSERT_SHADER_UNIFORM(target_type)                                                                                              \
	do {                                                                                                                                   \
		TR_ASSERT(!empty(), "Tried to set a uniform on an empty shader.");                                                                 \
		const opt_ref<internal::glsl_variable> uniform{try_get(m_uniforms, index)};                                                        \
		TR_ASSERT(uniform, "Tried to set uniform with invalid index '{}' in shader {}.", index, *this);                                    \
		TR_ASSERT(uniform->type == internal::as_glsl_type<target_type> && uniform->array_size == 1,                                        \
				  "Tried to set uniform with signature '{}' in shader {} with a value of type '{}'.", *uniform, *this,                     \
				  internal::as_glsl_type<target_type>);                                                                                    \
	} while (0)

/// Asserts that a shader array uniform exists and is of the correct type.
#define TR_ASSERT_SHADER_ARRAY_UNIFORM(target_type)                                                                                        \
	do {                                                                                                                                   \
		TR_ASSERT(!empty(), "Tried to set a uniform on an empty shader.");                                                                 \
		const opt_ref<internal::glsl_variable> uniform{try_get(m_uniforms, index)};                                                        \
		TR_ASSERT(uniform, "Tried to set uniform with invalid index '{}' in shader {}.", index, *this);                                    \
		TR_ASSERT(uniform->type == internal::as_glsl_type<target_type> && uniform->array_size == static_cast<int>(value.size()),           \
				  "Tried to set uniform with signature '{}' in shader {} with a value of type '{}[{}]'.", *uniform, *this,                 \
				  internal::as_glsl_type<target_type>, value.size());                                                                      \
	} while (0)

#else
#define TR_ASSERT_SHADER_UNIFORM(target_type) void(0)
#define TR_ASSERT_SHADER_ARRAY_UNIFORM(target_type) void(0)
#endif

void tr::shader::gl_program_object_deleter::operator()(unsigned int handle) const noexcept
{
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	context->registry().unregister_id(id.get());
#endif
	context->gl().delete_program(handle);
}

//

void tr::shader::set_uniform(int index, bool value) noexcept
{
	TR_ASSERT_SHADER_UNIFORM(bool);

	context().gl().set_program_uniform_1i(gl_program(), index, value);
}

void tr::shader::set_uniform(int index, int value) noexcept
{
	TR_ASSERT_SHADER_UNIFORM(int);

	context().gl().set_program_uniform_1i(gl_program(), index, value);
}

void tr::shader::set_uniform(int index, std::span<const int> value) noexcept
{
	TR_ASSERT_SHADER_ARRAY_UNIFORM(int);

	context().gl().set_program_uniform_1iv(gl_program(), index, static_cast<int>(value.size()), value.data());
}

void tr::shader::set_uniform(int index, glm::ivec2 value) noexcept
{
	TR_ASSERT_SHADER_UNIFORM(glm::ivec2);

	context().gl().set_program_uniform_2i(gl_program(), index, value.x, value.y);
}

void tr::shader::set_uniform(int index, std::span<const glm::ivec2> value) noexcept
{
	TR_ASSERT_SHADER_ARRAY_UNIFORM(glm::ivec2);

	context().gl().set_program_uniform_2iv(gl_program(), index, static_cast<int>(value.size()), value_ptr(value[0]));
}

void tr::shader::set_uniform(int index, glm::ivec3 value) noexcept
{
	TR_ASSERT_SHADER_UNIFORM(glm::ivec3);

	context().gl().set_program_uniform_3i(gl_program(), index, value.x, value.y, value.z);
}

void tr::shader::set_uniform(int index, std::span<const glm::ivec3> value) noexcept
{
	TR_ASSERT_SHADER_ARRAY_UNIFORM(glm::ivec3);

	context().gl().set_program_uniform_3iv(gl_program(), index, static_cast<int>(value.size()), value_ptr(value[0]));
}

void tr::shader::set_uniform(int index, glm::ivec4 value) noexcept
{
	TR_ASSERT_SHADER_UNIFORM(glm::ivec4);

	context().gl().set_program_uniform_4i(gl_program(), index, value.x, value.y, value.z, value.w);
}

void tr::shader::set_uniform(int index, std::span<const glm::ivec4> value) noexcept
{
	TR_ASSERT_SHADER_ARRAY_UNIFORM(glm::ivec4);

	context().gl().set_program_uniform_4iv(gl_program(), index, static_cast<int>(value.size()), value_ptr(value[0]));
}

void tr::shader::set_uniform(int index, unsigned int value) noexcept
{
	TR_ASSERT_SHADER_UNIFORM(unsigned int);

	context().gl().set_program_uniform_1ui(gl_program(), index, value);
}

void tr::shader::set_uniform(int index, std::span<const unsigned int> value) noexcept
{
	TR_ASSERT_SHADER_ARRAY_UNIFORM(unsigned int);

	context().gl().set_program_uniform_1uiv(gl_program(), index, static_cast<int>(value.size()), value.data());
}

void tr::shader::set_uniform(int index, glm::uvec2 value) noexcept
{
	TR_ASSERT_SHADER_UNIFORM(glm::uvec2);

	context().gl().set_program_uniform_2ui(gl_program(), index, value.x, value.y);
}

void tr::shader::set_uniform(int index, std::span<const glm::uvec2> value) noexcept
{
	TR_ASSERT_SHADER_ARRAY_UNIFORM(glm::uvec2);

	context().gl().set_program_uniform_2uiv(gl_program(), index, static_cast<int>(value.size()), value_ptr(value[0]));
}

void tr::shader::set_uniform(int index, glm::uvec3 value) noexcept
{
	TR_ASSERT_SHADER_UNIFORM(glm::uvec3);

	context().gl().set_program_uniform_3ui(gl_program(), index, value.x, value.y, value.z);
}

void tr::shader::set_uniform(int index, std::span<const glm::uvec3> value) noexcept
{
	TR_ASSERT_SHADER_ARRAY_UNIFORM(glm::uvec3);

	context().gl().set_program_uniform_3uiv(gl_program(), index, static_cast<int>(value.size()), value_ptr(value[0]));
}

void tr::shader::set_uniform(int index, glm::uvec4 value) noexcept
{
	TR_ASSERT_SHADER_UNIFORM(glm::uvec4);

	context().gl().set_program_uniform_4ui(gl_program(), index, value.x, value.y, value.z, value.w);
}

void tr::shader::set_uniform(int index, std::span<const glm::uvec4> value) noexcept
{
	TR_ASSERT_SHADER_ARRAY_UNIFORM(glm::uvec4);

	context().gl().set_program_uniform_4uiv(gl_program(), index, static_cast<int>(value.size()), value_ptr(value[0]));
}

void tr::shader::set_uniform(int index, float value) noexcept
{
	TR_ASSERT_SHADER_UNIFORM(float);

	context().gl().set_program_uniform_1f(gl_program(), index, value);
}

void tr::shader::set_uniform(int index, std::span<const float> value) noexcept
{
	TR_ASSERT_SHADER_ARRAY_UNIFORM(float);

	context().gl().set_program_uniform_1fv(gl_program(), index, static_cast<int>(value.size()), value.data());
}

void tr::shader::set_uniform(int index, glm::vec2 value) noexcept
{
	TR_ASSERT_SHADER_UNIFORM(glm::vec2);

	context().gl().set_program_uniform_2f(gl_program(), index, value.x, value.y);
}

void tr::shader::set_uniform(int index, std::span<const glm::vec2> value) noexcept
{
	TR_ASSERT_SHADER_ARRAY_UNIFORM(glm::vec2);

	context().gl().set_program_uniform_2fv(gl_program(), index, static_cast<int>(value.size()), value_ptr(value[0]));
}

void tr::shader::set_uniform(int index, glm::vec3 value) noexcept
{
	TR_ASSERT_SHADER_UNIFORM(glm::vec3);

	context().gl().set_program_uniform_3f(gl_program(), index, value.x, value.y, value.z);
}

void tr::shader::set_uniform(int index, std::span<const glm::vec3> value) noexcept
{
	TR_ASSERT_SHADER_ARRAY_UNIFORM(glm::vec3);

	context().gl().set_program_uniform_3fv(gl_program(), index, static_cast<int>(value.size()), value_ptr(value[0]));
}

void tr::shader::set_uniform(int index, glm::vec4 value) noexcept
{
	TR_ASSERT_SHADER_UNIFORM(glm::vec4);

	context().gl().set_program_uniform_4f(gl_program(), index, value.x, value.y, value.z, value.w);
}

void tr::shader::set_uniform(int index, std::span<const glm::vec4> value) noexcept
{
	TR_ASSERT_SHADER_ARRAY_UNIFORM(glm::vec4);

	context().gl().set_program_uniform_4fv(gl_program(), index, static_cast<int>(value.size()), value_ptr(value[0]));
}

void tr::shader::set_uniform(int index, const glm::mat2& value) noexcept
{
	TR_ASSERT_SHADER_UNIFORM(glm::mat2);

	context().gl().set_program_uniform_matrix2fv(gl_program(), index, 1, false, value_ptr(value));
}

void tr::shader::set_uniform(int index, std::span<const glm::mat2> value) noexcept
{
	TR_ASSERT_SHADER_ARRAY_UNIFORM(glm::mat2);

	context().gl().set_program_uniform_matrix2fv(gl_program(), index, static_cast<int>(value.size()), false, value_ptr(value[0]));
}

void tr::shader::set_uniform(int index, const glm::mat3& value) noexcept
{
	TR_ASSERT_SHADER_UNIFORM(glm::mat3);

	context().gl().set_program_uniform_matrix3fv(gl_program(), index, 1, false, value_ptr(value));
}

void tr::shader::set_uniform(int index, std::span<const glm::mat3> value) noexcept
{
	TR_ASSERT_SHADER_ARRAY_UNIFORM(glm::mat3);

	context().gl().set_program_uniform_matrix3fv(gl_program(), index, static_cast<int>(value.size()), false, value_ptr(value[0]));
}

void tr::shader::set_uniform(int index, const glm::mat4& value) noexcept
{
	TR_ASSERT_SHADER_UNIFORM(glm::mat4);

	context().gl().set_program_uniform_matrix4fv(gl_program(), index, 1, false, value_ptr(value));
}

void tr::shader::set_uniform(int index, std::span<const glm::mat4> value) noexcept
{
	TR_ASSERT_SHADER_ARRAY_UNIFORM(glm::mat4);

	context().gl().set_program_uniform_matrix4fv(gl_program(), index, static_cast<int>(value.size()), false, value_ptr(value[0]));
}

void tr::shader::set_uniform(int index, const glm::mat2x3& value) noexcept
{
	TR_ASSERT_SHADER_UNIFORM(glm::mat2x3);

	context().gl().set_program_uniform_matrix2x3fv(gl_program(), index, 1, false, value_ptr(value));
}

void tr::shader::set_uniform(int index, std::span<const glm::mat2x3> value) noexcept
{
	TR_ASSERT_SHADER_ARRAY_UNIFORM(glm::mat2x3);

	context().gl().set_program_uniform_matrix2x3fv(gl_program(), index, static_cast<int>(value.size()), false, value_ptr(value[0]));
}

void tr::shader::set_uniform(int index, const glm::mat2x4& value) noexcept
{
	TR_ASSERT_SHADER_UNIFORM(glm::mat2x4);

	context().gl().set_program_uniform_matrix2x4fv(gl_program(), index, 1, false, value_ptr(value));
}

void tr::shader::set_uniform(int index, std::span<const glm::mat2x4> value) noexcept
{
	TR_ASSERT_SHADER_ARRAY_UNIFORM(glm::mat2x4);

	context().gl().set_program_uniform_matrix2x4fv(gl_program(), index, static_cast<int>(value.size()), false, value_ptr(value[0]));
}

void tr::shader::set_uniform(int index, const glm::mat3x2& value) noexcept
{
	TR_ASSERT_SHADER_UNIFORM(glm::mat3x2);

	context().gl().set_program_uniform_matrix3x2fv(gl_program(), index, 1, false, value_ptr(value));
}

void tr::shader::set_uniform(int index, std::span<const glm::mat3x2> value) noexcept
{
	TR_ASSERT_SHADER_ARRAY_UNIFORM(glm::mat3x2);

	context().gl().set_program_uniform_matrix3x2fv(gl_program(), index, static_cast<int>(value.size()), false, value_ptr(value[0]));
}

void tr::shader::set_uniform(int index, const glm::mat3x4& value) noexcept
{
	TR_ASSERT_SHADER_UNIFORM(glm::mat3x4);

	context().gl().set_program_uniform_matrix3x4fv(gl_program(), index, 1, false, value_ptr(value));
}

void tr::shader::set_uniform(int index, std::span<const glm::mat3x4> value) noexcept
{
	TR_ASSERT_SHADER_ARRAY_UNIFORM(glm::mat3x4);

	context().gl().set_program_uniform_matrix3x4fv(gl_program(), index, static_cast<int>(value.size()), false, value_ptr(value[0]));
}

void tr::shader::set_uniform(int index, const glm::mat4x2& value) noexcept
{
	TR_ASSERT_SHADER_UNIFORM(glm::mat4x2);

	context().gl().set_program_uniform_matrix4x2fv(gl_program(), index, 1, false, value_ptr(value));
}

void tr::shader::set_uniform(int index, std::span<const glm::mat4x2> value) noexcept
{
	TR_ASSERT_SHADER_ARRAY_UNIFORM(glm::mat4x2);

	context().gl().set_program_uniform_matrix4x2fv(gl_program(), index, static_cast<int>(value.size()), false, value_ptr(value[0]));
}

void tr::shader::set_uniform(int index, const glm::mat4x3& value) noexcept
{
	TR_ASSERT_SHADER_UNIFORM(glm::mat4x3);

	context().gl().set_program_uniform_matrix4x3fv(gl_program(), index, 1, false, value_ptr(value));
}

void tr::shader::set_uniform(int index, std::span<const glm::mat4x3> value) noexcept
{
	TR_ASSERT_SHADER_ARRAY_UNIFORM(glm::mat4x3);

	context().gl().set_program_uniform_matrix4x3fv(gl_program(), index, static_cast<int>(value.size()), false, value_ptr(value[0]));
}

void tr::shader::set_sampler_uniform(int index, texture_view value)
{
	TR_ASSERT(!empty(), "Tried to set a uniform on an empty shader.");
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	const auto uniform_it{m_uniforms.find(index)};
	TR_ASSERT(uniform_it != m_uniforms.end(), "Tried to set uniform with invalid index '{}' in shader {}.", index, *this);
	TR_ASSERT(uniform_it->second.type == internal::glsl_type::sampler2D && uniform_it->second.array_size == 1,
			  "Tried to set uniform with signature '{}' in shader {} with a value of type 'sampler2D'.", uniform_it->second, *this);
#endif

	auto unit_it{m_texture_units.find(index)};
	if (unit_it == m_texture_units.end()) {
		unit_it = m_texture_units.insert({index, internal::texture_unit{context()}}).first;
		context().gl().set_program_uniform_1i(gl_program(), index, unit_it->second.handle());
	}
	unit_it->second.set(value);
}

void tr::shader::set_image_uniform(int index, mutable_texture_view texture, image_access access)
{
	TR_ASSERT(!empty(), "Tried to set a uniform on an empty shader.");
#ifdef TR_ENABLE_CHECKED_GRAPHICS
	const auto uniform_it{m_uniforms.find(index)};
	TR_CHECKED_GRAPHICS_ASSERT(uniform_it != m_uniforms.end(), "Tried to set uniform with invalid index '{}' in shader {}.", index, *this);
	TR_CHECKED_GRAPHICS_ASSERT(uniform_it->second.type == internal::glsl_type::image2D && uniform_it->second.array_size == 1,
							   "Tried to set uniform with signature '{}' in shader {} with a value of type 'image2D'.", uniform_it->second,
							   *this);
#endif

	auto unit_it{m_image_units.find(index)};
	if (unit_it == m_image_units.end()) {
		unit_it = m_image_units.insert({index, internal::image_unit{context()}}).first;
		context().gl().set_program_uniform_1i(gl_program(), index, unit_it->second.handle());
	}
	unit_it->second.set(texture, access);
}

void tr::shader::set_storage_buffer(unsigned int index, sized_graphics_buffer_view buffer) noexcept
{
	TR_ASSERT(!empty(), "Tried to set a storage buffer on an empty shader.");
	TR_ASSERT(&context() == &buffer.context(), "Tried to set a storage buffer to shader on a different context.");

	context().gl().bind_buffer_range(GL_SHADER_STORAGE_BUFFER, index, buffer.gl_buffer(), 0, buffer.size());
}

void tr::shader::set_uniform_buffer(unsigned int index, graphics_buffer_view buffer) noexcept
{
	TR_ASSERT(!empty(), "Tried to set a uniform buffer on an empty shader.");
	TR_ASSERT(&context() == &buffer.context(), "Tried to set a uniform buffer to shader on a different context.");

	context().gl().bind_buffer_base(GL_UNIFORM_BUFFER, index, buffer.gl_buffer());
}

//

void tr::shader::set_label(std::string_view label) noexcept
{
	TR_ASSERT(!empty(), "Tried to set the label of an empty shader.");

	context().gl().set_object_label(GL_PROGRAM, gl_program(), static_cast<int>(label.size()), label.data());
}

//

bool tr::shader::empty() const noexcept
{
	return !m_program;
}

tr::graphics_context& tr::shader::context() const noexcept
{
	TR_ASSERT(!empty(), "Tried to get the context of an empty shader.");

	return *m_program.get_deleter().context;
}

std::string tr::shader::label() const
{
	TR_ASSERT(!empty(), "Tried to get the label of an empty shader.");

	const internal::opengl& gl{context().gl()};

	int label_length;
	gl.get_object_label(GL_PROGRAM, gl_program(), 0, &label_length, nullptr);
	if (label_length > 0) {
		std::string label_string(label_length, '\0');
		gl.get_object_label(GL_PROGRAM, gl_program(), label_length + 1, nullptr, label_string.data());
		return label_string;
	}
	else {
		return "<unnamed>";
	}
}

unsigned int tr::shader::gl_program() const noexcept
{
	return m_program.get();
}

tr::internal::graphics_object_id tr::shader::id() const noexcept
{
	return m_program.get_deleter().id.get();
}

#ifdef TR_ENABLE_CHECKED_GRAPHICS
const boost::unordered_flat_map<unsigned int, tr::internal::glsl_variable>& tr::shader::inputs() const noexcept
{
	return m_inputs;
}

const boost::unordered_flat_map<unsigned int, tr::internal::glsl_variable>& tr::shader::outputs() const noexcept
{
	return m_outputs;
}
#endif

//

tr::vertex_shader::vertex_shader(graphics_context& context, zstring_view source, std::string_view label)
	: shader{context, source, GL_VERTEX_SHADER, label}
{
}

tr::vertex_shader tr::load_vertex_shader(graphics_context& context, const std::filesystem::path& path, std::string_view label)
{
	try {
		std::ifstream file{open_file_r(path)};
		vertex_shader shader{context, std::string{std::istreambuf_iterator<char>{file}, std::istreambuf_iterator<char>{}}, label};
		shader.set_label(path.filename().string());
		return shader;
	}
	catch (shader_load_error& err) {
		throw shader_load_error{path.string(), std::string{err.details()}};
	}
	catch (file_not_found&) {
		throw shader_load_error{path.string(), "File not found."};
	}
	catch (file_open_error&) {
		throw shader_load_error{path.string(), "An error occurred when trying to open the file."};
	}
}

//

tr::fragment_shader::fragment_shader(graphics_context& context, zstring_view source, std::string_view label)
	: shader{context, source, GL_FRAGMENT_SHADER, label}
{
}

tr::fragment_shader tr::load_fragment_shader(graphics_context& context, const std::filesystem::path& path, std::string_view label)
{
	try {
		std::ifstream file{open_file_r(path)};
		fragment_shader shader{context, std::string{std::istreambuf_iterator<char>{file}, std::istreambuf_iterator<char>{}}, label};
		shader.set_label(path.filename().string());
		return shader;
	}
	catch (shader_load_error& err) {
		throw shader_load_error{path.string(), std::string{err.details()}};
	}
	catch (file_not_found&) {
		throw shader_load_error{path.string(), "File not found."};
	}
	catch (file_open_error&) {
		throw shader_load_error{path.string(), "An error occurred when trying to open the file."};
	}
}

//

tr::compute_shader::compute_shader(graphics_context& context, zstring_view source, std::string_view label)
	: shader{context, source, GL_COMPUTE_SHADER, label}
{
}

tr::compute_shader tr::load_compute_shader(graphics_context& context, const std::filesystem::path& path, std::string_view label)
{
	try {
		std::ifstream file{open_file_r(path)};
		compute_shader shader{context, std::string{std::istreambuf_iterator<char>{file}, std::istreambuf_iterator<char>{}}, label};
		shader.set_label(path.filename().string());
		return shader;
	}
	catch (shader_load_error& err) {
		throw shader_load_error{path.string(), std::string{err.details()}};
	}
	catch (file_not_found&) {
		throw shader_load_error{path.string(), "File not found."};
	}
	catch (file_open_error&) {
		throw shader_load_error{path.string(), "An error occurred when trying to open the file."};
	}
}
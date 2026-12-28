/// @file
/// @brief Implements timer_query.hpp.

#include "internal/opengl_definitions.hpp"
#include <tr/sysgfx/graphics_context.hpp>
#include <tr/sysgfx/timer_query.hpp>
#include <tr/utility/out_handle.hpp>

//

tr::timer_query::timer_query(graphics_context& context) noexcept
	: m_query{gl_query_object_deleter{context}}
{
	context.gl().generate_queries(1, out_handle{m_query});
}

void tr::timer_query::gl_query_object_deleter::operator()(unsigned int handle) const noexcept
{
	context->gl().delete_queries(1, &handle);
}

//

void tr::timer_query::begin() noexcept
{
	context().gl().begin_query(GL_TIME_ELAPSED, gl_query());
}

void tr::timer_query::end() noexcept
{
	context().gl().end_query(gl_query());
}

//

void tr::timer_query::set_label(std::string_view label) noexcept
{
	context().gl().set_object_label(GL_QUERY, gl_query(), static_cast<int>(label.size()), label.data());
}

//

tr::graphics_context& tr::timer_query::context() const noexcept
{
	return *m_query.get_deleter().context;
}

bool tr::timer_query::has_value() const noexcept
{
	i64 result;
	context().gl().get_query_object_i64v(gl_query(), GL_QUERY_RESULT_AVAILABLE, &result);
	return static_cast<bool>(result);
}

tr::nsecs<tr::i64> tr::timer_query::value() const noexcept
{
	i64 result{};
	context().gl().get_query_object_i64v(gl_query(), GL_QUERY_RESULT, &result);
	return nsecs<tr::i64>{result};
}

std::string tr::timer_query::label() const
{
	const unsigned gl_query{this->gl_query()};
	const internal::opengl& gl{context().gl()};
	int label_length;
	gl.get_object_label(GL_QUERY, gl_query, 0, &label_length, nullptr);
	if (label_length > 0) {
		std::string label_string(label_length, '\0');
		gl.get_object_label(GL_QUERY, gl_query, label_length + 1, nullptr, label_string.data());
		return label_string;
	}
	else {
		return "<unnamed>";
	}
}

unsigned int tr::timer_query::gl_query() const noexcept
{
	if (!m_query) {
		context().gl().generate_queries(1, out_handle{m_query});
	}
	return m_query.get();
}
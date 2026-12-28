/// @file
/// @brief Provides keyboard datatypes and functionality.

/// @ingroup sysgfx
/// @defgroup keyboard Keyboard
/// @brief Contains keyboard datatypes and functionality.

#pragma once
#include <tr/sysgfx/internal/keyboard.hpp>
#include <tr/utility/enum.hpp>
#include <tr/utility/unicode.hpp>

//

namespace tr
{
	/// @ingroup keyboard
	/// @brief Physical keycode.
	enum class scancode
	{
		/// @brief Unknown scan code.
		unknown,

		/// @hideinitializer
		a = 4,

		b,

		c,

		d,

		e,

		f,

		g,

		h,

		i,

		j,

		k,

		l,

		m,

		n,

		o,

		p,

		q,

		r,

		s,

		t,

		u,

		v,

		w,

		x,

		y,

		z,

		top_row_1,

		top_row_2,

		top_row_3,

		top_row_4,

		top_row_5,

		top_row_6,

		top_row_7,

		top_row_8,

		top_row_9,

		top_row_0,

		enter,

		escape,

		backspace,

		tab,

		space,

		minus,

		equals,

		left_bracket,

		right_bracket,

		backslash,

		hash,

		semicolon,

		apostrophe,

		grave,

		comma,

		period,

		slash,

		capslock,

		f1,

		f2,

		f3,

		f4,

		f5,

		f6,

		f7,

		f8,

		f9,

		f10,

		f11,

		f12,

		print_screen,

		scroll_lock,

		pause,

		insert,

		home,

		page_up,

		delete_,

		end,

		page_down,

		right,

		left,

		down,

		up,

		num_lock,

		keypad_divide,

		keypad_multiply,

		keypad_minus,

		keypad_plus,

		keypad_enter,

		keypad_1,

		keypad_2,

		keypad_3,

		keypad_4,

		keypad_5,

		keypad_6,

		keypad_7,

		keypad_8,

		keypad_9,

		keypad_0,

		keypad_period,

		nonus_backslash,

		application,

		/// @hideinitializer
		lctrl = 224,

		lshift,

		lalt,

		lwin,

		rctrl,

		rshift,

		ralt,

		rwin
	};

	/// @ingroup keyboard
	/// @brief Converts a string to a scancode.
	/// @param string Scancode string.
	/// @return Scancode associated with the string, or `scancode::unknown`.
	[[nodiscard]] constexpr scancode to_scancode(std::string_view string) noexcept
	{
		for (usize i = 0; i < internal::scancode_names.size(); ++i) {
			if (!internal::scancode_names[i].empty() && internal::scancode_names[i] == string) {
				return static_cast<scancode>(i);
			}
		}
		return tr::scancode::unknown;
	}

	/// @ingroup keyboard
	/// @brief Returns the name of a scancode.
	/// @param scancode Scancode to get the name of.
	/// @return Name of the scancode.
	[[nodiscard]] zstring_view name(scancode scancode) noexcept;

	/// @ingroup keyboard
	/// @brief Returns the localized name of a scancode.
	/// @param scancode Scancode to get the localized name of.
	/// @return Localized name of the scancode.
	[[nodiscard]] zstring_view localized_name(scancode scancode) noexcept;

	//

	/// @ingroup keyboard
	/// @brief Labelled keycode.
	/// @details All unicode codepoints are valid keycode values.
	enum class keycode
	{
		/// @brief Unknown keycode.
		unknown,

		/// @hideinitializer
		capslock = 0x40000039,

		f1,

		f2,

		f3,

		f4,

		f5,

		f6,

		f7,

		f8,

		f9,

		f10,

		f11,

		f12,

		print_screen,

		scroll_lock,

		pause,

		insert,

		home,

		page_up,

		delete_,

		end,

		page_down,

		right,

		left,

		down,

		up,

		num_lock,

		keypad_divide,

		keypad_multiply,

		keypad_minus,

		keypad_plus,

		keypad_enter,

		keypad_1,

		keypad_2,

		keypad_3,

		keypad_4,

		keypad_5,

		keypad_6,

		keypad_7,

		keypad_8,

		keypad_9,

		keypad_0,

		keypad_period,

		/// @hideinitializer
		application = 0x40000065,

		/// @hideinitializer
		lctrl = 0x400000e0,

		lshift,

		lalt,

		lwin,

		rctrl,

		rshift,

		ralt,

		rwin
	};

	/// @ingroup keyboard
	/// @brief Converts a string to a keycode.
	/// @param string Keycode string.
	/// @return Keycode associated with the string, or `keycode::unknown`.
	[[nodiscard]] constexpr keycode to_keycode(zstring_view string) noexcept
	{
		if (string.empty()) {
			return keycode::unknown;
		}

		if (utf8::length(string) == 1) {
			return static_cast<keycode>(case_folded(utf8::to_cp(string.begin())));
		}

		if (string == "Backspace") {
			return keycode{'\b'};
		}
		else if (string == "Tab") {
			return keycode{'\t'};
		}
		else if (string == "Enter") {
			return keycode{'\r'};
		}
		else if (string == "Escape") {
			return keycode{'\x1B'};
		}
		else if (string == "Delete") {
			return keycode{'\x7F'};
		}

		const scancode scan{to_scancode(string)};
		if (std::to_underlying(scan) >= 57) {
			return keycode{std::to_underlying(scan) | (1 << 30)};
		}

		return keycode::unknown;
	}

	/// @ingroup keyboard
	/// @brief Returns the name of a keycode.
	/// @param key Keycode to get the name of.
	/// @return Name of the keycode.
	[[nodiscard]] zstring_view name(keycode key) noexcept;

	//

	/// @ingroup keyboard
	/// @brief Key modifier bitmasks.
	enum class keymod : u16
	{
		/// @brief No held keyboard modifiers.
		/// @hideinitializer
		none = 0x0000,

		/// @brief Left-or-right shift key held.
		/// @hideinitializer
		shift = 0x0003,

		/// @brief Left-or-right ctrl key held.
		/// @hideinitializer
		ctrl = 0x00C0,

		/// @brief Left-or-right alt key held.
		/// @hideinitializer
		alt = 0x0300,

		/// @brief Unknown keyboard modifiers.
		/// @hideinitializer
		unknown = 0xFFFF
	};

	/// @cond implementation_details
	TR_DEFINE_ENUM_BITMASK_OPERATORS(keymod);
	/// @endcond

	//

	inline namespace literals
	{
		/// @ingroup keyboard
		/// @brief Namespace containing keyboard literals.
		inline namespace keyboard_literals
		{
			/// @brief Constructs a scancode matching a string.
			/// @param string Scancode string.
			/// @param size Scancode string length.
			/// @return Matching scancode.
			[[nodiscard]] consteval scancode operator""_scan(const char* string, usize size) noexcept
			{
				const scancode result{to_scancode(std::string_view{string, size})};
				if (result == scancode::unknown) {
					std::unreachable();
				}
				return result;
			}

			/// @brief Constructs a keycode matching a string.
			/// @param string Keycode string.
			/// @return Matching keycode.
			[[nodiscard]] consteval keycode operator""_key(const char* string, usize) noexcept
			{
				const keycode result{to_keycode(string)};
				if (result == keycode::unknown) {
					std::unreachable();
				}
				return result;
			}
		} // namespace keyboard_literals
	} // namespace literals
} // namespace tr

//

#ifndef TR_DOXYGEN
/// @ingroup keyboard
/// @brief Scancode hasher.
template <>
struct boost::hash<tr::scancode>
{
	/// @brief Hashes a scancode.
	/// @param code Scancode to hash.
	/// @return Scancode hash.
	constexpr std::size_t operator()(tr::scancode code) const noexcept
	{
		return static_cast<std::size_t>(code);
	}
};

/// @ingroup keyboard
/// @brief Keycode hasher.
template <>
struct boost::hash<tr::keycode>
{
	/// @brief Hashes a keycode.
	/// @param code Keycode to hash.
	/// @return Keycode hash.
	constexpr std::size_t operator()(tr::keycode code) const noexcept
	{
		return static_cast<std::size_t>(code);
	}
};
#endif

//

/// @ingroup keyboard
/// @brief Scancode formatter.
/// @details Scancodes may be output with their default name (empty format specification) or with their localized name (L in the format
/// specification).
template <>
struct std::formatter<tr::scancode>
{
  public:
	/// @brief Parses the format specification.
	/// @tparam ParseContext Parsing context type.
	/// @param context Parsing context.
	/// @return Iterator to the end of the parsed specification.
	template <typename ParseContext>
	constexpr ParseContext::iterator parse(ParseContext& context)
	{
		if (context.begin() == context.end() || *context.begin() == '}') {
			return context.begin();
		}

		auto it{context.begin()};
		if (*it == 'L') {
			m_localize = true;
			++it;
		}
		if (*it != '}') {
			throw std::format_error{"Invalid scancode format specification."};
		}
		return it;
	}

	/// @brief Formats a scancode.
	/// @tparam FormatContext Formatting context type.
	/// @param scan Scancode to format.
	/// @param context Formatting context.
	template <typename FormatContext>
	FormatContext::iterator format(tr::scancode scan, FormatContext& context) const
	{
		return std::format_to(context.out(), "{}", m_localize ? tr::localized_name(scan) : tr::name(scan));
	}

  private:
	/// @brief Whether the scancode name should be localized.
	bool m_localize{false};
};

/// @ingroup keyboard
/// @brief Keycode formatter.
template <>
struct std::formatter<tr::keycode>
{
	/// @brief Parses the format specification.
	/// @tparam ParseContext Parsing context type.
	/// @param context Parsing context.
	/// @return Iterator to the end of the parsed specification.
	template <typename ParseContext>
	constexpr ParseContext::iterator parse(ParseContext& context)
	{
		if (context.begin() != context.end() && *context.begin() != '}') {
			throw std::format_error{"Invalid keycode format specification."};
		}
		return context.begin();
	}

	/// @brief Formats a keycode.
	/// @tparam FormatContext Formatting context type.
	/// @param key Keycode to format.
	/// @param context Formatting context.
	template <typename FormatContext>
	FormatContext::iterator format(tr::keycode key, FormatContext& context) const
	{
		return std::format_to(context.out(), "{}", tr::name(key));
	}
};
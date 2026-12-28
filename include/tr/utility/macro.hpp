/// @file
/// @brief Provides macro utilities.

#pragma once
#include <tr/utility/common.hpp>

//

/// @ingroup meta
/// @brief Checks whether a compiler supports a built-in function.
/// @details Only GCC and Clang support querying for built-ins.
/// @param builtin Name of the built-in function to check for.
/// @hideinitializer
#ifdef __has_builtin
#define TR_HAS_BUILTIN(builtin) __has_builtin(builtin)
#else
#define TR_HAS_BUILTIN(builtin) false
#endif

//

/// @cond implementation_details
/// @ingroup meta
#ifdef TR_ENABLE_ASSERTS
#define TR_IMPL_UNREACHABLE(file, line)                                                                                                    \
	do {                                                                                                                                   \
		std::println(stderr, "Unreachable code section reached at " file ":" TR_STRINGIFY(line) ", aborting.");                            \
		std::abort();                                                                                                                      \
	} while (0)
#endif
/// @endcond

/// @ingroup meta
/// @brief Marks a code segment as unreachable.
/// @details If `TR_ENABLE_ASSERTS` is defined, it logs an error message and aborts the program. Otherwise, `std::unreachable()` is invoked.
/// @hideinitializer
#ifdef TR_ENABLE_ASSERTS
#define TR_UNREACHABLE TR_IMPL_UNREACHABLE(TR_FILENAME, __LINE__)
#else
#define TR_UNREACHABLE std::unreachable()
#endif

//

/// @cond implementation_details
/// @ingroup meta
#define TR_IMPL_STRINGIFY(x) #x
/// @endcond

/// @ingroup meta
/// @brief Expands `x` into its string representation.
/// @param x Expression that will be stringified.
/// @hideinitializer
#define TR_STRINGIFY(x) TR_IMPL_STRINGIFY(x)

//

/// @cond implementation_details
/// @ingroup meta
#define TR_IMPL_JOIN(x, y) x##y
/// @endcond

/// @ingroup meta
/// @brief Joins `x` and `y`.
/// @param x, y Expressions to join.
/// @hideinitializer
#define TR_JOIN(x, y) TR_IMPL_JOIN(x, y)

//

/// @ingroup meta
/// @brief Circumvents macros taking expressions with macros as multiple arguments.
/// @param ... An expression with commas.
/// @hideinitializer
#define TR_MACRO_COMMA_GUARD(...) __VA_ARGS__

//

/// @ingroup meta
/// @brief Expands into a string literal of the source filename.
/// @note May fall back to the full path if not supported by the compiler.
/// @hideinitializer
#if defined(__GNUG__) || defined(__clang__)
#define TR_FILENAME __FILE_NAME__
#else
#define TR_FILENAME __FILE__
#endif

//

/// @cond implementation_details
/// @ingroup meta
#ifdef TR_ENABLE_ASSERTS
#define TR_IMPL_ASSERT(condition, file, line, fmt, ...)                                                                                    \
	do {                                                                                                                                   \
		if (!(condition)) [[unlikely]] {                                                                                                   \
			std::println(stderr, "Assertion failed at " file ":" TR_STRINGIFY(line) ":");                                                  \
			std::println(stderr, fmt __VA_OPT__(, ) __VA_ARGS__);                                                                          \
			std::abort();                                                                                                                  \
		}                                                                                                                                  \
	} while (0)
#endif
/// @endcond

/// @ingroup meta
/// @brief Custom assertion macro.
/// @details
/// If `TR_ENABLE_ASSERTS` is defined, it checks if condition is true, and if not, logs a formatted error message and aborts the program.
///
/// If `TR_ENABLE_ASSERTS` is not defined, the macro does nothing.
///
/// Error formatting is done through `std::format`, so `fmt` must be a valid format string and all further arguments must be formattable.
/// @param condition Condition that must evaluate to `true`.
/// @param fmt Error message format string.
/// @param ... Formatting arguments.
/// @hideinitializer
#ifdef TR_ENABLE_ASSERTS
#define TR_ASSERT(condition, fmt, ...) TR_IMPL_ASSERT(condition, TR_FILENAME, __LINE__, fmt, __VA_ARGS__)
#else
#define TR_ASSERT(condition, fmt, ...) void(0)
#endif

/// @ingroup meta
/// @brief Custom assertion variable macro.
/// @details
/// If `TR_ENABLE_ASSERTS` is defined, the variable is decalred and initialized as written.
///
/// If `TR_ENABLE_ASSERTS` is not defined, the macro does nothing.
/// @param ... Variable declaration.
/// @hideinitializer
#ifdef TR_ENABLE_ASSERTS
#define TR_ASSERT_VARIABLE(...) __VA_ARGS__
#else
#define TR_ASSERT_VARIABLE(...) void(0)
#endif

//

/// @ingroup meta
/// @brief Returns a character pointer representation of a standard path.
/// @param path Standard path.
/// @note The resulting pointer should always be assumed to be a temporary.
/// @returns Character pointer representation of `path`.
/// @hideinitializer
#ifdef _WIN32
#define TR_PATH_CSTR(path) (path).string().c_str()
#else
#define TR_PATH_CSTR(path) (path).c_str()
#endif

//

/// @ingroup meta
/// @brief Disables the default specialization of a templated variable with an error.
/// @hideinitializer
#define TR_UNSPECIALIZED_VARIABLE_TEMPLATE(template_arg, return_type, message)                                                             \
	[] -> return_type {                                                                                                                    \
		static_assert(false, message);                                                                                                     \
		TR_UNREACHABLE;                                                                                                                    \
	}()

/// @file
/// @brief Includes all headers from the utility module.
/// @details
/// The utility module provides mostly helper functionality supplemental to the other modules.

#pragma once
#include <tr/utility/alignment.hpp>                 // IWYU pragma: export
#include <tr/utility/angle.hpp>                     // IWYU pragma: export
#include <tr/utility/apply.hpp>                     // IWYU pragma: export
#include <tr/utility/arithmetic_concepts.hpp>       // IWYU pragma: export
#include <tr/utility/atlas_entries.hpp>             // IWYU pragma: export
#include <tr/utility/atlas_packer.hpp>              // IWYU pragma: export
#include <tr/utility/benchmark.hpp>                 // IWYU pragma: export
#include <tr/utility/binary_io.hpp>                 // IWYU pragma: export
#include <tr/utility/binary_io_specializations.hpp> // IWYU pragma: export
#include <tr/utility/chrono.hpp>                    // IWYU pragma: export
#include <tr/utility/circle.hpp>                    // IWYU pragma: export
#include <tr/utility/color_cast.hpp>                // IWYU pragma: export
#include <tr/utility/color_hex_code.hpp>            // IWYU pragma: export
#include <tr/utility/copy_qualifiers.hpp>           // IWYU pragma: export
#include <tr/utility/defer.hpp>                     // IWYU pragma: export
#include <tr/utility/dynamic_ref_cast.hpp>          // IWYU pragma: export
#include <tr/utility/encryption.hpp>                // IWYU pragma: export
#include <tr/utility/enum.hpp>                      // IWYU pragma: export
#include <tr/utility/exception.hpp>                 // IWYU pragma: export
#include <tr/utility/format_concepts.hpp>           // IWYU pragma: export
#include <tr/utility/hash_concepts.hpp>             // IWYU pragma: export
#include <tr/utility/hash_map.hpp>                  // IWYU pragma: export
#include <tr/utility/hsv.hpp>                       // IWYU pragma: export
#include <tr/utility/inplace_string.hpp>            // IWYU pragma: export
#include <tr/utility/inplace_vector.hpp>            // IWYU pragma: export
#include <tr/utility/integer.hpp>                   // IWYU pragma: export
#include <tr/utility/iostream.hpp>                  // IWYU pragma: export
#include <tr/utility/iterator_concepts.hpp>         // IWYU pragma: export
#include <tr/utility/iterator_interface.hpp>        // IWYU pragma: export
#include <tr/utility/localization_map.hpp>          // IWYU pragma: export
#include <tr/utility/localization_script.hpp>       // IWYU pragma: export
#include <tr/utility/localization_script_error.hpp> // IWYU pragma: export
#include <tr/utility/lock_free_queue.hpp>           // IWYU pragma: export
#include <tr/utility/macro.hpp>                     // IWYU pragma: export
#include <tr/utility/math.hpp>                      // IWYU pragma: export
#include <tr/utility/matrix.hpp>                    // IWYU pragma: export
#include <tr/utility/norm_cast.hpp>                 // IWYU pragma: export
#include <tr/utility/opt_ref.hpp>                   // IWYU pragma: export
#include <tr/utility/optional_result.hpp>           // IWYU pragma: export
#include <tr/utility/optional_variant.hpp>          // IWYU pragma: export
#include <tr/utility/out_handle.hpp>                // IWYU pragma: export
#include <tr/utility/pack_traits.hpp>               // IWYU pragma: export
#include <tr/utility/pointer_iterator.hpp>          // IWYU pragma: export
#include <tr/utility/range_concepts.hpp>            // IWYU pragma: export
#include <tr/utility/ranges.hpp>                    // IWYU pragma: export
#include <tr/utility/rectangle.hpp>                 // IWYU pragma: export
#include <tr/utility/rectangle_edges.hpp>           // IWYU pragma: export
#include <tr/utility/ref.hpp>                       // IWYU pragma: export
#include <tr/utility/result.hpp>                    // IWYU pragma: export
#include <tr/utility/rgb.hpp>                       // IWYU pragma: export
#include <tr/utility/rgba.hpp>                      // IWYU pragma: export
#include <tr/utility/rng.hpp>                       // IWYU pragma: export
#include <tr/utility/specialization_of.hpp>         // IWYU pragma: export
#include <tr/utility/string_literal.hpp>            // IWYU pragma: export
#include <tr/utility/string_pool.hpp>               // IWYU pragma: export
#include <tr/utility/temporary_file.hpp>            // IWYU pragma: export
#include <tr/utility/timer.hpp>                     // IWYU pragma: export
#include <tr/utility/type_name.hpp>                 // IWYU pragma: export
#include <tr/utility/unicode.hpp>                   // IWYU pragma: export
#include <tr/utility/unique_handle.hpp>             // IWYU pragma: export
#include <tr/utility/utf8.hpp>                      // IWYU pragma: export
#include <tr/utility/variant.hpp>                   // IWYU pragma: export
#include <tr/utility/vector.hpp>                    // IWYU pragma: export
#include <tr/utility/zstring_view.hpp>              // IWYU pragma: export
#include <tr/utility/zstring_view_zspan.hpp>        // IWYU pragma: export

/// @brief Namespace containing all tr functionality
namespace tr
{
	/// @brief Namespace containing all aliases defined by tr.
	inline namespace aliases
	{
	}
	/// @brief Namespace containing all literals defined by tr.
	inline namespace literals
	{
	}
} // namespace tr

// clang-format off
/// @defgroup utility Utility module
/// @brief Contains functionality from the utility module.
/// @details The utility module provides mostly helper functionality supplemental to the other modules.

	/// @defgroup color Colors
	/// @brief Contains color datatypes, casting, and hex code conversion functionality.
	/// @ingroup utility

	/// @defgroup containers Containers
	/// @brief Contains various container types.
	/// @ingroup utility

		/// @ingroup containers
		/// @defgroup handle Handles
		/// @brief Contains handle management utilities.

		/// @ingroup containers
		/// @defgroup localization Localization
		/// @brief Contains `tr::localization_map` and localization script parsing support.

	/// @defgroup math Math and geometry
	/// @brief Contains math and geometry utilities.
	/// @ingroup utility

	/// @defgroup meta Metaprogramming
	/// @brief Contains concepts, macros, mixins, and type traits.
	/// @ingroup utility

	/// @defgroup wrappers Wrappers
	/// @brief Contains ergonomic wrappers over existing functionality.
	/// @ingroup utility
// clang-format on
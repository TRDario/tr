/// @file
/// @brief Provides functions for getting standard directories.

/// @ingroup sysgfx
/// @defgroup path Standard paths
/// @brief Provides functions for getting standard directories.

#pragma once
#include <tr/utility/exception.hpp>

//

namespace tr
{
	/// @ingroup path
	/// @brief Error thrown when getting a standard path fails.
	class path_error final : public exception
	{
	  public:
		/// Creates a path error.
		/// @param description Description of the error.
		[[nodiscard]] path_error(std::string_view description) noexcept;

		//

		/// @brief Returns the name of the error.
		/// @return `"Path error"`.
		[[nodiscard]] std::string_view name() const noexcept override;

		/// @brief Returns the description of the error.
		/// @return Description of the error.
		[[nodiscard]] std::string_view description() const noexcept override;

		/// @brief Returns further details about the error.
		/// @return Always empty.
		[[nodiscard]] std::string_view details() const noexcept override;

	  private:
		/// Description of the error.
		std::string_view m_description;
	};

	//

	/// @ingroup path
	/// @brief Returns a path to the executable directory.
	/// @return Path to the executable directory.
	[[nodiscard]] std::filesystem::path executable_directory();

	/// @ingroup path
	/// @brief Returns a path to a safe user directory where data can be stored.
	/// @details On Windows this is in %appdata%, while on Linux this is in ~/.local/share.
	/// @exception path_error If getting the path failed.
	/// @return Path to the user directory.
	[[nodiscard]] std::filesystem::path user_directory();
} // namespace tr
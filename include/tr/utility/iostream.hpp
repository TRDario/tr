/// @file
/// @brief Provides input/output stream utilities.

/// @ingroup utility
/// @defgroup iostream Input/output streams
/// @brief Contains input/output stream utilities.

#pragma once
#include <tr/utility/exception.hpp>

//

namespace tr
{
	/// @ingroup iostream
	/// @brief Exception thrown when a file is not found.
	class file_not_found final : public exception
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an exception.
		/// @param path Path to the file that wasn't found.
		[[nodiscard]] file_not_found(std::string_view path);

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns the name of the error.
		/// @return `"File not found"`.
		[[nodiscard]] std::string_view name() const noexcept override;

		/// @brief Returns the description of the error.
		/// @return Path to the file that wasn't found.
		[[nodiscard]] std::string_view description() const noexcept override;

		/// @brief Returns further details about the error.
		/// @return Always empty.
		[[nodiscard]] std::string_view details() const noexcept override;

		//

		/// @brief Returns the path to the file that wasn't found.
		/// @return Path to the file that wasn't found.
		[[nodiscard]] const std::string& path() const noexcept;

		/// @}

	  private:
		/// @brief Path to the affected file.
		std::string m_path;
	};

	/// @ingroup iostream
	/// @brief Exception thrown when file opening fails.
	class file_open_error final : public exception
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an exception.
		/// @param path Path to the file that failed to open.
		[[nodiscard]] file_open_error(std::string_view path);

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns the name of the error.
		/// @return `"File opening error"`.
		[[nodiscard]] std::string_view name() const noexcept override;

		/// @brief Returns the description of the error.
		/// @return Path to the file whose opening failed.
		[[nodiscard]] std::string_view description() const noexcept override;

		/// @brief Returns further details about the error.
		/// @return Always empty.
		[[nodiscard]] std::string_view details() const noexcept override;

		//

		/// @brief Returns the path to the file that failed to open.
		/// @return Path to the file that failed to open.
		[[nodiscard]] const std::string& path() const noexcept;

		/// @}

	  private:
		/// @brief Path to the affected file.
		std::string m_path;
	};

	//

	/// @ingroup iostream
	/// @brief Opens a file for writing with extra checks.
	/// @param path Path to the file to open.
	/// @param openmode Stream opening mode.
	/// @exception file_open_error If opening the file failed.
	/// @return Output stream to the file at `path`.
	[[nodiscard]] std::ofstream open_file_w(const std::filesystem::path& path, std::ios::openmode openmode = std::ios::out);

	/// @ingroup iostream
	/// @brief Opens a file for reading with extra checks.
	/// @param path Path to the file to open.
	/// @param openmode Stream opening mode.
	/// @exception file_not_found If the file was not found.
	/// @exception file_open_error If opening the file failed.
	/// @return Input stream to the file at `path`.
	[[nodiscard]] std::ifstream open_file_r(const std::filesystem::path& path, std::ios::openmode openmode = std::ios::in);

	//

	/// @ingroup iostream
	/// @brief Checks whether a stream has reached end-of-file.
	/// @param stream Stream to check for EOF.
	/// @return `true` if the stream reached EOF, `false` otherwise.
	[[nodiscard]] bool reached_eof(std::istream& stream);
} // namespace tr
/// @file
/// @brief Provides `tr::audio_device` and related functionality.

/// @ingroup audio
/// @defgroup audio_device Audio device
/// @brief Contains `tr::audio_device` and related functionality.

#pragma once
#include <tr/utility/exception.hpp>
#include <tr/utility/zstring_view.hpp>

struct ALCdevice;

//

namespace tr
{
	/// @ingroup audio_device
	/// @brief Error thrown when audio device opening fails.
	struct audio_device_open_error final : public exception
	{
		/// @name Observers
		/// @{

		/// @brief Returns the name of the error.
		/// @return `"Audio device opening error"`.
		[[nodiscard]] std::string_view name() const noexcept override;

		/// @brief Returns the description of the error.
		/// @return Always empty.
		[[nodiscard]] std::string_view description() const noexcept override;

		/// @brief Returns further details about the error.
		/// @return Always empty.
		[[nodiscard]] std::string_view details() const noexcept override;

		/// @}
	};

	/// @ingroup audio_device
	/// @brief Object managing access to a hardware or virtual audio device.
	class audio_device
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Opens an audio device.
		/// @details A list of valid device names can be gotten through available_audio_devices.
		/// @param name Name of the audio device to open. An empty string view (the default) will choose the default audio device.
		/// @exception audio_device_open_error If opening the audio device failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		[[nodiscard]] audio_device(zstring_view name = {});

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns the name of the audio device.
		/// @return Name of the audio device.
		[[nodiscard]] tr::zstring_view name() const noexcept;

		/// @cond al_interop
		/// @brief Returns a pointer to the underlying OpenAL audio device.
		/// @return Pointer to the underlying OpenAL audio device.
		[[nodiscard]] ALCdevice* alc_device() const noexcept;
		/// @endcond

		/// @}

	  private:
		/// @brief OpenAL audio device closer.
		struct alc_device_closer
		{
			/// @brief Closes an OpenAL audio device.
			/// @param device Pointer to an OpenAL audio device.
			static void operator()(ALCdevice* device) noexcept;
		};

		//

		/// @brief Managed pointer to an OpenAL audio device.
		std::unique_ptr<ALCdevice, alc_device_closer> m_device;
	};
} // namespace tr
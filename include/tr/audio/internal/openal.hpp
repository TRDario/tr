/// @file
/// @brief Provides a structure holding OpenAL API functions.

#pragma once

struct ALCcontext;
struct ALCdevice;

//

namespace tr::internal
{
	/// @brief Structure holding OpenAL API functions.
	struct openal
	{
		/// @brief Pointer to alDeleteBuffersDirect.
		void (*delete_buffers)(ALCcontext* context, int n, const unsigned int* buffers) noexcept;

		/// @brief Pointer to alDeleteSourcesDirect.
		void (*delete_sources)(ALCcontext* context, int n, const unsigned int* sources) noexcept;

		/// @brief Pointer to alGenBuffersDirect.
		void (*generate_buffers)(ALCcontext* context, int n, unsigned int* buffers) noexcept;

		/// @brief Pointer to alGenSourcesDirect.
		void (*generate_sources)(ALCcontext* context, int n, unsigned int* sources) noexcept;

		/// @brief Pointer to alGetBufferiDirect.
		void (*get_buffer_property_i)(ALCcontext* context, unsigned int buffer, unsigned int param, int* value) noexcept;

		/// @brief Pointer to alGetBufferivDirect.
		void (*get_buffer_property_iv)(ALCcontext* context, unsigned int source, unsigned int param, int* values) noexcept;

		/// @brief Pointer to alGetErrorDirect.
		unsigned int (*get_error)(ALCcontext* context) noexcept;

		/// @brief Pointer to alGetListenerfDirect.
		void (*get_listener_property_f)(ALCcontext* context, unsigned int param, float* value) noexcept;

		/// @brief Pointer to alGetListenerfvDirect.
		void (*get_listener_property_fv)(ALCcontext* context, unsigned int param, float* values) noexcept;

		/// @brief Pointer to alGetSourcefDirect.
		void (*get_source_property_f)(ALCcontext* context, unsigned int source, unsigned int param, float* value) noexcept;

		/// @brief Pointer to alGetSourcefvDirect.
		void (*get_source_property_fv)(ALCcontext* context, unsigned int source, unsigned int param, float* values) noexcept;

		/// @brief Pointer to alGetSourceiDirect.
		void (*get_source_property_i)(ALCcontext* context, unsigned int source, unsigned int param, int* value) noexcept;

		/// @brief Pointer to alBufferDataDirect.
		void (*set_buffer_data)(ALCcontext* context, unsigned int buffer, unsigned int format, const void* data, int size,
								int sample_rate) noexcept;

		/// @brief Pointer to alBufferivDirect.
		void (*set_buffer_property_iv)(ALCcontext* context, unsigned int buffer, unsigned int param, const int* values) noexcept;

		/// @brief Pointer to alListenerfDirect.
		void (*set_listener_property_f)(ALCcontext* context, unsigned int param, float value) noexcept;

		/// @brief Pointer to alListenerfvDirect.
		void (*set_listener_property_fv)(ALCcontext* context, unsigned int param, const float* values) noexcept;

		/// @brief Pointer to alSourcefDirect.
		void (*set_source_property_f)(ALCcontext* context, unsigned int source, unsigned int param, float value) noexcept;

		/// @brief Pointer to alSourcefvDirect.
		void (*set_source_property_fv)(ALCcontext* context, unsigned int source, unsigned int param, const float* values) noexcept;

		/// @brief Pointer to alSourceiDirect.
		void (*set_source_property_i)(ALCcontext* context, unsigned int source, unsigned int param, int value) noexcept;

		/// @brief Pointer to alSourcePauseDirect.
		void (*source_pause)(ALCcontext* context, unsigned int source) noexcept;

		/// @brief Pointer to alSourcePlayDirect.
		void (*source_play)(ALCcontext* context, unsigned int source) noexcept;

		/// @brief Pointer to alSourceQueueBuffersDirect.
		void (*source_queue_buffers)(ALCcontext* context, unsigned int source, int n, const unsigned int* buffers) noexcept;

		/// @brief Pointer to alSourceStopDirect.
		void (*source_stop)(ALCcontext* context, unsigned int source) noexcept;

		/// @brief Pointer to alSourceUnqueueBuffersDirect.
		void (*source_unqueue_buffers)(ALCcontext* context, unsigned int source, int n, unsigned int* buffers) noexcept;

		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Loads OpenAL functions.
		/// @param device Pointer to an OpenAL device.
		[[nodiscard]] openal(ALCdevice* device) noexcept;

		/// @}
	};
} // namespace tr::internal
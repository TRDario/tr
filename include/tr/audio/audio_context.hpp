/// @file
/// @brief Provides `tr::audio_context` and related functionality.

/// @ingroup audio
/// @defgroup audio_context Audio context
/// @brief Contains `tr::audio_context` and related functionality.

#pragma once
#include <tr/audio/audio_class.hpp>
#include <tr/audio/internal/audio_command.hpp>
#include <tr/audio/internal/openal.hpp>

struct ALCcontext;
struct ALCdevice;
namespace tr
{
	class audio_buffer;
	class audio_device;
	class audio_stream;
	class audio_source;
	struct orientation;
} // namespace tr

//

namespace tr
{
	/// @ingroup audio_context
	/// @brief Error thrown when audio context initialization fails.
	class audio_context_init_error final : public exception
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an audio context initialization error.
		/// @param device Pointer to the audio device the error occurred on.
		[[nodiscard]] audio_context_init_error(ALCdevice* device) noexcept;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns the name of the error.
		/// @return `"Audio context initialization error"`.
		[[nodiscard]] std::string_view name() const noexcept override;

		/// @brief Returns the description of the error.
		/// @return Description of the error.
		[[nodiscard]] std::string_view description() const noexcept override;

		/// @brief Returns further details about the error.
		/// @return Always false.
		[[nodiscard]] std::string_view details() const noexcept override;

		/// @}

	  private:
		/// @brief Description of the error.
		std::string_view m_description;
	};

	//

	/// @ingroup audio_context
	/// @brief Object managing an audio context.
	/// @details
	/// Audio contexts are objects managing OpenAL context and state. All other audio objects are ultimately stored on and associated with
	/// an audio context.
	///
	/// Audio sources may be marked with any combination of tr::audio_class_count audio classes (passed in the form of the
	/// audio_class_mask bitset), each of which has its own gain factor which is multiplied with the base gain set on the source. Each audio
	/// context manages its own set of class gain factors.
	///
	/// `tr::audio_context` objects are associated with an audio device and are not allowed to outlive their parent device.
	/// @threadsafety `tr::audio_context` objects are protected with an internal mutex.
	class audio_context
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an audio context on an audio device.
		/// @param device Reference to the device to create the context on.
		/// @exception audio_context_init_error If creating the audio context failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		[[nodiscard]] audio_context(audio_device& device);

		/// @brief Audio contexts are not copyable.
		audio_context(const audio_context&) = delete;

		/// @brief Audio contexts are not copyable.
		audio_context& operator=(const audio_context&) = delete;

		/// @brief Audio contexts are not movable.
		audio_context(audio_context&&) = delete;

		/// @brief Audio contexts are not movable.
		audio_context& operator=(audio_context&&) = delete;

		/// @}
		/// @name Allocators
		/// @{

		/// @brief Allocates a shared audio buffer pointer.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Shared pointer to a new audio buffer.
		[[nodiscard]] std::shared_ptr<audio_buffer> create_audio_buffer();

		/// @brief Allocates a shared audio source pointer.
		/// @param priority Priority of the audio source.
		/// @exceptionsafety If an exception is thrown, this function leaves the context in almost the same state it previously was, though
		/// a source that was removed to make room for the failed allocation may be deleted (basic exception guarantee).
		/// @return Shared pointer to a new audio source. Result may be null if the source could not be allocated.
		[[nodiscard]] std::shared_ptr<audio_source> create_audio_source(int priority);

		/// @}
		/// @name Modifiers
		/// @{

		/// @brief Sets the master gain factor.
		/// @param gain Master gain factor.
		void set_master_gain(float gain) noexcept;

		/// @brief Sets the gain factor of an audio class.
		/// @param id ID of the class to set the gain factor of.
		/// @param gain Class gain factor.
		void set_class_gain(audio_class_id id, float gain) noexcept;

		/// @brief Sets the position of the listener.
		/// @param position Position of the listener.
		void set_listener_position(glm::vec3 position) noexcept;

		/// @brief Sets the velocity of the listener.
		/// @param velocity Velocity vector of the listener.
		void set_listener_velocity(glm::vec3 velocity) noexcept;

		/// @brief Sets the orientation of the listener.
		/// @param orientation Orientation of the listener.
		void set_listener_orientation(orientation orientation) noexcept;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns the master gain factor.
		/// @return Master gain factor.
		[[nodiscard]] float master_gain() const noexcept;

		/// @brief Returns the gain factor of an audio class.
		/// @param id ID of the class to get the gain factor of.
		/// @return Gain factor of class `id`.
		[[nodiscard]] float class_gain(audio_class_id id) const noexcept;

		/// @brief Returns the position of the listener.
		/// @return Position of the listener.
		[[nodiscard]] glm::vec3 listener_position() const noexcept;

		/// @brief Returns the velocity of the listener.
		/// @return Velocity vector of the listener.
		[[nodiscard]] glm::vec3 listener_velocity() const noexcept;

		/// @brief Returns the orientation of the listener.
		/// @return Orientation of the listener.
		[[nodiscard]] orientation listener_orientation() const noexcept;

		/// @cond al_interop
		/// @brief Returns a pointer to the underlying OpenAL context.
		/// @return Pointer to the underlying OpenAL context.
		[[nodiscard]] ALCcontext* alc_context() const noexcept;
		/// @endcond

		/// @cond implementation_details
		/// @brief Returns a reference to a structure holding the OpenAL API.
		/// @return Reference to a structure holding the OpenAL API.
		[[nodiscard]] const internal::openal& al() const noexcept;
		/// @endcond

		/// @}
		/// @name Operations
		/// @{

		/// @cond implementation_details
		/// @brief Locks the mutex protecting the audio context.
		/// @return Lock guard protecting the audio context.
		[[nodiscard]] std::lock_guard<std::mutex> lock_mutex() noexcept;

		/// @brief Creates an audio command on the context.
		/// @tparam Arg Type of the arguments.
		/// @param source Audio source to command.
		/// @param method Method the command calls when setting the value.
		/// @param begin Initial value of the property being set.
		/// @param end Final value of the property being set.
		/// @param length Length of the command.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		template <typename Arg>
		void create_command(audio_source& source, internal::audio_command<Arg>::method_type method, Arg begin, Arg end, fsecs length)
		{
			const std::lock_guard lock{m_mutex};
			m_commands.emplace_back(std::in_place_type_t<internal::audio_command<Arg>>{}, source, method, begin, end, length);
		}

		/// @brief Creates an audio command on the context.
		/// @tparam Ts Argument types.
		/// @param source Audio source to command.
		/// @param method Method the command calls when setting the value.
		/// @param begin Initial values of the property being set.
		/// @param end Final values of the property being set.
		/// @param length Length of the command.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		template <typename... Args>
		void create_command(audio_source& source, internal::audio_command<Args...>::method_type method, const std::tuple<Args...>& begin,
							const std::tuple<Args...>& end, fsecs length)
		{
			const std::lock_guard lock{m_mutex};
			m_commands.emplace_back(std::in_place_type_t<internal::audio_command<Args...>>{}, source, method, begin, end, length);
		}
		/// @endcond

		/// @}

	  private:
		/// @brief OpenAL context destroyer.
		struct alc_context_destroyer
		{
			/// @brief Destroys an OpenAL context.
			/// @param context Pointer to an OpenAL context.
			static void operator()(ALCcontext* context) noexcept;
		};

		//

		/// @brief Managed pointer to an OpenAL context.
		std::unique_ptr<ALCcontext, alc_context_destroyer> m_context;

		/// @brief OpenAL function pointers.
		internal::openal m_al;

		/// @brief Maximum allowed number of audio sources.
		usize m_max_sources;

		/// @brief Gain multipliers of the audio classes.
		std::array<float, audio_class_count> m_class_gains;

		/// @brief List of audio buffers owned by the audio context.
		std::vector<std::shared_ptr<audio_buffer>> m_buffers;

		/// @brief List of audio sources owned by the audio context.
		std::vector<std::shared_ptr<audio_source>> m_sources;

		/// @brief List of active audio commands.
		std::vector<internal::generic_audio_command> m_commands;

		/// @brief Audio context thread.
		std::jthread m_thread;

		/// @brief Mutex protecting the audio context.
		std::mutex m_mutex;

		/// @name Operations
		/// @{

		/// @brief Audio context thread loop.
		/// @param stoken Thread stop token.
		void thread_loop(std::stop_token stoken) noexcept;

		/// @}
	};
} // namespace tr
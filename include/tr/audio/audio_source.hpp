/// @file
/// @brief Provides `tr::audio_source` and related functionality.

/// @ingroup audio
/// @defgroup audio_source Audio sources
/// @brief Contains `tr::audio_source` and related functionality.

#pragma once
#include <tr/audio/audio_buffer.hpp>
#include <tr/audio/audio_class.hpp>
#include <tr/audio/audio_stream.hpp>
#include <tr/audio/internal/buffered_audio_stream.hpp>
#include <tr/utility/angle.hpp>
#include <tr/utility/inplace_vector.hpp>
#include <tr/utility/optional_variant.hpp>

//

namespace tr
{
	/// @ingroup audio_source
	/// @brief Origin point of an audio source.
	enum class audio_origin : bool
	{
		/// @brief Position is in world coordinates.
		world,

		/// @brief Position is relative to the listener.
		listener
	};

	/// @ingroup audio_source
	/// @brief State of an audio source.
	enum class audio_state : u8
	{
		/// @brief The source has not been played yet.
		initial,

		/// @brief The source is playing.
		playing,

		/// @brief The source is paused.
		paused,

		/// @brief The source stopped playing.
		stopped
	};

	/// @ingroup audio_source
	/// @brief Object managing an audio source.
	/// @details
	/// Audio sources represent a point in 3D space from which audio is played from an attached audio buffer or audio stream.
	///
	/// `tr::audio_source` objects are not intended to be created and managed directly. Rather, their ownership is shared between the user
	/// and the audio context. The user is free to destroy their shared pointer, but the context may keep the buffer alive past that point
	/// if it is actively playing.
	///
	/// Audio sources have an associated priority level that is used when evaluating whether they can get culled; this is what is specified
	/// in the allocation function. The number of audio sources that may exist on a context at one time is potentially very limited (128 by
	/// default), so the only "constructor" (create_audio_source) of audio sources explicitly only tries to allocate one, culling lower or
	/// equal priority sources without any remaining references if necessary.
	class audio_source
	{
	  public:
		/// @name Sentinels
		/// @{

		/// @brief 0-length direction vector representing an omnidirectional audio source.
		static constexpr glm::vec3 omnidirectional{0, 0, 0};

		/// @brief Sentinel value representing the beginning of the audio.
		static constexpr fsecs start{fsecs::zero()};

		/// @brief Sentinel value representing the end of the audio.
		static constexpr fsecs end{fsecs::max()};

		/// @}
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @cond implementation_details
		/// @brief Constructs an empty audio source.
		/// @param context Audio context to create the source on.
		/// @param priority Priority of the source.
		[[nodiscard]] audio_source(audio_context& context, int priority) noexcept;
		/// @endcond

		/// @brief Audio sources are not copyable.
		audio_source(const audio_source&) = delete;

		/// @brief Audio sources are not copyable.
		audio_source& operator=(const audio_source&) = delete;

		/// @brief Audio sources are not movable.
		audio_source(audio_source&&) = delete;

		/// @brief Audio sources are not movable.
		audio_source& operator=(audio_source&&) = delete;

		/// @}
		/// @name Attachments
		/// @{

		/// @brief Attaches an audio buffer to the audio source.
		/// @param buffer Buffer to attach to the audio source.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void attach(std::shared_ptr<audio_buffer> buffer);

		/// @brief Attaches an audio stream to the audio source.
		/// @param stream Stream to attach to the source.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void attach(std::unique_ptr<audio_stream>&& stream);

		/// @brief Removes the current attachment from the audio source.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void remove_attachment();

		/// @}
		/// @name Playback
		/// @{

		/// @brief Returns the playback state of the audio source.
		/// @return Playback state of the audio source.
		[[nodiscard]] audio_state state() const noexcept;

		/// @brief Plays the source.
		/// @exceptionsafety
		/// If nothing is attached to the audio source, or an audio buffer is attached, this function does not throw.
		///
		/// If an exception is thrown and the attached stream's `%looping()`, `tell()`, and `%length()` methods provide at
		/// least a basic exception guarantee, this function also provides a basic exception guarantee.
		void play();

		/// @brief Pauses the source.
		void pause() noexcept;

		/// @brief Stops the source and rewinds it to the beginning.
		/// @exceptionsafety
		/// If nothing is attached to the audio source, or an audio buffer is attached, this function does not throw.
		///
		/// If an audio stream is attached, the weaker exception guarantee of the stream's `seek()` and `sample_rate()` methods holds.
		void stop();

		/// @}
		/// @name Modifiers
		/// @{

		/// @brief Sets the audio classes the source belongs to.
		/// @param class_mask Mask of the audio classes the source belongs to.
		void set_class_mask(const audio_class_mask& class_mask) noexcept;

		/// @brief Sets the pitch (and speed) of the source.
		/// @param pitch Pitch of the source.
		/// @pre `%pitch` must be greater than 0.
		void set_pitch(float pitch) noexcept;

		/// @brief Sets the gain of the source.
		/// @param gain Gain of the source.
		/// @pre `%gain` must be greater than 0.
		void set_gain(float gain) noexcept;

		/// @brief Sets the distance where the source will no longer be attenuated any further.
		/// @param distance Maximum distance of the source.
		/// @pre `distance` must be greater than 0.
		void set_max_distance(float distance) noexcept;

		/// @brief Sets the distance rolloff factor of the source.
		/// @param rolloff Rolloff factor of the source.
		/// @pre `rolloff` must be greater than 0.
		void set_rolloff_factor(float rolloff) noexcept;

		/// @brief Sets the reference distance of the source, where there is no attenuation.
		/// @param distance Reference distance of the source.
		/// @pre `distance` must be greater than 0.
		void set_reference_distance(float distance) noexcept;

		/// @brief Sets the gain multiplier applied when the listener is outside the source's outer cone angle.
		/// @param gain Gain outside cone of the source.
		/// @pre `%gain` must be greater than 0.
		void set_gain_outside_cone(float gain) noexcept;

		/// @brief Sets the width of the inner and outer cones of the source.
		/// @param inner Inner cone width of the source.
		/// @param outer Outer cone width of the source.
		/// @pre `inner` and `outer` must be within the range of [0tr, 1tr) and `inner` must be less than or equal to `outer`.
		void set_cone_widths(angle<float> inner, angle<float> outer) noexcept;

		/// @brief Sets the origin of the source's position.
		/// @param type Origin of the source's position.
		void set_origin(audio_origin type) noexcept;

		/// @brief Sets the position of the source.
		/// @param position Position of the source.
		void set_position(glm::vec3 position) noexcept;

		/// @brief Sets the velocity of the source.
		/// @param velocity Velocity vector of the source.
		void set_velocity(glm::vec3 velocity) noexcept;

		/// @brief Sets the direction of the source cone.
		/// @param direction Direction vector of the source cone.
		void set_direction(glm::vec3 direction) noexcept;

		/// @brief Sets the source's playback position within the source buffer or stream.
		/// @details The set offset is clamped to the length of the audio source's audio.
		/// @param offset Playback position within the source buffer or stream.
		/// @exceptionsafety
		/// If nothing is attached to the audio source, or an audio buffer is attached, this function does not throw.
		///
		/// If an audio stream is attached, an exception is thrown, and the attached stream's `%looping()`, `%tell()`, and `%length()`
		/// methods provide at least a basic exception guarantee, this function also provides a basic exception guarantee.
		void set_offset(fsecs offset);

		/// @brief Sets whether the source is looping.
		/// @param looping Whether the source should loop.
		/// @exceptionsafety
		/// If nothing is attached to the audio source, or an audio buffer is attached, this function does not throw.
		///
		/// If an audio stream is attached, this function provides the same exception guarantee as the attached stream's `%set_looping()`
		/// method.
		void set_looping(bool looping);

		/// @brief Sets a source's loop points.
		/// @details The loop points are clamped to the length of the audio source's audio and reordered so the start goes before the end if
		/// necessary.
		/// @param start Starting loop point in seconds.
		/// @param end Ending loop point in seconds.
		/// @exceptionsafety
		/// If nothing is attached to the audio source, or an audio buffer is attached, this function does not throw.
		///
		/// If an audio stream is attached, this function provides the same exception guarantee as the attached stream's
		/// `%set_loop_points()` method.
		void set_loop_points(fsecs start, fsecs end);

		/// @}
		/// @name Timed modifiers
		/// @{

		/// @brief Sets the pitch (and speed) of the source over time.
		/// @param pitch Target pitch of the source.
		/// @param time Transition time.
		/// @pre `%pitch` must be greater than 0 and `time` must be greater than 0s.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_pitch(float pitch, fsecs time);

		/// @brief Sets the gain of the source over time.
		/// @param gain Target gain of the source.
		/// @param time Transition time.
		/// @pre `%gain` must be greater than 0 and `time` must be greater than 0s.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_gain(float gain, fsecs time);

		/// @brief Sets the distance where the source will no longer be attenuated any further over time.
		/// @param distance Target maximum distance of the source.
		/// @param time Transition time.
		/// @pre `distance` must be greater than 0 and `time` must be greater than 0s.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_max_distance(float distance, fsecs time);

		/// @brief Sets the distance rolloff factor of the source over time.
		/// @param rolloff Target rolloff factor of the source.
		/// @param time Transition time.
		/// @pre `rolloff` must be greater than 0 and `time` must be greater than 0s.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_rolloff_factor(float rolloff, fsecs time);

		/// @brief Sets the reference distance of the source, where there is no attenuation over time.
		/// @param distance Target reference distance of the source.
		/// @param time Transition time.
		/// @pre `distance` must be greater than 0 and `time` must be greater than 0s.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_reference_distance(float distance, fsecs time);

		/// @brief Sets the gain multiplier applied when the listener is outside the source's outer cone angle over time.
		/// @param gain Target gain outside cone of the source.
		/// @param time Transition time.
		/// @pre `%gain` must be greater than 0 and `time` must be greater than 0s.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_gain_outside_cone(float gain, fsecs time);

		/// @brief Sets the width of the inner and outer cones of the source over time.
		/// @param inner Target inner cone width of the source.
		/// @param outer Target outer cone width of the source.
		/// @param time Transition time.
		/// @pre `inner` and `outer` must be within the range of [0tr, 1tr), `inner` must be less than or equal to `outer`, and `time` must
		/// be greater than 0s.
		void set_cone_widths(angle<float> inner, angle<float> outer, fsecs time);

		/// @brief Sets the position of the source over time.
		/// @param position Target position of the source.
		/// @param time Transition time.
		/// @pre `time` must be greater than 0s.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_position(glm::vec3 position, fsecs time);

		/// @brief Sets the velocity of the source over time.
		/// @param velocity Target velocity vector of the source.
		/// @param time Transition time.
		/// @pre `time` must be greater than 0s.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_velocity(glm::vec3 velocity, fsecs time);

		/// @brief Sets the direction of the source cone over time.
		/// @param direction Target direction vector of the source cone.
		/// @param time Transition time.
		/// @pre `time` must be greater than 0s.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		void set_direction(glm::vec3 direction, fsecs time);

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns a reference to the audio context the source is on.
		/// @return Reference to the audio context the source is on.
		[[nodiscard]] audio_context& context() const noexcept;

		/// @brief Returns the priority of the audio source.
		/// @return Priority of the audio source.
		[[nodiscard]] int priority() const noexcept;

		/// @brief Returns a mask of the audio classes the source belongs to.
		/// @return Mask of the audio classes the source belongs to.
		[[nodiscard]] const audio_class_mask& class_mask() const noexcept;

		/// @brief Returns the pitch of the source.
		/// @return Pitch of the source.
		[[nodiscard]] float pitch() const noexcept;

		/// @brief Returns the gain of the source.
		/// @return Gain of the source.
		[[nodiscard]] float gain() const noexcept;

		/// @brief Returns the distance where the source will no longer be attenuated any further.
		/// @return Maximum distance of the source.
		[[nodiscard]] float max_distance() const noexcept;

		/// @brief Returns the distance rolloff factor of the source.
		/// @return Rolloff factor of the source.
		[[nodiscard]] float rolloff_factor() const noexcept;

		/// @brief Returns the reference distance of the source, where there is no attenuation.
		/// @return Reference distance of the source.
		[[nodiscard]] float reference_distance() const noexcept;

		/// @brief Returns the gain multiplier applied when the listener is outside the source's outer cone angle.
		/// @return Gain outside cone of the source.
		[[nodiscard]] float gain_outside_cone() const noexcept;

		/// @brief Returns the width of the inner cone of the source (where no direction attenuation is done).
		/// @return Inner cone width of the source.
		[[nodiscard]] angle<float> inner_cone_width() const noexcept;

		/// @brief Returns the width of the outer cone of the source (where direction attenuation is done).
		/// @return Outer cone width of the source.
		[[nodiscard]] angle<float> outer_cone_width() const noexcept;

		/// @brief Returns the origin of the source's position.
		/// @return Origin of the source's position.
		[[nodiscard]] audio_origin origin() const noexcept;

		/// @brief Returns the position of the source.
		/// @return Position of the source.
		[[nodiscard]] glm::vec3 position() const noexcept;

		/// @brief Returns the velocity of the source.
		/// @return Velocity of the source.
		[[nodiscard]] glm::vec3 velocity() const noexcept;

		/// @brief Returns the direction of the source cone.
		/// @return Direction vector of the source cone.
		[[nodiscard]] glm::vec3 direction() const noexcept;

		/// @brief Returns the length of the source audio.
		/// @exceptionsafety
		/// If nothing is attached to the audio source, or an audio buffer is attached, this function does not throw.
		///
		/// If an audio stream is attached, this function provides the same exception guarantee as the attached stream's `%length()` method.
		/// @return Length of the source audio.
		[[nodiscard]] fsecs length() const;

		/// @brief Returns the source's playback position within the current buffer.
		/// @exceptionsafety
		/// If nothing is attached to the audio source, or an audio buffer is attached, this function does not throw.
		///
		/// If an audio stream is attached, the weaker exception guarantee of the stream's `tell()` and `sample_rate()` methods holds.
		/// @return Playback position within the current buffer.
		[[nodiscard]] fsecs offset() const;

		/// @brief Checks whether the source is looping.
		/// @return `true` if the source is looping, `false` otherwise.
		[[nodiscard]] bool looping() const noexcept;

		/// @brief Returns a source's starting loop point.
		/// @exceptionsafety
		/// If nothing is attached to the audio source, or an audio buffer is attached, this function does not throw.
		///
		/// If an audio stream is attached, this function provides the same exception guarantee as the attached stream's `%loop_start()`
		/// method.
		/// @return Starting loop timestamp of the source.
		[[nodiscard]] fsecs loop_start() const;

		/// @brief Returns a source's ending loop point.
		/// @exceptionsafety
		/// If nothing is attached to the audio source, or an audio buffer is attached, this function does not throw.
		///
		/// If an audio stream is attached, this function provides the same exception guarantee as the attached stream's `%loop_end()`
		/// method.
		/// @return Ending loop timestamp of the source.
		[[nodiscard]] fsecs loop_end() const;

		/// @cond al_interop
		/// @brief Returns a handle to the underlying OpenAL source object.
		/// @return Handle to the underlying OpenAL source object.
		[[nodiscard]] unsigned int al_source() const noexcept;
		/// @endcond

		/// @}
		/// @name Operations
		/// @{

		/// @cond implementation_details
		/// @brief Refills the audio source if it is streamed.
		/// @exceptionsafety If an exception is thrown and the attached stream's `%looping()`, `tell()`, `read()`, `channels()`,
		/// `sample_rate()`, and `%length()` methods provide at least a basic exception guarantee, this function also provides a basic
		/// exception guarantee.
		void refill_if_needed();
		/// @endcond

		/// @}

	  private:
		/// @brief OpenAL source object deleter.
		struct al_source_deleter
		{
			/// @brief Reference to the audio context the source is on.
			audio_context& context;

			/// @name Operations
			/// @{

			/// @brief Deletes an OpenAL source object.
			/// @param source OpenAL source object handle.
			void operator()(unsigned int source) const noexcept;

			/// @}
		};

		//

		/// @brief Managed handle to an OpenAL source object.
		unique_handle<unsigned int, 0, al_source_deleter> m_source;

		/// @brief Data source attached to the source.
		optional_variant<std::shared_ptr<audio_buffer>, internal::buffered_audio_stream> m_attachment;

		/// @brief Priority of the source.
		int m_priority;

		/// @brief Class mask of the audio source.
		audio_class_mask m_class_mask;

		/// @brief Gain of the source.
		float m_gain;
	};
} // namespace tr
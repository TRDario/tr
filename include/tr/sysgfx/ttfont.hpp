/// @file
/// @brief Provides `tr::ttfont` and related functionality.

/// @ingroup sysgfx
/// @defgroup ttfont TrueType fonts
/// @brief Provides `tr::ttfont` and related functionality.

#pragma once
#include <tr/utility/alignment.hpp>
#include <tr/utility/enum.hpp>
#include <tr/utility/rgba.hpp>

struct TTF_Font;
namespace tr
{
	class bitmap;
}

//

namespace tr
{
	/// @ingroup ttfont
	/// @brief Error thrown when TrueType font loading fails.
	class ttfont_load_error final : public exception
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an exception.
		/// @param path Path to the file that failed to load.
		/// @param details Details of the error.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		[[nodiscard]] ttfont_load_error(std::string_view path, std::string&& details);

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns the name of the error.
		/// @return `"TrueType font loading error"`.
		[[nodiscard]] std::string_view name() const noexcept override;

		/// @brief Returns the description of the error.
		/// @return Description of the error.
		[[nodiscard]] std::string_view description() const noexcept override;

		/// @brief Returns further details about the error.
		/// @return Details of the error.
		[[nodiscard]] std::string_view details() const noexcept override;

		/// @}

	  private:
		/// @brief Description of the error.
		std::string m_description;

		/// @brief Details of the error.
		std::string m_details;
	};

	/// @ingroup ttfont
	/// @brief Error thrown when TrueType font bitmap rendering fails.
	class ttfont_render_error final : public exception
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an exception.
		/// @param description Description of the error.
		[[nodiscard]] ttfont_render_error(std::string_view description) noexcept;

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns the name of the error.
		/// @return `"TrueType font rendering error"`.
		[[nodiscard]] std::string_view name() const noexcept override;

		/// @brief Returns the description of the error.
		/// @return Description of the error.
		[[nodiscard]] std::string_view description() const noexcept override;

		/// @brief Returns further details about the error.
		/// @return Always empty.
		[[nodiscard]] std::string_view details() const noexcept override;

		/// @}

	  private:
		/// @brief Description of the error.
		std::string_view m_description;
	};

	/// @ingroup ttfont
	/// @brief Error thrown when a TrueType font operation fails.
	class ttfont_error final : public exception
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs a font error.
		/// @param description Description of the error.
		[[nodiscard]] ttfont_error(std::string&& description) noexcept;

		/// @brief Constructs a font error.
		/// @tparam DescriptionFormatArgs Types of the description formatting arguments.
		/// @param description_format_string Error description format string.
		/// @param description_format_args Error description formatting arguments.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		template <typename... DescriptionFormatArgs>
		[[nodiscard]] ttfont_error(std::format_string<DescriptionFormatArgs...> description_format_string,
								   DescriptionFormatArgs&&... description_format_args)
			: ttfont_error{std::format(description_format_string, std::forward<DescriptionFormatArgs>(description_format_args)...)}
		{
		}

		/// @}
		/// @name Observers
		/// @{

		/// @brief Returns the name of the error.
		/// @return `"TrueType font error"`.
		[[nodiscard]] std::string_view name() const noexcept override;

		/// @brief Returns the description of the error.
		/// @return Description of the error.
		[[nodiscard]] std::string_view description() const noexcept override;

		/// @brief Returns further details about the error.
		/// @return Details of the error.
		[[nodiscard]] std::string_view details() const noexcept override;

		/// @}

	  private:
		/// @brief Description of the error.
		std::string m_description;

		/// @brief Details of the error.
		std::string_view m_details;
	};

	//

	/// @ingroup ttfont
	/// @brief Font style type flag.
	/// @details `tr::ttf_style` is a bitmask enum, values may be ORed, ANDed, etc.
	enum class ttf_style : u8
	{
		/// @brief Normal font style.
		/// @hideinitializer
		normal = 0,

		/// @brief Bold font style.
		/// @hideinitializer
		bold = 1,

		/// @brief Italic font style.
		/// @hideinitializer
		italic = 2,

		/// @brief Underlined font style.
		/// @hideinitializer
		underline = 4,

		/// @brief Strikethrough font style.
		/// @hideinitializer
		strikethrough = 8
	};

	/// @cond implementation_details
	TR_DEFINE_ENUM_BITMASK_OPERATORS(ttf_style);
	/// @endcond

	/// @ingroup ttfont
	/// @brief Font glyph metrics.
	struct glyph_metrics
	{
		/// @brief Minimum coordinates of the glyph offset from the bottom-left of its bounding box.
		glm::ivec2 min;

		/// @brief Maximum coordinates of the glyph offset from the bottom-left of its bounding box.
		glm::ivec2 max;

		/// @brief Distance between the left edge of the glyph and the next glyph.
		int advance;
	};

	/// @ingroup ttfont
	/// @brief TTF font string measurement result.
	struct ttf_measure_result
	{
		/// @brief String that will fit.
		std::string_view text;

		/// @brief Measured width of the fitting string.
		int size;
	};

	/// @ingroup ttfont
	/// @brief Sentinel value signifying that a string can be of unlimited length (instead of being wrapped).
	inline constexpr int unlimited_width{0};

	//

	/// @ingroup ttfont
	/// @brief Container managing a TrueType font.
	/// @details
	/// `tr::ttfont` objects manage TrueType fonts: instances of a typeface with a specific size, style, and outline. Such objects may be
	/// used to query information about the font, or used to render glyphs and text strings to bitmaps. Rendered glyphs are cached for
	/// future use until an attribute of the font is changed, so it is not recommended to change said attributes often.
	///
	/// `tr::ttfont` objects may be 'empty', i.e. in a state where they do not actually represent any font. Most operations
	/// are not allowed on empty `tr::ttfont` objects.
	class ttfont
	{
	  public:
		/// @name Constructors, destructors, and assignment operators
		/// @{

		/// @brief Constructs an empty font.
		[[nodiscard]] ttfont() noexcept = default;

		/// @cond sdl_interop
		/// @brief Constructs a font by taking ownership of an SDL font pointer.
		/// @param font SDL font pointer to take ownership of.
		[[nodiscard]] explicit ttfont(TTF_Font* font) noexcept;
		/// @endcond

		/// @brief Fonts are not copyable.
		ttfont(const ttfont&) = delete;

		/// @brief Fonts are not copyable.
		ttfont& operator=(const ttfont&) = delete;

		/// @brief Constructs a font by moving the contents of `rhs`.
		/// @param rhs Font to move from.
		/// @post `rhs` is left empty after the move.
		[[nodiscard]] ttfont(ttfont&& rhs) noexcept = default;

		/// @brief Replaces the font with one moved from `rhs`.
		/// @param rhs Font to move from.
		/// @post `rhs` is left empty after the move.
		/// @return Reference to `*this`.
		ttfont& operator=(ttfont&& rhs) noexcept = default;

		/// @brief Destroys the font.
		/// @threadsafety This function should only be called on the thread that created the font.
		~ttfont() noexcept = default;

		/// @}
		/// @name Modifiers
		/// @{

		/// @brief Resizes the font.
		/// @details This clears the internal glyph cache of the font.
		/// @param size Point size of the font.
		/// @pre
		/// The font must not be empty.
		///
		/// `%size` must be greater than 0.
		/// @threadsafety This function should only be called on the thread that created the font.
		/// @exception ttfont_error If resizing the font failed.
		/// @exceptionsafety This function provides no guarantees in the scenario an exception is thrown.
		void resize(float size);

		/// @brief Sets the font style.
		/// @details This clears the internal glyph cache of the font.
		/// @param style Style of the font.
		/// @pre The font must not be empty.
		/// @threadsafety This function should only be called on the thread that created the font.
		void set_style(ttf_style style) noexcept;

		/// @brief Sets the font outline.
		/// @details This clears the internal glyph cache of the font.
		/// @param outline Outline width of the font.
		/// @pre The font must not be empty.
		/// @threadsafety This function should only be called on the thread that created the font.
		/// @exception ttfont_error If setting the outline of the font failed.
		/// @exceptionsafety If this function throws an exception, it has no effect (strong exception guarantee).
		void set_outline(int outline);

		/// @}
		/// @name Observers
		/// @{

		/// @brief Checks whether the `tr::ttfont` represents a font.
		/// @return `true` if the `tr::ttfont` represents a font, `false` otherwise.
		[[nodiscard]] bool empty() const noexcept;

		/// @brief Returns the ascent of the font.
		/// @pre The font must not be empty.
		/// @return Ascent of the font.
		[[nodiscard]] int ascent() const noexcept;

		/// @brief Returns the descent of the font.
		/// @pre The font must not be empty.
		/// @return Descent of the font.
		[[nodiscard]] int descent() const noexcept;

		/// @brief Returns the height of the font.
		/// @pre The font must not be empty.
		/// @return Height of the font.
		[[nodiscard]] int height() const noexcept;

		/// @brief Returns the distance between two lines.
		/// @pre The font must not be empty.
		/// @return Distance between two lines.
		[[nodiscard]] int line_skip() const noexcept;

		/// @brief Returns whether the font contains a glyph.
		/// @param glyph Glyph to check for.
		/// @pre The font must not be empty.
		/// @threadsafety This function should only be called on the thread that created the font.
		/// @return `true` if the font contains `glyph`, `false` otherwise.
		[[nodiscard]] bool contains(u32 glyph) const noexcept;

		/// @brief Returns the metrics of a glyph given the current size, style, and outline.
		/// @param glyph Glyph to get the metrics of.
		/// @pre The font must not be empty.
		/// @threadsafety This function should only be called on the thread that created the font.
		/// @exception ttfont_error If getting the glyph metrics failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Metrics of `glyph`.
		[[nodiscard]] glyph_metrics metrics(u32 glyph);

		/// @brief Returns the kerning between two glyphs given the current size, style, and outline.
		/// @param prev_glyph Previous glyph.
		/// @param next_glyph Next glyph.
		/// @pre The font must not be empty.
		/// @threadsafety This function should only be called on the thread that created the font.
		/// @exception ttfont_error If getting the kerning failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Kerning between `prev_glyph` and `next_glyph`.
		[[nodiscard]] int kerning(u32 prev_glyph, u32 next_glyph);

		/// @cond sdl_interop
		/// @brief Returns a pointer to the underlying SDL font.
		/// @return Pointer to the underlying SDL font.
		[[nodiscard]] TTF_Font* sdl_font() const noexcept;
		/// @endcond

		/// @}
		/// @name Operations
		/// @{

		/// @brief Measures the amount of text that will fit in a given width given the current size, style, and outline.
		/// @param text Text to measure.
		/// @param max_w Maximum width of a line of text.
		/// @pre The font must not be empty.
		/// @threadsafety This function should only be called on the thread that created the font.
		/// @exception ttfont_error If measuring the text failed.
		/// @exceptionsafety If this function throws an exception, it has no effect (strong exception guarantee).
		/// @return Measurement of the drawn text.
		[[nodiscard]] ttf_measure_result measure_text(std::string_view text, int max_w = unlimited_width) const;

		/// @brief Returns the drawn size of a string of text given the current size, style, and outline.
		/// @param text Text to measure.
		/// @param max_w Maximum width of a line of text.
		/// @pre The font must not be empty.
		/// @threadsafety This function should only be called on the thread that created the font.
		/// @exception ttfont_error If measuring the text failed.
		/// @exceptionsafety If this function throws an exception, it has no effect (strong exception guarantee).
		/// @return Size of the drawn text.
		[[nodiscard]] glm::ivec2 text_size(std::string_view text, int max_w = unlimited_width) const;

		/// @brief Renders a glyph into a new bitmap.
		/// @param glyph Glyph to render.
		/// @param color Glyph color.
		/// @pre The font must not be empty.
		/// @threadsafety This function should only be called on the thread that created the font.
		/// @exception ttfont_render_error If rendering the glyph bitmap failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Rendered glyph bitmap.
		[[nodiscard]] bitmap render(u32 glyph, rgba<u8> color) const;

		/// @brief Renders a string of text into a new bitmap.
		/// @details The bitmap may be empty if an empty string is passed to the function.
		/// @param text Text to render.
		/// @param max_w Maximum width of a line of text.
		/// @param align Alignment of the lines of text.
		/// @param color Text color.
		/// @pre The font must not be empty.
		/// @threadsafety This function should only be called on the thread that created the font.
		/// @exception ttfont_render_error If rendering the string bitmap failed.
		/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
		/// @return Rendered text bitmap.
		[[nodiscard]] bitmap render(std::string_view text, int max_w, halign align, rgba<u8> color) const;

		/// @}

	  private:
		/// @brief SDL TrueType font closer.
		struct sdl_ttfont_closer
		{
			/// @brief Closes an SDL font.
			/// @param font Pointer to the font.
			static void operator()(TTF_Font* font) noexcept;
		};

		//

		/// @brief Managed pointer to an SDL TrueType font.
		std::unique_ptr<TTF_Font, sdl_ttfont_closer> m_font;
	};

	//

	/// @ingroup ttfont
	/// @brief Loads an embedded TrueType font file.
	/// @param data Font file data.
	/// @param size Initial font size.
	/// @exception ttfont_load_error If loading the font failed.
	/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
	/// @return Loaded TrueType font.
	[[nodiscard]] ttfont load_embedded_ttfont(std::span<const std::byte> data, float size);

	/// @ingroup ttfont
	/// @brief Loads an embedded TrueType font file.
	/// @param range Font file data range.
	/// @param size Initial font size.
	/// @exception ttfont_load_error If loading the font failed.
	/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
	/// @return Loaded TrueType font.
	template <std::ranges::contiguous_range Range>
	[[nodiscard]] ttfont load_embedded_ttfont(Range&& range, float size)
	{
		return load_embedded_ttfont(std::span<const std::byte>{range_bytes(range)}, size);
	};

	/// @ingroup ttfont
	/// @brief Loads a TrueType font from file.
	/// @param path Path to the font file.
	/// @param size Initial font size.
	/// @exception ttfont_load_error If loading the font failed.
	/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
	/// @return Loaded TrueType font.
	[[nodiscard]] ttfont load_ttfont_file(const std::filesystem::path& path, float size);

	//

	/// @ingroup ttfont
	/// @brief Splits a string view into a list of lines.
	/// @param string String to split.
	/// @return Vector of views to the lines of the string.
	[[nodiscard]] std::vector<std::string_view> split_into_lines(std::string_view string);

	/// @ingroup ttfont
	/// @brief Splits a vector of lines, breaking overlong lines according to the font's current size, style, and outline.
	/// @param lines Vector of views to the lines of the string.
	/// @param font Font used to split the text.
	/// @param max_w Maximum width of a line of text.
	/// @pre `font` must not be empty.
	/// @threadsafety This function should only be called on the thread that created `font`.
	/// @exception ttfont_error If an error occurred during the operation.
	/// @exceptionsafety If an exception is thrown, `lines` is left in a valid, but unspecified state (basic exception safety). The function
	/// has no other effect.
	/// @return Vector of views to the split lines of the string.
	[[nodiscard]] std::vector<std::string_view> break_overlong_lines(std::vector<std::string_view>&& lines, const ttfont& font, int max_w);

	/// @ingroup ttfont
	/// @brief Splits a string view into a list of lines, breaking overlong lines according to `font`'s current size, style, and outline.
	/// @param string String to split.
	/// @param font Font used to split the text.
	/// @param max_w Maximum width of a line of text.
	/// @pre `font` must not be empty.
	/// @threadsafety This function should only be called on the thread that created `font`.
	/// @exception ttfont_error If an error occurred during the operation.
	/// @exceptionsafety If an exception is thrown, this function has no effect (strong exception guarantee).
	/// @return Vector of views to the split lines of the string.
	[[nodiscard]] std::vector<std::string_view> split_into_lines(std::string_view string, const ttfont& font, int max_w);
} // namespace tr
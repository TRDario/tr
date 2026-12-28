/// @file
/// @brief Implements encryption.hpp.

#include <lz4.h>
#include <tr/utility/binary_io.hpp>
#include <tr/utility/binary_io_specializations.hpp>
#include <tr/utility/encryption.hpp>
#include <tr/utility/rng.hpp>

namespace
{
	/// Size of an encrypted chunk header.
	constexpr tr::usize header_size{8};
} // namespace

//

tr::decryption_error::decryption_error(std::string_view description) noexcept
	: m_description{description}
{
}

std::string_view tr::decryption_error::name() const noexcept
{
	return "Decryption error";
}

std::string_view tr::decryption_error::description() const noexcept
{
	return m_description;
}

std::string_view tr::decryption_error::details() const noexcept
{
	return std::string_view{};
}

//

void tr::encrypt_to(std::vector<std::byte>& out, std::span<const std::byte> raw)
{
	const std::byte key{static_cast<std::byte>(generate_random_seed())};

	out.resize(LZ4_compressBound(static_cast<int>(raw.size())) + header_size);
	span_binary_sink header{std::span{out}.first<header_size>()};
	write_binary_magic(header, "tr");
	write_binary(header, key, static_cast<u8>(static_cast<u8>(key) - 3), static_cast<u32>(raw.size()));

	const std::span<char> compressed{reinterpret_span<char>(std::span{out}).subspan<header_size>()};
	const int used_size{LZ4_compress_default(reinterpret_cast<const char*>(raw.data()), compressed.data(), static_cast<int>(raw.size()),
											 static_cast<int>(compressed.size()))};
	if (used_size < 0 || (used_size == 0 && !raw.empty())) {
		throw std::bad_alloc{};
	}
	out.resize(static_cast<usize>(used_size) + header_size);
	for (std::byte& byte : std::views::drop(out, header_size)) {
		byte = static_cast<std::byte>(static_cast<u8>(byte ^ key) - 170);
	}
}

std::vector<std::byte> tr::encrypt(std::span<const std::byte> raw)
{
	std::vector<std::byte> out;
	encrypt_to(out, raw);
	return out;
}

//

void tr::decrypt_to(std::vector<std::byte>& out, std::vector<std::byte> encrypted)
{
	if (encrypted.size() < header_size) {
		throw decryption_error{"Invalid or missing encrypted data header."};
	}

	span_binary_source header{std::span{encrypted}.first<header_size>()};
	if (!check_binary_magic(header, "tr")) {
		throw decryption_error{"Invalid encrypted data header."};
	}

	const std::byte key{read_binary<std::byte>(header)};
	if (static_cast<std::byte>(read_binary<u8>(header) + 3) != key) {
		throw decryption_error{"Invalid encrypted data header."};
	}

	for (std::byte& byte : std::views::drop(encrypted, header_size)) {
		byte = static_cast<std::byte>(static_cast<u8>(byte) + 170) ^ key;
	}

	out.resize(read_binary<u32>(header));
	const std::span<const char> compressed{reinterpret_span<const char>(std::span{encrypted}).subspan<header_size>()};
	const int real_size{LZ4_decompress_safe(compressed.data(), reinterpret_cast<char*>(out.data()), static_cast<int>(compressed.size()),
											static_cast<int>(out.size()))};
	if (static_cast<usize>(real_size) != out.size()) {
		throw decryption_error{"Failed to decompress data after decryption."};
	}
}

std::vector<std::byte> tr::decrypt(std::vector<std::byte> encrypted)
{
	std::vector<std::byte> out;
	decrypt_to(out, std::move(encrypted));
	return out;
}
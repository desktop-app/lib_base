// This file is part of Desktop App Toolkit,
// a set of libraries for developing nice desktop applications.
//
// For license and copyright information please follow this link:
// https://github.com/desktop-app/legal/blob/master/LEGAL
//
#include "base/crc32hash.h"

namespace base {
namespace {

class Crc32Table {
public:
	Crc32Table() {
		auto poly = std::uint32_t(0x04c11db7);
		for (auto i = 0; i != 256; ++i) {
			_data[i][0] = reflect(i, 8) << 24;
			for (auto j = 0; j != 8; ++j) {
				_data[i][0] = (_data[i][0] << 1)
					^ (_data[i][0] & (1 << 31) ? poly : 0);
			}
			_data[i][0] = reflect(_data[i][0], 32);
		}
		// Slicing-by-8 CRC, described by Michael Kounavis and Frank Berry.
		for (auto slice = 1; slice != kSlices; ++slice) {
			for (auto i = 0; i != 256; ++i) {
				const auto previous = _data[i][slice - 1];
				_data[i][slice] = (previous >> 8)
					^ _data[previous & 0xFF][0];
			}
		}
	}

	[[nodiscard]] std::uint32_t operator()(int index, int slice) const {
		return _data[index][slice];
	}

private:
	static constexpr auto kSlices = 8;

	std::uint32_t reflect(std::uint32_t val, char ch) {
		auto result = std::uint32_t(0);
		for (int i = 1; i < (ch + 1); ++i) {
			if (val & 1) {
				result |= 1 << (ch - i);
			}
			val >>= 1;
		}
		return result;
	}

	std::uint32_t _data[256][kSlices] = { {} };

};

} // namespace

std::int32_t crc32(const void *data, int len) {
	static const auto kCrc32Table = Crc32Table();

	const auto buffer = static_cast<const std::uint8_t*>(data);

	auto crc = std::uint32_t(0xffffffff);
	auto index = 0;
	for (; index + 8 <= len; index += 8) {
		crc ^= std::uint32_t(buffer[index])
			| (std::uint32_t(buffer[index + 1]) << 8)
			| (std::uint32_t(buffer[index + 2]) << 16)
			| (std::uint32_t(buffer[index + 3]) << 24);
		crc = kCrc32Table(int(crc & 0xFF), 7)
			^ kCrc32Table(int((crc >> 8) & 0xFF), 6)
			^ kCrc32Table(int((crc >> 16) & 0xFF), 5)
			^ kCrc32Table(int((crc >> 24) & 0xFF), 4)
			^ kCrc32Table(int(buffer[index + 4]), 3)
			^ kCrc32Table(int(buffer[index + 5]), 2)
			^ kCrc32Table(int(buffer[index + 6]), 1)
			^ kCrc32Table(int(buffer[index + 7]), 0);
	}
	for (; index != len; ++index) {
		crc = (crc >> 8) ^ kCrc32Table(int((crc & 0xFF) ^ buffer[index]), 0);
	}

	return static_cast<std::int32_t>(crc ^ 0xffffffff);
}

} // namespace base

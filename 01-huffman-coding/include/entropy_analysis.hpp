#pragma once

#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <stdexcept>

namespace EntropyAnalysis {

using FrequencyTable = std::array<std::uint64_t, 256>;

struct Result {
    std::uint64_t total_bytes = 0;
    std::size_t distinct_symbols = 0;
    double entropy_bits_per_byte = 0.0;
    double theoretical_bits = 0.0;
    double theoretical_bytes = 0.0;
};

inline Result analyze(const FrequencyTable& frequencies) {
    Result result;

    for (const auto frequency : frequencies) {
        if (frequency >
            std::numeric_limits<std::uint64_t>::max() -
                result.total_bytes) {
            throw std::overflow_error("Frequency total overflow");
        }

        result.total_bytes += frequency;

        if (frequency > 0) {
            ++result.distinct_symbols;
        }
    }

    if (result.total_bytes == 0) {
        return result;
    }

    long double entropy = 0.0L;

    for (const auto frequency : frequencies) {
        if (frequency == 0) {
            continue;
        }

        const long double probability =
            static_cast<long double>(frequency) /
            static_cast<long double>(result.total_bytes);

        entropy -= probability * std::log2(probability);
    }

    result.entropy_bits_per_byte =
        static_cast<double>(entropy);

    result.theoretical_bits =
        entropy * static_cast<long double>(result.total_bytes);

    result.theoretical_bytes =
        result.theoretical_bits / 8.0;

    return result;
}

} // namespace EntropyAnalysis
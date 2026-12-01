#include "../include/entropy_analysis.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {

void require(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void test_empty_distribution() {
    EntropyAnalysis::FrequencyTable frequencies{};

    const auto result = EntropyAnalysis::analyze(frequencies);

    require(result.total_bytes == 0, "Empty total should be zero");
    require(result.distinct_symbols == 0,
            "Empty alphabet should have zero symbols");
    require(result.entropy_bits_per_byte == 0.0,
            "Empty entropy should be zero");
}

void test_single_symbol() {
    EntropyAnalysis::FrequencyTable frequencies{};
    frequencies['A'] = 100;

    const auto result = EntropyAnalysis::analyze(frequencies);

    require(result.total_bytes == 100, "Incorrect total bytes");
    require(result.distinct_symbols == 1,
            "Expected one distinct symbol");
    require(result.entropy_bits_per_byte == 0.0,
            "Single symbol entropy should be zero");
}

void test_uniform_two_symbols() {
    EntropyAnalysis::FrequencyTable frequencies{};
    frequencies['A'] = 50;
    frequencies['B'] = 50;

    const auto result = EntropyAnalysis::analyze(frequencies);

    require(std::abs(result.entropy_bits_per_byte - 1.0) < 1e-10,
            "Two-symbol uniform entropy should be one bit");
    require(std::abs(result.theoretical_bits - 100.0) < 1e-10,
            "Incorrect theoretical bit count");
}

void test_uniform_four_symbols() {
    EntropyAnalysis::FrequencyTable frequencies{};

    frequencies['A'] = 25;
    frequencies['B'] = 25;
    frequencies['C'] = 25;
    frequencies['D'] = 25;

    const auto result = EntropyAnalysis::analyze(frequencies);

    require(std::abs(result.entropy_bits_per_byte - 2.0) < 1e-10,
            "Four-symbol entropy should be two bits");
}

void test_skewed_distribution() {
    EntropyAnalysis::FrequencyTable frequencies{};
    frequencies['A'] = 90;
    frequencies['B'] = 10;

    const auto result = EntropyAnalysis::analyze(frequencies);

    require(result.entropy_bits_per_byte < 1.0,
            "Skewed entropy should be below one bit");
    require(result.entropy_bits_per_byte > 0.0,
            "Skewed entropy should be positive");
}

void test_distinct_symbols() {
    EntropyAnalysis::FrequencyTable frequencies{};
    frequencies[0] = 1;
    frequencies[255] = 1;

    const auto result = EntropyAnalysis::analyze(frequencies);

    require(result.distinct_symbols == 2,
            "Incorrect distinct symbol count");
}

} // namespace

int main() {
    try {
        test_empty_distribution();
        test_single_symbol();
        test_uniform_two_symbols();
        test_uniform_four_symbols();
        test_skewed_distribution();
        test_distinct_symbols();

        std::cout << "All entropy analysis tests passed.\n";
        return 0;
    } catch (const std::exception& exception) {
        std::cerr << "Test failure: " << exception.what() << '\n';
        return 1;
    }
}
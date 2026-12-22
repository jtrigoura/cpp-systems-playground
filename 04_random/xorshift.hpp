#pragma once
#include <cstdint>
#include <limits>

namespace rng {

// Marsaglia's xorshift64. Works with the <random> distributions and std::shuffle.
// Fast, but not for cryptography.
class xorshift64 {
public:
    using result_type = std::uint64_t;

    // A zero state would stay zero forever.
    explicit xorshift64(std::uint64_t seed)
        : state_(seed ? seed : 1)
    {
    }

    static constexpr result_type min() { return 1; }
    static constexpr result_type max() { return std::numeric_limits<result_type>::max(); }

    result_type operator()()
    {
        state_ ^= state_ << 13;
        state_ ^= state_ >> 7;
        state_ ^= state_ << 17;
        return state_;
    }

private:
    std::uint64_t state_;
};

} // namespace rng

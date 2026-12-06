#pragma once

#include <stdint.h>
#include <stdfloat>
#include <type_traits>
#include <concepts>


using u64 = uint64_t;
using u32 = uint32_t;
using u16 = uint16_t;
using u8  = uint8_t;

using i64 = int64_t;
using i32 = int32_t;
using i16 = int16_t;
using i8  = int8_t;

static_assert(sizeof(float) == 4,  "The size of float does not match the expected size of 32b (4B).");
static_assert(sizeof(double) == 8, "The size of float does not match the expected size of 64b (8B).");
using f32 = float;
using f64 = double;

using uint = unsigned int;

using usize = size_t;
using isize = std::make_signed<size_t>;


constexpr double PI   = 3.1415926535897932384626433832795028841971693993751;
constexpr double TAU  = 2.0 * PI;
constexpr float  PIf  = 3.1415926535897932384626433832795028841971693993751f;
constexpr float  TAUf = 2.0f * PIf;

constexpr double RAD2DEG  = 360.0 / TAU;
constexpr double DEG2RAD  = TAU / 360.0;
constexpr float  RAD2DEGf = 360.0f / TAUf;
constexpr float  DEG2RADf = TAUf / 360.0f;


// signed-shift bit shift left
template<std::unsigned_integral ValT, typename ShfT>
constexpr ValT bsshift_left (ValT val, ShfT shift) {
	return (shift >= 0)? (val << shift) : (val >> -shift);
}

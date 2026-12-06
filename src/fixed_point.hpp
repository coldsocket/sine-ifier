#pragma once

#include "inc.hpp"
#include <concepts>


/**
 * Rounds down (typecast) when assigning a float to it.
 * 
 * \tparam BinExp determines the ones place by 1 * 2^BinExp, or internally, 1 << BinExp
 * \tparam MulT the type used while doing mul and div operations; Used to avoid over & underflow.
 */
template<typename IntT, size_t BinExp, typename MulT = IntT>
struct fixedT
{
	static_assert(sizeof(IntT) * 8 >= BinExp, "Internal type must be able to fit internal ones value; BinExp is too large.");
	static_assert(sizeof(MulT) >= sizeof(IntT), "Multiplying type cannot be smaller than internal type.");

	static constexpr size_t bin_exp = BinExp;
	static constexpr IntT one_val = IntT(1) << BinExp;

	IntT intern_val;

	constexpr fixedT () = default;
	explicit constexpr fixedT (const IntT& val) : intern_val(val * one_val) {}

	template<std::floating_point Float>
	constexpr fixedT (Float val) : intern_val(IntT(val * Float(one_val))) {}

	template<typename T = IntT>
	constexpr T val () const { return T(intern_val) / T(one_val); }

	template<typename OtherIntT, size_t OtherBinExp, typename OtherMulT>
	constexpr explicit fixedT (const fixedT<OtherIntT, OtherBinExp, OtherMulT>& src)
	: intern_val(IntT(double(one_val) * double(src.intern_val) / double(src.one_val)))
	{}

	constexpr auto operator >  (const fixedT& other) const { return intern_val >  other.intern_val; };
	constexpr auto operator <  (const fixedT& other) const { return intern_val <  other.intern_val; };
	constexpr auto operator >= (const fixedT& other) const { return intern_val >= other.intern_val; };
	constexpr auto operator <= (const fixedT& other) const { return intern_val <= other.intern_val; };
	constexpr auto operator == (const fixedT& other) const { return intern_val == other.intern_val; };
	constexpr auto operator != (const fixedT& other) const { return intern_val != other.intern_val; };

	constexpr fixedT& operator += (const fixedT& other) { intern_val += other.intern_val; return *this; }
	constexpr fixedT& operator -= (const fixedT& other) { intern_val -= other.intern_val; return *this; }
	constexpr fixedT& operator *= (const fixedT& other) { intern_val = MulT(intern_val) * MulT(other.intern_val) / MulT(one_val); return *this; }
	constexpr fixedT& operator /= (const fixedT& other) { intern_val = MulT(intern_val) * MulT(one_val) / MulT(other.intern_val); return *this; }

	constexpr fixedT operator + (const fixedT& other) const { fixedT f = *this; return f += other; }
	constexpr fixedT operator - (const fixedT& other) const { fixedT f = *this; return f -= other; }
	constexpr fixedT operator * (const fixedT& other) const { fixedT f = *this; return f *= other; }
	constexpr fixedT operator / (const fixedT& other) const { fixedT f = *this; return f /= other; }

	constexpr fixedT& operator += (const IntT& other) { return *this += fixedT(other); }
	constexpr fixedT& operator -= (const IntT& other) { return *this -= fixedT(other); }
	constexpr fixedT& operator *= (const MulT& other) { intern_val *= other; return *this; }
	constexpr fixedT& operator /= (const MulT& other) { intern_val /= other; return *this; }

	constexpr fixedT operator + (const IntT& other) const { fixedT f = *this; return f += other; }
	constexpr fixedT operator - (const IntT& other) const { fixedT f = *this; return f -= other; }
	constexpr fixedT operator * (const MulT& other) const { fixedT f = *this; return f *= other; }
	constexpr fixedT operator / (const MulT& other) const { fixedT f = *this; return f /= other; }

	friend constexpr fixedT operator + (const IntT& i, const fixedT& f) { return fixedT(i) + f; }
	friend constexpr fixedT operator - (const IntT& i, const fixedT& f) { return fixedT(i) - f; }
	friend constexpr fixedT operator * (const MulT& i, const fixedT& f) { return f * i; }
	friend constexpr fixedT operator / (const MulT& i, const fixedT& f) { fixedT res; return res.intern_val = i * one_val * one_val / f.intern_val; }

	constexpr fixedT operator + () const { return *this; }
	constexpr fixedT operator - () const { fixedT f; f.intern_val = -intern_val; return f; }

	constexpr fixedT& operator %= (const fixedT& other) { intern_val %= other; return *this; }
	constexpr fixedT  operator %  (const fixedT& other) const { fixedT f = *this; return f %= other; }

	template<std::floating_point Float>
	constexpr fixedT& operator %= (const Float& other) { return *this %= fixedT(other); }
	template<std::floating_point Float>
	constexpr fixedT  operator %  (const Float& other) const { fixedT f = *this; return f %= other; }

	constexpr fixedT& operator ++ () { return *this += IntT(1); }
	constexpr fixedT& operator -- () { return *this -= IntT(1); }
	constexpr fixedT  operator ++ (int) { fixedT preinc = *this; ++(*this); return preinc; }
	constexpr fixedT  operator -- (int) { fixedT predec = *this; --(*this); return predec; }
};

using fixed16_10f = fixedT<i16, 10, float>;
using fixed32_20f = fixedT<i16, 20, float>;

using f16_10f = fixed16_10f;
using f32_20f = fixed32_20f;

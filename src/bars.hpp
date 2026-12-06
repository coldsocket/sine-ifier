#pragma once

#include "inc.hpp"
#include <math.h>


constexpr float A4f = 440.0f;


template<typename T = float, typename Arg>
constexpr T get_freq_fac (Arg semitone) {
	return T(pow(T(2), T(semitone)/T(12)));
}

struct Note
{
	// relative to A4
	i16 semitone = 0;
	i16 start = 0;
	i16 end = 0;
	float vol = 0;

	constexpr Note () = default;

	constexpr Note (int _semitone, i16 _start, i16 _end, float _vol = 1)
	: semitone(_semitone), start(_start), end(_end), vol(_vol)
	{}

	template<typename T = float>
	constexpr T get_freq () const {
		return T(A4f) * get_freq_fac<T>(semitone);
	}
};

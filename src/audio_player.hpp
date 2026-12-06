#pragma once

#include "bars.hpp"
#include "../extern-include/raylib.h"


class AudioPlayer
{
public:
	// default sample rate of miniaudio
	static constexpr uint sample_rate_Hz = 48000;
	static constexpr uint sample_size_b = 32;
	static constexpr uint channels = 1;

	AudioStream stream;

	double start_us = 0;
	double progress_us = 0;

	static inline uint phase = 0;
	static inline uint new_freq_hz = 440.0f * get_freq_fac(0);
	static inline uint wavelen = sample_rate_Hz / new_freq_hz;
	static inline float volume = 0.5;


	inline void init ()
	{
		InitAudioDevice();

		stream = LoadAudioStream(sample_rate_Hz, sample_size_b, channels);
		SetAudioStreamCallback(stream, &audio_callback);

		PlayAudioStream(stream);
		start_us = GetTime();
	}

	inline void quit () {
		CloseAudioDevice();
	}

	static void audio_callback (void* vp_audio_buffer, uint frames)
	{
		float* audio_buffer = (float*)vp_audio_buffer;
		float val;

		for (uint frame = 0; frame < frames; frame++)
		{
			val = 0;

			for (int i = 1; i <= 21; i++)
				val += (volume/i) * sinf( i * TAUf * phase / wavelen);

			audio_buffer[frame] = val;
			phase++;

			if (phase >= wavelen) {
				wavelen = sample_rate_Hz / new_freq_hz;
				phase = 0;
			}
		}
	}
};

#include "audio_player.hpp"

#define RAYGUI_IMPLEMENTATION
#include "../extern-include/raygui.h"


int main ()
{
	AudioPlayer player;

	InitWindow(100, 100, "Sine-ifier");
	SetTargetFPS(60);

	player.init();

	while (1)
	{
		if (WindowShouldClose()) break;

		BeginDrawing();
		ClearBackground(BLACK);
			//
		EndDrawing();
	}

	player.quit();

	CloseWindow();
	return 0;
}

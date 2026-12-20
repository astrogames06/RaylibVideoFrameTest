#include <raylib.h>
#include <raymath.h>
#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
#include <cstdlib>
#include <chrono>

#define RAYGUI_IMPLEMENTATION
#include <raygui.h>

#if defined(PLATFORM_WEB)
    #include <emscripten/emscripten.h>
#endif

const int WIDTH = 640;
const int HEIGHT = 360;

std::vector<Texture2D> frames;
int current_frame_index;
Texture2D current_frame;

const std::chrono::duration<double> frame_duration(1.0 / 24.0); // Makes it 24fps
auto last_time = std::chrono::steady_clock::now();

void UpdateDrawFrame();

int main(void)
{
	InitWindow(WIDTH, HEIGHT, "raylib [core] example - basic window");

	FilePathList frames_path = LoadDirectoryFiles("stickman_frames");
	for (int i = 0; i < frames_path.count; i++)
	{
		std::string file_path = "stickman_frames/" +  std::to_string(i) + ".png";
		frames.push_back(LoadTexture(file_path.c_str()));
	}

	#if defined(PLATFORM_WEB)
    	emscripten_set_main_loop(UpdateDrawFrame, 0, 1);
	#else
		SetTargetFPS(60);   // Set our game to run at 60 frames-per-second
		//--------------------------------------------------------------------------------------

		// Main game loop
		while (!WindowShouldClose())    // Detect window close button or ESC key
		{
			UpdateDrawFrame();
		}
	#endif

	UnloadTexture(current_frame);
	for (Texture2D& f : frames)
	{
		UnloadTexture(f);
	}
	CloseWindow();

	return 0;
}

void UpdateDrawFrame()
{
	auto current_time = std::chrono::steady_clock::now();
    std::chrono::duration<double> elapsed = current_time - last_time;
	if (elapsed >= frame_duration) {
		current_frame_index = (current_frame_index + 1) % frames.size();

		last_time += std::chrono::duration_cast<std::chrono::steady_clock::duration>(frame_duration);
	}

	current_frame = frames[current_frame_index];

	BeginDrawing();
	
	ClearBackground(RAYWHITE);

	DrawTexture(current_frame, 0, 0, WHITE);

	EndDrawing();
}
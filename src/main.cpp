#include <raylib.h>
#include <cmath>
#define RAYGUI_IMPLEMENTATION
#include <raygui.h>
#undef RAYGUI_IMPLEMENTATION

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#include <emscripten/html5.h>
#endif

#include "skillcheck.h"
#include "gamestates.h"

gamestate* currentstate;
gamestates stateid; //GAMESTATE VARIABLES
gamestates nextstate;


Sound goodSkillCheck;
Sound greatSkillCheck;
Sound skillCheckWarning;
Sound failedSkillCheck; //VARIABLES FOR THE SOUNDS PLAYED IN THE GAME
Sound sparks;
Sound DBDClick;
Sound DBDClick2;
Sound DBDClick3;
Sound DBDClick4;

Texture2D background;
Texture2D achievementsbackground;
Texture2D helpbackground;
Texture2D achievementsheet;

Font Roboto;

void LoadAssets(void); //LOAD ASSET FUNCTION, FURTHER DOWN

void UnloadAssets(void); //UNLOAD ASSET FUNCTION, FURTHER DOWN

#ifdef __EMSCRIPTEN__
// Draw at the real resolution of the display, so the browser doesn't have to stretch the canvas
Camera2D GetWebCamera(void)
{
	double width, height;
	emscripten_get_element_css_size("#canvas", &width, &height);
	const double dpi = emscripten_get_device_pixel_ratio();
	const int pixelWidth = std::lround(width * dpi);
	const int pixelHeight = std::lround(height * dpi);
	if (pixelWidth > 0 && pixelHeight > 0 && (pixelWidth != GetScreenWidth() || pixelHeight != GetScreenHeight()))
		SetWindowSize(pixelWidth, pixelHeight);

	Camera2D camera = {};
	camera.zoom = (float)GetScreenWidth() / screenWidth;
	SetMouseScale(1.0f / camera.zoom, 1.0f / camera.zoom);
	return camera;
}
#endif

void MainLoop(void)
{
#ifdef __EMSCRIPTEN__
		const Camera2D camera = GetWebCamera();
#endif
		currentstate->logic();

		BeginDrawing(); //DRAWNS TO SCREEN

			ClearBackground(GRAY); //BACKGROUND SET TO GRAY
#ifdef __EMSCRIPTEN__
			BeginMode2D(camera);
#endif
			currentstate->render();
#ifdef __EMSCRIPTEN__
			EndMode2D();
#endif

		EndDrawing(); //FINISHES DRAWING TO SCREEN
		changestate();
}

int main(void)
{
	SetConfigFlags(FLAG_MSAA_4X_HINT);

	InitWindow(screenWidth, screenHeight, "Skillcheck Simulator"); //MAIN WINDOW

	LoadAssets();

	currentstate = new skillcheckscreen();

#ifdef __EMSCRIPTEN__
	emscripten_set_main_loop(MainLoop, 0, 1);
#else
	while (!WindowShouldClose()) //ONLY DOES WHEN WINDOW IS OPEN
	{
		MainLoop();
	}
#endif
	delete currentstate;
	CloseWindow();
}


void LoadAssets(void)
{
#ifndef __EMSCRIPTEN__
	ChangeDirectory("..");
#endif
	InitAudioDevice();
	helpbackground = LoadTexture("assets/help2.png");
	achievementsbackground = LoadTexture("assets/bg3.png"); //LOADS TEXTURES FROM ASSETS
	background = LoadTexture("assets/bg.png");
	achievementsheet = LoadTexture("assets/achievementsheet.png");
	SetTextureFilter(helpbackground, TEXTURE_FILTER_BILINEAR);
	SetTextureFilter(background, TEXTURE_FILTER_BILINEAR);
	SetTextureFilter(achievementsheet, TEXTURE_FILTER_BILINEAR);

	greatSkillCheck = LoadSound("assets/src_audio_great.mp3");
	skillCheckWarning = LoadSound("assets/src_audio_advertise2.mp3"); //LOADS EVERY SOUND FROM ASSETS FOLDER
	failedSkillCheck = LoadSound("assets/sc0.mp3");
	goodSkillCheck = LoadSound("assets/src_audio_good.mp3");
	sparks = LoadSound("assets/sparks.ogg");
	DBDClick = LoadSound("assets/buttonclick1.mp3");
	DBDClick2 = LoadSound("assets/buttonclick2.mp3"); //ALL SOUNDS FOR BUTTONS
	DBDClick3 = LoadSound("assets/buttonclick3.mp3");
	DBDClick4 = LoadSound("assets/buttonclick4.mp3");

#ifdef __EMSCRIPTEN__
	const float dpi = emscripten_get_device_pixel_ratio();
#else
	const float dpi = GetWindowScaleDPI().x;
#endif
	Roboto = LoadFontEx("assets/Roboto-Light.ttf", 32 * dpi, nullptr, 0); //LOADS FONT FROM ASSETS
	SetTextureFilter(Roboto.texture, TEXTURE_FILTER_BILINEAR); // It's drawn smaller than it's loaded, and looks jagged without this
	GuiLoadStyle("assets/lol10.rgs");
	GuiSetFont(Roboto);
	GuiSetStyle(DEFAULT, TEXT_SIZE, 22);

	Image icon = LoadImage("assets/icon2.png");
	SetWindowIcon(icon);
	UnloadImage(icon);
}

void UnloadAssets(void)
{
	UnloadSound(greatSkillCheck);
	UnloadSound(skillCheckWarning);
	UnloadSound(failedSkillCheck);
	UnloadSound(goodSkillCheck); //UNLOADS EVERY SINGLE THING LOADED IN ASSETS FOLDER
	UnloadSound(sparks);
	UnloadSound(DBDClick);
	UnloadSound(DBDClick2); //ALL SOUNDS FOR BUTTONS
	UnloadSound(DBDClick3);
	UnloadSound(DBDClick4);
	
	UnloadTexture(background);
	UnloadTexture(achievementsbackground);
	UnloadTexture(helpbackground);
	UnloadTexture(achievementsheet);

	UnloadFont(Roboto);
	CloseAudioDevice();
}

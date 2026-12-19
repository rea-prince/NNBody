#include <raylib/raylib.h>
#include <raylib/raymath.h>

#define RAYGUI_IMPLEMENTATION
#include <raylib/raygui.h>
#include <raylib/style_genesis.h>

#include "config.h"

#include "sim/world.h"
#include "sim/sim.h"

#include "view/draw.h"
#include "view/ui.h"
#include "view/cam.h"


int main(int argc, char **argv)
{
	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	InitWindow(1600, 900, "N's N-Body");
	SetWindowMinSize(400, 300);
	DisableCursor();

	GuiLoadStyleGenesis();

	// --- camera setup

	Config config = config_summon_config();
	Camera3D camera = cam_summon_camera();

	// --- world space setup

	World w_space = sim_let_there_be_light();
	// Texture2D sky = LoadTexture("./assets/milkywaycenter.png");

	// --- side bar setup

	UISideBar sb = ui_summon_sidebar();

	// --- main loop

	float mouse_wheel_move = 0.0f;
	while (!WindowShouldClose()) {
		mouse_wheel_move = GetMouseWheelMove();

		// mouse cursor
		if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
			if (config.mouse_on) {
				DisableCursor();
				config.mouse_on = false;
			} else {
				EnableCursor();
				config.mouse_on = true;
			}
		}
		if (mouse_wheel_move != 0.0f) {
			float wheel = Clamp(mouse_wheel_move, -3.0f, 3.0f);

			config.target_distance = Clamp(
				config.target_distance*powf(1.0f + config.zoom_speed, -wheel),
				0.01f, 1.0e5f
			);
		}
		if (IsKeyReleased(KEY_T)) {
			if (config.camera_type == CAMERA_THIRD_PERSON) {
				config.camera_type = CAMERA_FREE;
				camera.up = (Vector3) {0.0f, 1.0f, 0.0f};
			} else {
				config.camera_type = CAMERA_THIRD_PERSON;
			}
		}

		// body selection
		if (IsKeyReleased(KEY_ONE))
			config.target_body = 0;
		if (IsKeyReleased(KEY_TWO))
			config.target_body = 1;
		if (IsKeyReleased(KEY_THREE))
			config.target_body = 2;
		if (IsKeyReleased(KEY_FOUR))
			config.target_body = 3;
		if (IsKeyReleased(KEY_FIVE))
			config.target_body = 4;
		if (IsKeyReleased(KEY_SIX))
			config.target_body = 5;
		if (IsKeyReleased(KEY_SEVEN))
			config.target_body = 6;
		if (IsKeyReleased(KEY_EIGHT))
			config.target_body = 7;
		if (IsKeyReleased(KEY_NINE))
			config.target_body = 8;
		if (IsKeyReleased(KEY_ZERO))
			config.target_body = 9;

		if (IsKeyReleased(KEY_R))
			config.reference_center = !config.reference_center;

		// --------------------

		if (config.camera_type == CAMERA_THIRD_PERSON) {
			Vector3 object = Vector3Scale(
				w_space.bodies[config.target_body].position,
				config.main_scale
			);

			// distance from cam to object
			Vector3 ds = Vector3Subtract(object, camera.target);

			camera.target = object;

			// update position too
			camera.position = Vector3Add(camera.position, ds);
		}

		if (config.reference_center)
			config.target_reference = -1;
		else
			config.target_reference = config.target_body;

		cam_update(&camera, 0.003f*RAD2DEG, config.target_distance);

		sb.h = GetScreenHeight();
		sb.w = GetScreenWidth() * 0.2;

		// --- do simulation

		// note that sim_tick gets time elapsed in seconds
		sim_tick(&w_space, GetFrameTime());

		// --- draw screen

		BeginDrawing(); {
			ClearBackground(BLACK);

			// DrawTexturePro(
			// 	sky,
			// 	(Rectangle){0, 0, sky.width, sky.height},
			// 	(Rectangle){0, 0, GetScreenWidth(), GetScreenHeight()},
			// 	(Vector2){0, 0},
			// 	0.0f,
			// 	(Color) {255, 255, 255, 64}
			// );

			// --- draw what the camera sees

			BeginMode3D(camera); {

				// --- draw objects
				draw_bodies(&w_space, &config);

			} EndMode3D();

			// --- write text

			ui_draw(&w_space, &sb);

		} EndDrawing();
	}

	CloseWindow();
	return 0;
}

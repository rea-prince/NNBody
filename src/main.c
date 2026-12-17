#include <raylib/raylib.h>
#include <raylib/raymath.h>

#define RAYGUI_IMPLEMENTATION
#include <raylib/raygui.h>
#include <raylib/style_genesis.h>

#include "sim/world.h"
#include "sim/sim.h"

#include "view/draw.h"
#include "view/ui.h"
#include "view/cam.h"

#include "config.h"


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
			config.target_distance += -(mouse_wheel_move * config.zoom_speed);
			config.target_distance = Clamp(config.target_distance, 10.0f, INFINITY);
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

		if (IsKeyReleased(KEY_R))
			config.reference_center = !config.reference_center;

		// --------------------

		if (config.camera_type == CAMERA_THIRD_PERSON) {
			Vector3 object = w_space.bodies[config.target_body].position;

			// distance from cam to object
			Vector3 ds = Vector3Subtract(object, camera.target);

			camera.target = object;

			// update position too
			camera.position = Vector3Add(camera.position, ds);
		}

		if (config.reference_center)
			w_space.reference_frame = (Vector3) {0};
		else
			w_space.reference_frame = w_space.bodies[config.target_body].position;

		cam_update(&camera, 0.003f*RAD2DEG, config.target_distance);

		sb.h = GetScreenHeight();
		sb.w = GetScreenWidth() * 0.2;

		// --- do simulation

		sim_tick(&w_space, GetFrameTime() * w_space.TIME_SCALE);

		// --- draw screen

		BeginDrawing(); {
			ClearBackground(BLACK);

			// --- draw what the camera sees

			BeginMode3D(camera); {

				// --- draw objects
				draw_bodies(&w_space);

			} EndMode3D();

			// --- write text

			ui_draw(&w_space, &sb);

		} EndDrawing();
	}

	CloseWindow();
	return 0;
}

#ifndef CAM_C
#define CAM_C

#include <raylib/raylib.h>
#include <raylib/raymath.h>

#include "view/cam.h"

Camera3D cam_summon_camera()
{
	return (Camera3D) {
		.position = (Vector3) {80.0f, 150.0f, 80.0f},
		.target = (Vector3) {0.0f, 0.0f, 0.0f},
		.up = (Vector3) {0.0f, 1.0f, 0.0f},
		.fovy = 45.0f,
		.projection = CAMERA_PERSPECTIVE
	};
}

void cam_update(
	Camera *camera,
	float mouse_sens,
	float zoom_distance
) {

	Vector2 mouse_delta = GetMouseDelta();

	Vector3 orbit_center = camera->target;

	UpdateCameraPro(
		camera,
		(Vector3) {0}, // position is updated manually
		(Vector3) {
			.x = mouse_delta.x * mouse_sens,
			.y = mouse_delta.y * mouse_sens
		},
		0.0f
	);

	// keep the new view direction and distance but pin the target back

	Vector3 view = Vector3Subtract(camera->target, camera->position);
	Vector3 locked_view = Vector3Scale(
		Vector3Normalize(view),
		zoom_distance
	);

	// reset target ( UpdateCameraPro changes it )
	camera->target = orbit_center;

	// change position to the locked distance
	camera->position = Vector3Subtract(orbit_center, locked_view);
}

#endif

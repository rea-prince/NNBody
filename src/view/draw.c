#ifndef VIEW_C
#define VIEW_C

#include <raylib/raylib.h>
#include <raylib/raymath.h>
#include <raylib/raygui.h>

#include "sim/world.h"
#include "config.h"

void draw_grid(
	Vector3 ref_frame,
	int slices,
	double spacing,
	Color color
) {
	double ends = slices * spacing;

	for (int j = 0; j <= 0; j++) {
		double y = j * spacing*2 + ref_frame.y;

		for (int i = -slices; i <= slices; i++) {
			double offset = i * spacing;

			// z axis
			DrawLine3D(
				(Vector3){
					offset + ref_frame.x,
					y,
					-ends + ref_frame.z
				},
				(Vector3){
					offset + ref_frame.x,
					y,
					ends + ref_frame.z
				},
				color
			);

			// x axis
			DrawLine3D(
				(Vector3){
					-ends + ref_frame.x,
					y,
					offset + ref_frame.z
				},
				(Vector3){
				 	ends + ref_frame.x,
					y,
					offset + ref_frame.z
				},
				color
			);
		}
	}
}

int draw_body_vector(
	double radius,
	Vector3 position,
	Vector3 vector,
	Color color,
	Config *config
) {
	// draw velocity
	// normalize velocity vector -> scale it by the radius
	// -> move it to real world position -> draw from there
	// that way it won't be blocked by the body
	Vector3 surface = Vector3Add(
		position,
 		Vector3Scale(
			Vector3Normalize(vector),
			radius
		)
	);
	Vector3 vector_end = Vector3Add(
		surface,
		vector
	);

	DrawLine3D(
		surface,
		vector_end,
		color
	);

	DrawSphere(vector_end, config->vector_radius, color);

	return 1;
}

int draw_bodies(World *w_space, Config *config)
{
	float main_scale = (float) config->main_scale;

	for (int i = 0; i < w_space->n_bodies; i++) {
		Body *body = w_space->bodies + i;

		// rescale to the config display scale
		Vector3 pos = Vector3Scale(body->position, main_scale);
		float radius = (float) body->radius * config->radius_boost * main_scale;

		// draw body
		DrawSphere(pos, radius, body->color);

		// draw velocity vector

		double elapsed = config->vector_elapsed_time;

		draw_body_vector(
			radius, pos,
			Vector3Scale(
				body->velocity,
				// since velocity is in m/s and our time is based on days
				elapsed * main_scale
			),
			(Color) { 255, 0, 0, 128 },
			config
		);

		// draw acceleration vector

		draw_body_vector(
			radius, pos,
			Vector3Scale(body->acceleration, elapsed * elapsed * main_scale),
			(Color) { 0, 255, 255, 128 },
			config
		);
	}

	Vector3 reference_frame;

	if (config->target_reference != -1)
		reference_frame = w_space->bodies[config->target_reference].position;
	else
		reference_frame = (Vector3) {0};

	draw_grid(
		Vector3Scale( reference_frame, main_scale ),
        config->grid_cells, AU_METERS * main_scale, DARKGRAY
    );

	return 1;
}

#endif

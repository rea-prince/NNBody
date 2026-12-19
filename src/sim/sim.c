#ifndef SIM_C
#define SIM_C

#include <raylib/raylib.h>
#include <raylib/raymath.h>
#include <math.h>

#include "sim/world.h"
#include "config.h"

// update position and velocty, and compute for new acceleration
// time elapsed in seconds
int sim_tick(World *w, double time)
{
	// for a second, i was worried this would not work because of ordering,
	// before i remembered that a property of vectorspaces is commutativity!

	int n_b = w->n_bodies;

	// TraceLog(LOG_INFO,
	// 	"ticking at delta time=%.10lf",
	// 	time
	// );

	for (int i = 0; i < n_b; i++) {
		Body *body_i = w->bodies + i;
		body_i->acceleration = (Vector3) {0};

		// compute for new acceleration
		// a_i = 1/m_i \sum^{N - 1}_{j = 0, j \neq i} \frac{G m_i m_j}{r^2} \cdot \frac{\vec{r}}{r}
		//     = \sum^{N - 1}_{j = 0, j \neq i} \frac{G m_j}{|r|^3} \cdot \vec{r}

		// TO DO: optimize this

		for (int j = 0; j < n_b; j++) {
			if (j == i)
				continue;

			Body *body_j = w->bodies + j;

			// get normalized direction
			Vector3 displacement = Vector3Subtract(body_j->position, body_i->position);
			double distance = Vector3Length(displacement);
			if (distance == 0)
				continue;
			Vector3 r = Vector3Normalize(displacement);

			// get magnitude of acceleration
			double acceleration_scalar = fabs(
				w->GRAV_CONSTANT * (body_j->mass) /
				powf(distance, 2));

			// add to body's acceleration
			body_i->acceleration.x += r.x * acceleration_scalar;
			body_i->acceleration.y += r.y * acceleration_scalar;
			body_i->acceleration.z += r.z * acceleration_scalar;
		}

	}

	// update positions and velocities

	for (int i = 0; i < n_b; i++) {
		Body *body = w->bodies + i;

		body->position.x += (body->velocity.x * time * w->TIME_SCALE);
		body->position.y += (body->velocity.y * time * w->TIME_SCALE);
		body->position.z += (body->velocity.z * time * w->TIME_SCALE);

		body->velocity.x += (body->acceleration.x * time * w->TIME_SCALE);
		body->velocity.y += (body->acceleration.y * time * w->TIME_SCALE);
		body->velocity.z += (body->acceleration.z * time * w->TIME_SCALE);
	}
	return 1;
}

World sim_let_there_be_light(Config *config)
{
	World w_space = {
		.max_bodies = BODIES,
		// SI: m^3 kg^-1 s^-2
		.GRAV_CONSTANT = 6.6743e-11,
		.TIME_SCALE = SECONDS_PER_DAY
	};

	// position.x = distance from the sun, velocity.z = circular orbital speed
	Body bodies[] = {
		// name      color      mass        radius     position                   velocity
		{ "sun",     YELLOW,    1.9885e30,  6.957e8,   { 0.0f, 0.0f, 0.0f },       { 0.0f, 0.0f, 0.0f } },
		{ "mercury", LIGHTGRAY, 3.3011e23,  2.4397e6,  { 5.7909e10f, 0.0f, 0.0f },  { 0.0f, 0.0f, 4.736e4f } },
		{ "venus",   GOLD,      4.8675e24,  6.0518e6,  { 1.0821e11f, 0.0f, 0.0f },  { 0.0f, 0.0f, 3.502e4f } },
		{ "earth",   BLUE,      5.972e24,   6.371e6,   { 1.4960e11f, 0.0f, 0.0f },  { 0.0f, 0.0f, 2.978e4f } },
		{ "moon",    WHITE,     7.342e22,   1.737e6,   { 1.49984e11f, 0.0f, 0.0f }, { 0.0f, 0.0f, 3.0802e4f } },
		{ "mars",    RED,       6.417e23,   3.3895e6,  { 2.2794e11f, 0.0f, 0.0f },  { 0.0f, 0.0f, 2.413e4f } },
		{ "jupiter", ORANGE,    1.8982e27,  6.9911e7,  { 7.7857e11f, 0.0f, 0.0f },  { 0.0f, 0.0f, 1.307e4f } },
		{ "saturn",  BEIGE,     5.6834e26,  5.8232e7,  { 1.43353e12f, 0.0f, 0.0f }, { 0.0f, 0.0f, 9.62e3f } },
		{ "uranus",  SKYBLUE,   8.681e25,   2.5362e7,  { 2.87246e12f, 0.0f, 0.0f }, { 0.0f, 0.0f, 6.80e3f } },
		{ "neptune", DARKBLUE,  1.02413e26, 2.4622e7,  { 4.49506e12f, 0.0f, 0.0f }, { 0.0f, 0.0f, 5.43e3f } },
	};

	int n = sizeof(bodies) / sizeof(*bodies);
	for (int i = 0; i < n; i++) {
		Body *body = bodies + i;
		world_add_body(
			&w_space, body->name, body->color, body->mass, body->radius,
			body->position, body->velocity, body->acceleration
		);
	}

	// give the sun opposite momentum so the barycenter doesn't drift
	// (accumulate in double: SI momentum values are huge)
	Vector3 momentum = {0};
	for (int i = 1; i < w_space.n_bodies; i++) {
		Body *b = w_space.bodies + i;
		momentum.x  += b->velocity.x * b->mass;
		momentum.y += b->velocity.y * b->mass;
		momentum.z += b->velocity.z * b->mass;
	}
	Body *sun = &w_space.bodies[0];
	sun->velocity = Vector3Scale(momentum, -1.0f / sun->mass);

	return w_space;
}
#endif

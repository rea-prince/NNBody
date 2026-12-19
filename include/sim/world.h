#ifndef WORLD_H
#define WORLD_H

#include <raylib/raylib.h>

#define BODIES 32
#define BODY_NAME_LEN 31 + 1

typedef struct {
	char name[BODY_NAME_LEN];
	Color color;
	double mass;
	double radius;
	Vector3 position;
	Vector3 velocity;
	Vector3 acceleration;
} Body;

typedef struct {
	int n_bodies;
	int max_bodies;
	Body bodies[BODIES];

	double GRAV_CONSTANT;
	double TIME_SCALE;
} World;

int world_add_body(World *w, char *name, Color color, double mass, double radius,
				   Vector3 position, Vector3 velocity, Vector3 acceleration);

#endif

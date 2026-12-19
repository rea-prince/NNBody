
#ifndef CONFIG_C
#define CONFIG_C

#include <raylib/raylib.h>

#include "config.h"


Config config_summon_config()
{
	return (Config) {
		.camera_type = CAMERA_THIRD_PERSON,
		.mouse_on = false,

		.target_body = 0,

		.reference_center = true,
		.zoom_speed = 0.1,
		.target_distance = 30.0,

		.vector_elapsed_time = SECONDS_PER_DAY,
		.vector_radius = 0.001,

		.radius_boost = 10.0f,
		.grid_cells = 100,

		.main_scale = 1.0e-10,
	};
}


#endif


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
		.zoom_speed = 50.0f,
		.target_distance = 1000.0f
	};
}


#endif

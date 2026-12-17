#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>

typedef struct {

	int camera_type; // free or orbit
	bool mouse_on;   // mouse visibility

	int target_body; // target body
	bool reference_center; // reference frame

	float zoom_speed; // zoom speed
	float target_distance; // locked distance

} Config;

Config config_summon_config();

#endif

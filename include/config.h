#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>

#define SECONDS_PER_DAY 86400.0
#define AU_METERS 1.496e11

typedef struct {
	int camera_type; // free or orbit
	bool mouse_on;   // mouse visibility

	int target_body; // target body
	int target_reference;
	bool reference_center; // reference frame

	double zoom_speed; // zoom speed
	double target_distance; // locked distance

	double velocity_arrow_days; // velocity arrow = distance travelled in this many days
	double vector_elapsed_time; // default is 1 sec = 1 day ; "future" based on vec
	double vector_radius; // radii of vector spheres


	double radius_boost; // exaggeration of radii for bodies only
	int grid_cells; // grid cells per side

	double main_scale; // scales everything
} Config;

Config config_summon_config();

#endif

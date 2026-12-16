/* Simple threshold gesture detection - a starting point, tune on real hardware. */
#include <math.h>
#include "gesture.h"

#define TAP_THRESHOLD   18.0   /* m/s^2 total acceleration spike */
#define SHAKE_COUNT     4      /* spikes within the window */
#define WINDOW_SAMPLES  50     /* 0.5 s at 100 Hz */
#define COOLDOWN        30

static int spikes, window, cooldown;

enum gesture gesture_update(double ax, double ay, double az)
{
	if (cooldown > 0) { cooldown--; return GESTURE_NONE; }

	double mag = sqrt(ax * ax + ay * ay + az * az);
	if (mag > TAP_THRESHOLD) {
		if (spikes == 0) window = WINDOW_SAMPLES;
		spikes++;
	}
	if (window > 0 && --window == 0) {
		enum gesture g = spikes >= SHAKE_COUNT ? GESTURE_SHAKE :
				 spikes >= 1 ? GESTURE_TAP : GESTURE_NONE;
		spikes = 0;
		cooldown = COOLDOWN;
		return g;
	}
	return GESTURE_NONE;
}

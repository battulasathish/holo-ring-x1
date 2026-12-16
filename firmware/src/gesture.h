#ifndef GESTURE_H
#define GESTURE_H

enum gesture { GESTURE_NONE, GESTURE_TAP, GESTURE_SHAKE };

/* Feed one accelerometer sample (m/s^2); returns a gesture when one is detected. */
enum gesture gesture_update(double ax, double ay, double az);

#endif

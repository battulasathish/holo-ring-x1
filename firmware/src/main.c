/* HOLO Ring X1 firmware skeleton: BLE advertising + IMU gesture detection.
 * Voice control and projector control still to be added. */
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/logging/log.h>
#include "gesture.h"

LOG_MODULE_REGISTER(holo, LOG_LEVEL_INF);

static const struct device *imu = DEVICE_DT_GET(DT_ALIAS(imu0));
static const struct bt_data ad[] = {
	BT_DATA_BYTES(BT_DATA_FLAGS, BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR),
	BT_DATA(BT_DATA_NAME_COMPLETE, CONFIG_BT_DEVICE_NAME, sizeof(CONFIG_BT_DEVICE_NAME) - 1),
};

int main(void)
{
	if (!device_is_ready(imu)) {
		LOG_ERR("IMU not ready - check overlay pins");
		return -1;
	}
	if (bt_enable(NULL) || bt_le_adv_start(BT_LE_ADV_CONN, ad, ARRAY_SIZE(ad), NULL, 0)) {
		LOG_ERR("Bluetooth start failed");
		return -1;
	}
	LOG_INF("Advertising as %s", CONFIG_BT_DEVICE_NAME);

	struct sensor_value a[3];
	while (1) {
		if (sensor_sample_fetch_chan(imu, SENSOR_CHAN_ACCEL_XYZ) == 0 &&
		    sensor_channel_get(imu, SENSOR_CHAN_ACCEL_XYZ, a) == 0) {
			switch (gesture_update(sensor_value_to_double(&a[0]),
					       sensor_value_to_double(&a[1]),
					       sensor_value_to_double(&a[2]))) {
			case GESTURE_TAP:   LOG_INF("Gesture: tap");   break;
			case GESTURE_SHAKE: LOG_INF("Gesture: shake"); break;
			default: break;
			}
		}
		k_msleep(10);
	}
	return 0;
}

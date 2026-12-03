#pragma once

#define DEVICE_NAME "s3-lora-interface"
#define DEVICE_HOSTNAME DEVICE_NAME
#define INTERFACE_AP_SSID DEVICE_NAME
#define INTERFACE_AP_PASS "setup1234"
#define WIFI_AP_CHANNEL 6
#define WEBUI_AUTH_USER "admin"
#define WEBUI_AUTH_PASS "setup1234"

// M8N receive-only: 9600 baud; GPS TX -> CYD GPIO2; GPS RX disconnected.
#define GPS_RECEIVER_UBLOX 1
// MAX17048 fuel gauge on shared I2C: SDA16 / SCL15, address 0x36.
// GPIO2 receives GPS data; no outside sensor is installed.
#define AM2302_DATA_PIN -1

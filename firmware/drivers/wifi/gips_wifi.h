#pragma once


#include <stdint.h>

#include "esp_err.h"
#include "esp_wifi_types.h"


// Scan both bands. Count is the number written and total is the number found.
esp_err_t gips_wifi_scan(wifi_ap_record_t *records, uint16_t capacity,
                        uint16_t *count, uint16_t *total);

// Classify the primary channel of an access point from a scan.
wifi_band_t gips_wifi_channel_band(uint8_t channel);
const char *gips_wifi_auth_name(wifi_auth_mode_t auth);

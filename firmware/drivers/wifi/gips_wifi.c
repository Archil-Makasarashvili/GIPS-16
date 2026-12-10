#include "gips_wifi.h"

#include <stdbool.h>

#include "esp_event.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "nvs_flash.h"


static bool _wifi_initialized;
static bool _wifi_started;


static esp_err_t wifi_init(void);


static esp_err_t wifi_init(void)
{
  esp_err_t err = ESP_OK;
  if (!_wifi_initialized)
  {
    err = nvs_flash_init();
    if (err == ESP_OK)
    {
      err = esp_netif_init();
      if (err == ESP_ERR_INVALID_STATE)
      {
        err = ESP_OK;
      }
    }
    if (err == ESP_OK)
    {
      err = esp_event_loop_create_default();
      if (err == ESP_ERR_INVALID_STATE)
      {
        err = ESP_OK;
      }
    }
    if (err == ESP_OK)
    {
      wifi_init_config_t config = WIFI_INIT_CONFIG_DEFAULT();
      err = esp_wifi_init(&config);
      if (err == ESP_OK)
      {
        _wifi_initialized = true;
      }
    }
  }
  if (err == ESP_OK && !_wifi_started)
  {
    err = esp_wifi_set_mode(WIFI_MODE_STA);
    if (err == ESP_OK)
    {
      err = esp_wifi_start();
    }
    if (err == ESP_OK)
    {
      _wifi_started = true;
    }
  }
  if (err == ESP_OK)
  {
    err = esp_wifi_set_band_mode(WIFI_BAND_MODE_AUTO);
  }
  return err;
}


wifi_band_t gips_wifi_channel_band(uint8_t channel)
{
  return channel > 14 ? WIFI_BAND_5G : WIFI_BAND_2G;
}


const char *gips_wifi_auth_name(wifi_auth_mode_t auth)
{
  switch (auth)
  {
    case WIFI_AUTH_OPEN: return "open";
    case WIFI_AUTH_WEP: return "WEP";
    case WIFI_AUTH_WPA_PSK: return "WPA";
    case WIFI_AUTH_WPA2_PSK: return "WPA2";
    case WIFI_AUTH_WPA_WPA2_PSK: return "WPA/WPA2";
    case WIFI_AUTH_ENTERPRISE: return "WPA2 enterprise";
    case WIFI_AUTH_WPA3_PSK: return "WPA3";
    case WIFI_AUTH_WPA2_WPA3_PSK: return "WPA2/WPA3";
    case WIFI_AUTH_WAPI_PSK: return "WAPI";
    case WIFI_AUTH_OWE: return "OWE";
    case WIFI_AUTH_WPA3_ENT_192: return "WPA3 enterprise 192";
    case WIFI_AUTH_DPP: return "DPP";
    case WIFI_AUTH_WPA3_ENTERPRISE: return "WPA3 enterprise";
    case WIFI_AUTH_WPA2_WPA3_ENTERPRISE: return "WPA2/WPA3 enterprise";
    case WIFI_AUTH_WPA_ENTERPRISE: return "WPA enterprise";
    default: return "unknown";
  }
}


esp_err_t gips_wifi_scan(wifi_ap_record_t *records, uint16_t capacity,
                        uint16_t *count, uint16_t *total)
{
  if (!records || !capacity || !count || !total)
  {
    return ESP_ERR_INVALID_ARG;
  }

  *count = 0;
  *total = 0;
  esp_err_t err = wifi_init();
  if (err != ESP_OK)
  {
    return err;
  }

  err = esp_wifi_scan_start(NULL, true);
  if (err != ESP_OK)
  {
    // Stop an incomplete scan before freeing any records it collected.
    esp_wifi_scan_stop();
    esp_wifi_clear_ap_list();
    return err;
  }

  err = esp_wifi_scan_get_ap_num(total);
  if (err == ESP_OK)
  {
    *count = capacity;
    err = esp_wifi_scan_get_ap_records(count, records);
  }
  if (err != ESP_OK)
  {
    // A successful records read frees the list. Release it on errors too.
    esp_wifi_clear_ap_list();
    *count = 0;
    *total = 0;
  }
  return err;
}

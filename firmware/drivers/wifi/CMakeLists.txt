idf_component_register(SRCS "gips_wifi.c"
                       INCLUDE_DIRS "."
                       REQUIRES esp_wifi
                       PRIV_REQUIRES esp_event esp_netif nvs_flash)

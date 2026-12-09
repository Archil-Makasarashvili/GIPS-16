idf_component_register(SRCS "gips_rtc.c"
                       INCLUDE_DIRS "."
                       REQUIRES esp_common
                       PRIV_REQUIRES board esp_driver_i2c)

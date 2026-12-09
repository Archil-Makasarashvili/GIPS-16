idf_component_register(SRCS "gips_buttons.c"
                       INCLUDE_DIRS "."
                       REQUIRES esp_common
                       PRIV_REQUIRES board esp_driver_gpio esp_timer)

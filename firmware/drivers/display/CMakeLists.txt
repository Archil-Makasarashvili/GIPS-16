idf_component_register(SRCS "gips_display.c"
                       INCLUDE_DIRS "."
                       REQUIRES esp_common lvgl
                       PRIV_REQUIRES board esp_driver_gpio esp_driver_gptimer
                                     freertos soc)

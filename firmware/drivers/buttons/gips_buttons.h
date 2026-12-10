#pragma once


#include <stdbool.h>

#include "esp_err.h"


esp_err_t gips_buttons_init(void);

// Call init first, then poll periodically to advance all 20 ms debounce states.
esp_err_t gips_buttons_poll(void);

// Getters return the latest debounced state and false before init.
bool gips_button_menu_is_pressed(void);
bool gips_button_mode_is_pressed(void);
bool gips_button_set_is_pressed(void);

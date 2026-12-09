#pragma once


#include <stdint.h>

#include "esp_err.h"
#include "lvgl.h"


#define GIPS_DISPLAY_COLUMNS 111U
#define GIPS_DISPLAY_ROWS 7U


// Each column uses bits 0 through 6 for rows 1 through 7.
typedef struct
{
  uint8_t columns[GIPS_DISPLAY_COLUMNS];
} gips_display_frame_t;


// Initialize the GPIOs and start scanning. Blank frames pulse cathodes only.
void gips_display_init(void);

// Updates are published together. The current scan may show old and new pixels.
esp_err_t gips_display_set_frame(const gips_display_frame_t *frame);

// Call once after lv_init. Set the LVGL tick and run its handler from one task.
lv_display_t *gips_display_create_lvgl(void);

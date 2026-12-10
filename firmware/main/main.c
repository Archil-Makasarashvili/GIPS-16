#include "gips_cli.h"

#include <stdbool.h>

#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "gips_display.h"
#include "lvgl.h"


static uint32_t lvgl_tick_ms(void);


static uint32_t lvgl_tick_ms(void)
{
  return (uint32_t)(esp_timer_get_time() / 1000);
}


void app_main(void)
{
  lv_init();
  lv_tick_set_cb(lvgl_tick_ms);
  gips_display_init();
  lv_display_t *display = gips_display_create_lvgl();
  lv_obj_t *screen = lv_display_get_screen_active(display);
  lv_obj_set_style_bg_color(screen, lv_color_hex(0x000000), LV_PART_MAIN);
  lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, LV_PART_MAIN);

  gips_cli_start();
  while (true)
  {
    lv_timer_handler();
    vTaskDelay(pdMS_TO_TICKS(10));
  }
}

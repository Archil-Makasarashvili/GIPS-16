#include "gips_display.h"

#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#include "driver/gpio.h"
#include "driver/gptimer.h"
#include "esp_attr.h"
#include "freertos/FreeRTOS.h"
#include "gips_board.h"
#include "soc/gpio_reg.h"
#include "soc/soc.h"


#define GPIO_BIT(pin) (UINT32_C(1) << (pin))


typedef enum
{
  k_scan_reset,
  k_scan_column,
  k_scan_rows,
} scan_state_t;


static const uint32_t k_anode_masks[GIPS_DISPLAY_ROWS] = {
  GPIO_BIT(GIPS_PIN_ANODE_1), GPIO_BIT(GIPS_PIN_ANODE_2),
  GPIO_BIT(GIPS_PIN_ANODE_3), GPIO_BIT(GIPS_PIN_ANODE_4),
  GPIO_BIT(GIPS_PIN_ANODE_5), GPIO_BIT(GIPS_PIN_ANODE_6),
  GPIO_BIT(GIPS_PIN_ANODE_7),
};
static const DRAM_ATTR uint32_t k_cathode_masks[] = {
  GPIO_BIT(GIPS_PIN_CATHODE_1),
  GPIO_BIT(GIPS_PIN_CATHODE_2),
  GPIO_BIT(GIPS_PIN_CATHODE_3),
};
static const DRAM_ATTR uint32_t k_anode_output_mask =
    GPIO_BIT(GIPS_PIN_ANODE_1) | GPIO_BIT(GIPS_PIN_ANODE_2) |
    GPIO_BIT(GIPS_PIN_ANODE_3) | GPIO_BIT(GIPS_PIN_ANODE_4) |
    GPIO_BIT(GIPS_PIN_ANODE_5) | GPIO_BIT(GIPS_PIN_ANODE_6) |
    GPIO_BIT(GIPS_PIN_ANODE_7);
static const DRAM_ATTR uint32_t k_cathode_output_mask =
    GPIO_BIT(GIPS_PIN_CATHODE_0) |
    GPIO_BIT(GIPS_PIN_CATHODE_1) | GPIO_BIT(GIPS_PIN_CATHODE_2) |
    GPIO_BIT(GIPS_PIN_CATHODE_3);
static const DRAM_ATTR uint64_t k_reset_us = 360;
static const DRAM_ATTR uint64_t k_anode_delay_us = 12;
static const DRAM_ATTR uint64_t k_column_us = 100;


static uint32_t _column_levels[GIPS_DISPLAY_COLUMNS];
static portMUX_TYPE _frame_lock = portMUX_INITIALIZER_UNLOCKED;
static uint32_t _lvgl_buffer[
    (LV_DRAW_BUF_SIZE(GIPS_DISPLAY_COLUMNS,
                      GIPS_DISPLAY_ROWS,
                      LV_COLOR_FORMAT_I1) + 3U) / 4U];
static unsigned _column;
static scan_state_t _scan_state = k_scan_reset;


static void lvgl_flush(lv_display_t *display, const lv_area_t *area, uint8_t *pixels);
static bool scan_timer_callback(gptimer_handle_t timer, const gptimer_alarm_event_data_t *event, void *user_data);
static void start_scan(void);
static void clear_outputs(void);


void gips_display_init(void)
{
  // Start with every display line low before enabling the GPIO outputs.
  clear_outputs();
  const gpio_config_t gpio = {
    .pin_bit_mask = k_anode_output_mask | k_cathode_output_mask,
    .mode = GPIO_MODE_OUTPUT,
  };
  gpio_config(&gpio);
  start_scan();
}


static bool IRAM_ATTR scan_timer_callback(gptimer_handle_t timer, const gptimer_alarm_event_data_t *event, void *user_data)
{
  (void)user_data;
  gptimer_alarm_config_t next_edge = {0};
  if (_scan_state == k_scan_reset)
  {
    clear_outputs();
    REG_WRITE(GPIO_OUT_W1TS_REG, GPIO_BIT(GIPS_PIN_CATHODE_0));
    _column = 0;
    _scan_state = k_scan_column;
    next_edge.alarm_count = event->count_value + k_reset_us;
  }
  else if (_scan_state == k_scan_column)
  {
    clear_outputs();
    REG_WRITE(GPIO_OUT_W1TS_REG, k_cathode_masks[_column % 3U]);
    _scan_state = k_scan_rows;
    // Give the selected cathode 12 us to settle before driving the anodes.
    next_edge.alarm_count = event->count_value + k_anode_delay_us;
  }
  else
  {
    REG_WRITE(GPIO_OUT_W1TS_REG, _column_levels[_column]);
    ++_column;
    _scan_state = _column < GIPS_DISPLAY_COLUMNS ?
        k_scan_column : k_scan_reset;
    // The remaining 88 us completes the 100 us column interval.
    next_edge.alarm_count = event->count_value +
                            k_column_us - k_anode_delay_us;
  }

  gptimer_set_alarm_action(timer, &next_edge);
  return false;
}


static void IRAM_ATTR clear_outputs(void)
{
  REG_WRITE(GPIO_OUT_W1TC_REG, k_anode_output_mask);
  REG_WRITE(GPIO_OUT_W1TC_REG, k_cathode_output_mask);
}


static void start_scan(void)
{
  gptimer_handle_t scan_timer = NULL;
  const gptimer_config_t config = {
    .clk_src = GPTIMER_CLK_SRC_DEFAULT,
    .direction = GPTIMER_COUNT_UP,
    .resolution_hz = 1000000,
  };
  gptimer_new_timer(&config, &scan_timer);

  const gptimer_event_callbacks_t callbacks = {
    .on_alarm = scan_timer_callback,
  };
  const gptimer_alarm_config_t first_edge = {.alarm_count = 1};
  gptimer_register_event_callbacks(scan_timer, &callbacks, NULL);
  gptimer_set_alarm_action(scan_timer, &first_edge);
  gptimer_enable(scan_timer);
  gptimer_start(scan_timer);
}


static void lvgl_flush(lv_display_t *display, const lv_area_t *area, uint8_t *pixels)
{
  // FULL mode sends the whole screen in one flush with this packed I1 stride.
  const uint8_t *colors = pixels +
      LV_COLOR_INDEXED_PALETTE_SIZE(LV_COLOR_FORMAT_I1) * sizeof(lv_color32_t);
  gips_display_frame_t frame = {0};
  uint32_t stride = lv_draw_buf_width_to_stride(GIPS_DISPLAY_COLUMNS, LV_COLOR_FORMAT_I1);

  (void)area;
  for (unsigned y = 0; y < GIPS_DISPLAY_ROWS; ++y)
  {
    for (unsigned x = 0; x < GIPS_DISPLAY_COLUMNS; ++x)
    {
      size_t index = y * stride + x / 8U;
      uint8_t pixel_mask = (uint8_t)(0x80U >> (x % 8U));
      uint8_t row = (uint8_t)(1U << y);
      if (colors[index] & pixel_mask)
      {
        frame.columns[x] |= row;
      }
    }
  }

  gips_display_set_frame(&frame);
  lv_display_flush_ready(display);
}


lv_display_t *gips_display_create_lvgl(void)
{
  lv_display_t *display = lv_display_create(GIPS_DISPLAY_COLUMNS, GIPS_DISPLAY_ROWS);
  lv_display_set_color_format(display, LV_COLOR_FORMAT_I1);
  lv_display_set_buffers(display, _lvgl_buffer, NULL, sizeof(_lvgl_buffer), LV_DISPLAY_RENDER_MODE_FULL);
  lv_display_set_flush_cb(display, lvgl_flush);
  return display;
}


esp_err_t gips_display_set_frame(const gips_display_frame_t *frame)
{
  if (frame == NULL)
  {
    return ESP_ERR_INVALID_ARG;
  }

  uint32_t levels[GIPS_DISPLAY_COLUMNS] = {0};
  for (unsigned column = 0; column < GIPS_DISPLAY_COLUMNS; ++column)
  {
    for (unsigned row = 0; row < GIPS_DISPLAY_ROWS; ++row)
    {
      if (frame->columns[column] & (1U << row))
      {
        levels[column] |= k_anode_masks[row];
      }
    }
  }

  // Copy the whole frame at once. The current scan may show old and new pixels.
  portENTER_CRITICAL(&_frame_lock);
  memcpy(_column_levels, levels, sizeof(levels));
  portEXIT_CRITICAL(&_frame_lock);
  return ESP_OK;
}

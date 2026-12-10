#include "gips_buttons.h"

#include "driver/gpio.h"
#include "esp_timer.h"
#include "gips_board.h"


typedef struct
{
  bool candidate;
  bool pressed;
  int64_t changed_at_us;
} button_state_t;


static const int64_t k_debounce_us = 20000;
static button_state_t _menu_state;
static button_state_t _mode_state;
static button_state_t _set_state;
static bool _initialized;


static void update_button(gpio_num_t pin,
                          button_state_t *state,
                          int64_t now_us);


esp_err_t gips_buttons_init(void)
{
  if (_initialized)
  {
    return ESP_OK;
  }

  // The board has external pull-ups and the switches close to ground.
  gpio_config_t config = {
    .pin_bit_mask = (1ULL << GIPS_PIN_BUTTON_MENU) |
                    (1ULL << GIPS_PIN_BUTTON_MODE) |
                    (1ULL << GIPS_PIN_BUTTON_SET),
    .mode = GPIO_MODE_INPUT,
  };
  esp_err_t err = gpio_config(&config);
  if (err == ESP_OK)
  {
    _initialized = true;
  }
  return err;
}


esp_err_t gips_buttons_poll(void)
{
  if (!_initialized)
  {
    return ESP_ERR_INVALID_STATE;
  }

  int64_t now_us = esp_timer_get_time();
  update_button(GIPS_PIN_BUTTON_MENU, &_menu_state, now_us);
  update_button(GIPS_PIN_BUTTON_MODE, &_mode_state, now_us);
  update_button(GIPS_PIN_BUTTON_SET, &_set_state, now_us);
  return ESP_OK;
}


bool gips_button_menu_is_pressed(void)
{
  return _menu_state.pressed;
}


bool gips_button_mode_is_pressed(void)
{
  return _mode_state.pressed;
}


bool gips_button_set_is_pressed(void)
{
  return _set_state.pressed;
}


static void update_button(gpio_num_t pin,
                          button_state_t *state,
                          int64_t now_us)
{
  bool raw_pressed = gpio_get_level(pin) == 0;
  if (raw_pressed != state->candidate)
  {
    state->candidate = raw_pressed;
    state->changed_at_us = now_us;
  }
  else if (now_us - state->changed_at_us >= k_debounce_us)
  {
    state->pressed = raw_pressed;
  }
}

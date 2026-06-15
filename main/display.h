#include "esp_err.h"
#include "driver/i2c_master.h"

esp_err_t ssd1306_init(i2c_master_bus_handle_t bus_handle);
void      fb_clear(void);
void      fb_draw_char(int x, int y, char c);
void      fb_draw_string(int x, int y, const char *str);
esp_err_t fb_update_display(void);
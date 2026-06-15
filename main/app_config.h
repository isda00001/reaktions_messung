// =============================================================================
// I2C Bus Configuration
// =============================================================================
#define APP_I2C_PORT            I2C_NUM_0
#define APP_I2C_SCL_PIN         GPIO_NUM_6
#define APP_I2C_SDA_PIN         GPIO_NUM_5
#define APP_I2C_FREQ_HZ         100000      // 100 kHz (Standard Mode)
#define APP_I2C_TIMEOUT_MS      1000

// =============================================================================
// SSD1306 Display Configuration
// =============================================================================
#define SSD1306_I2C_ADDR        0x3C      // Default I2C address (SA0=GND)

#define DISPLAY_WIDTH           128
#define DISPLAY_HEIGHT          32
#define DISPLAY_PAGES           (DISPLAY_HEIGHT / 8)  // 4 pages for 32px height
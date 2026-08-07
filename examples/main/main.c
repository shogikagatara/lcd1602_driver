#include "lcd1602_driver.h"

#define I2C_PORT 0
#define I2C_MASTER_SDA 21
#define I2C_MASTER_SCL 22

#define I2C_1602_LCD_ADDRES 0x27
#define I2C_1602_LCD_SPEED_HZ 100000

i2c_master_dev_handle_t init_i2c(void)
{
    i2c_master_dev_handle_t dev_handle;
    i2c_master_bus_handle_t bus_handle;
    const i2c_master_bus_config_t i2c_master_conf = {
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .i2c_port = I2C_PORT,
        .scl_io_num = I2C_MASTER_SCL,
        .sda_io_num = I2C_MASTER_SDA,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true};

    const i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = I2C_1602_LCD_ADDRES,
        .scl_speed_hz = I2C_1602_LCD_SPEED_HZ};

    ESP_ERROR_CHECK(i2c_new_master_bus(&i2c_master_conf, &bus_handle));

    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus_handle, &dev_cfg, &dev_handle));

    return dev_handle;
}

void app_main(void)
{
    i2c_master_dev_handle_t dev_handle;
    lcd1602_t lcd;
    uint8_t custom_char[] = {
        0x00, 0x00, 0x0A, 0x00,
        0x11, 0x0E, 0x00, 0x00};

    dev_handle = init_i2c();

    // Initialize display and lcd1602_t
    ESP_ERROR_CHECK(lcd1602_init(&lcd, dev_handle));

    // Write custom character in CGRAM location 0x0
    ESP_ERROR_CHECK(lcd1602_custom_char(lcd, 0, custom_char));

    // Set DDRAM address to 00H and return cursor to original position
    ESP_ERROR_CHECK(lcd1602_home(lcd));

    // Write a string
    ESP_ERROR_CHECK(lcd1602_send_string(lcd, "LCD1602 driver"));

    // Move the cursor to the second line
    ESP_ERROR_CHECK(lcd1602_set_cursor(lcd, 1, 0));

    // Write a string
    ESP_ERROR_CHECK(lcd1602_send_string(lcd, "ESP-IDF Demo "));

    // Display custom character from CGRAM location 0x0
    ESP_ERROR_CHECK(lcd1602_send_char(lcd, 0x0));
}
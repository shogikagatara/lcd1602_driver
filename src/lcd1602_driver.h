#ifndef LCD1602_DRIVER_H
#define LCD1602_DRIVER_H

#include "driver/i2c_master.h"

#define LCD_STR_BUF 64
#define LCD_CST_CHAR_BUF 32

#define LCD_RS 0b1    // Commands
#define LCD_RW 0b10   // Write
#define LCD_EN 0b100  // Enable
#define LCD_BL 0b1000 // Backlight

#define LCD_CMD 0x00

#define LCD_CLR 0x01
#define LCD_HOME 0x02
#define LCD_BLINK 0x01
#define LCD_CURSOR 0x02

#define LCD_BYTES_PER_CHAR 4

struct lcd1602_struct
{
    i2c_master_dev_handle_t dev_handle;
    uint8_t cursor_state;
};

typedef struct lcd1602_struct *lcd1602_t;

/**
 * @brief Initialize a new lcd display.
 *
 * Allocate memory for a new LCD1602 instance and initialize the display.
 *
 * @param lcd_t Pointer to a variable that will receive the lcd1602 handle.
 * @param dev_handle ESP-IDF I2C device handle associated with the LCD.
 *
 * @return
 *      - ESP_OK: On success.
 *      - ESP_ERR_NO_MEM: Failed to allocate memory.
 *      - Other ESP-IDF error codes returned by the I²C driver.
 */
esp_err_t lcd1602_init(lcd1602_t *lcd_t, i2c_master_dev_handle_t dev_handle);

/**
 * @brief Delete the lcd handle.
 *
 * @param lcd_t lcd1602 handle.
 *
 * @return
 *      - ESP_OK: On success.
 *      - ESP_ERR_INVALID_ARG: if lcd_t is NULL
 */
esp_err_t lcd1602_destroy(lcd1602_t lcd_t);

/**
 * @brief Send one byte to the lcd.
 *
 * @param lcd_t lcd1602 handle.
 * @param data ASCII character or instruction for the lcd.
 * @param rs rs = LCD_RS: the screen treats the data as a character.
 *           rs = LCD_CMD: the screen treats the data as a command.
 *  @return
 *      - ESP_OK: On success.
 *      - ESP_ERR_INVALID_ARG: if lcd_t is NULL
 *      - Other ESP-IDF error codes returned by the I²C driver.
 */
esp_err_t lcd1602_send(lcd1602_t lcd_t, uint8_t data, uint8_t rs);

/**
 * @brief Send string to the lcd.
 *
 * @param lcd_t lcd1602 handle.
 * @param str Pointer to a string.
 *
 * @return
 *      - ESP_OK: On success.
 *      - ESP_ERR_INVALID_ARG: if lcd_t or str is NULL
 *      - Other ESP-IDF error codes returned by the I²C driver.
 */
esp_err_t lcd1602_send_string(lcd1602_t lcd_t, const char *str);

/**
 * @brief Send char to the lcd.
 *
 * Wrapper for the lcd1602_send function.
 *
 * @param lcd_t lcd1602 handle.
 * @param ch ASCII character to send.
 *
 * @return
 *      - ESP_OK: On success.
 *      - ESP_ERR_INVALID_ARG: if lcd_t is NULL
 *      - Other ESP-IDF error codes returned by the I²C driver.
 */
esp_err_t lcd1602_send_char(lcd1602_t lcd_t, const uint8_t ch);

/**
 * @brief Delete all custom characters from CGRAM memory.
 *
 * @param lcd_t lcd1602 handle.
 * @return
 *      - ESP_OK: On success.
 *      - ESP_ERR_INVALID_ARG: if lcd_t is NULL
 *      - Other ESP-IDF error codes returned by the I²C driver.
 */
esp_err_t lcd1602_clr_custom_chars(lcd1602_t lcd_t);

/**
 * @brief Write custom character in CGRAM memory.
 *
 * @param lcd_t lcd1602 handle.
 * @param cgram_address The address in CGRAM where you want to write the custom character.
 *                      The lcd 1602 display has 8 available memory cells in CGRAM for custom characters.
 *                      Valid range: 0-7.
 * @param pattern Pointer to an array containing the pattern.
 *                The pattern must be array of 8 bytes
 *
 * @return
 *      - ESP_OK: On success.
 *      - ESP_ERR_INVALID_ARG: if lcd_t or pattern is NULL or if value of cgram_address is greater than 7.
 *      - Other ESP-IDF error codes returned by the I²C driver.
 */
esp_err_t lcd1602_custom_char(lcd1602_t lcd_t, uint8_t cgram_address, const uint8_t *pattern);

/**
 * @brief Set a new cursor position
 *
 * @param lcd_t lcd1602 handle
 * @param col Set the column.
 *            Allowed values for the col:  0-1
 * @param row Set the row.
 *            Allowed values for the row:  0-15
 *
 * @return
 *      - ESP_OK: On success.
 *      - ESP_ERR_INVALID_ARG: if lcd_t is NULL or if col > 2 or row >=16.
 *      - Other ESP-IDF error codes returned by the I²C driver.
 */
esp_err_t lcd1602_set_cursor(lcd1602_t lcd_t, uint8_t col, uint8_t row);

/**
 * @brief Set DDRAM address to "00H"
 *
 * Set DDRAM address to “00H” from AC and
 * return cursor to its original position if
 * shifted. The contents of DDRAM are not changed
 *
 * @param lcd_t lcd1602 handle
 *
 * @return
 *      - ESP_OK: On success.
 *      - ESP_ERR_INVALID_ARG: if lcd_t is NULL
 *      - Other ESP-IDF error codes returned by the I²C driver.
 */
esp_err_t lcd1602_home(lcd1602_t lcd_t);

/**
 * @brief Clear display and set DDRAM address to "00H"
 *
 * @param lcd_t lcd1602 handle
 *
 * @return
 *      - ESP_OK: On success.
 *      - ESP_ERR_INVALID_ARG: if lcd_t is NULL
 *      - Other ESP-IDF error codes returned by the I²C driver.
 */
esp_err_t lcd1602_clear(lcd1602_t lcd_t);

/**
 * @brief Turn on cursor
 *
 * @param lcd_t lcd1602 handle
 *
 * @return
 *      - ESP_OK: On success.
 *      - ESP_ERR_INVALID_ARG: if lcd_t is NULL
 *      - Other ESP-IDF error codes returned by the I²C driver.
 */
esp_err_t lcd1602_cursor(lcd1602_t lcd_t);

/**
 * @brief Turn off cursor
 *
 * @param lcd_t lcd1602 handle
 *
 * @return
 *      - ESP_OK: On success.
 *      - ESP_ERR_INVALID_ARG: if lcd_t is NULL
 *      - Other ESP-IDF error codes returned by the I²C driver.
 */
esp_err_t lcd1602_no_cursor(lcd1602_t lcd_t);

/**
 * @brief Turn on blinking of cursor
 *
 * @param lcd_t lcd1602 handle
 *
 * @return
 *      - ESP_OK: On success.
 *      - ESP_ERR_INVALID_ARG: if lcd_t is NULL
 *      - Other ESP-IDF error codes returned by the I²C driver.
 */
esp_err_t lcd1602_blink(lcd1602_t lcd_t);

/**
 * @brief Turn off blinking of cursor
 *
 * @param lcd_t lcd1602 handle
 *
 * @return
 *      - ESP_OK: On success.
 *      - ESP_ERR_INVALID_ARG: if lcd_t is NULL
 *      - Other ESP-IDF error codes returned by the I²C driver.
 */
esp_err_t lcd1602_no_blink(lcd1602_t lcd_t);

#endif
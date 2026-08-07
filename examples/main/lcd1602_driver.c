#include "lcd1602_driver.h"
#include "esp_check.h"
#include "freertos/FreeRTOS.h"
#include <stdlib.h>

#define LCD_CHECK(expre)       \
    do                         \
    {                          \
        esp_err = (expre);     \
        if (esp_err != ESP_OK) \
        {                      \
            free(lcd_local);   \
            return esp_err;    \
        }                      \
                               \
    } while (0)

static void encode_byte(uint8_t byte, uint8_t *tx_buffer, int index, uint8_t rs)
{
    uint8_t data_l_nip, data_u_nip;
    data_u_nip = (byte & 0xF0);
    data_l_nip = (byte & 0xF) << 4;

    tx_buffer[index] = data_u_nip | LCD_BL | LCD_EN | rs;
    tx_buffer[index + 1] = data_u_nip | LCD_BL;
    tx_buffer[index + 2] = data_l_nip | LCD_BL | LCD_EN | rs;
    tx_buffer[index + 3] = data_l_nip | LCD_BL;
}

esp_err_t lcd1602_send(lcd1602_t lcd_t, uint8_t data, uint8_t rs)
{
    uint8_t tx_buffer[4];
    if (lcd_t == NULL)
        return ESP_ERR_INVALID_ARG;
    encode_byte(data, tx_buffer, 0, rs);

    return i2c_master_transmit(lcd_t->dev_handle, tx_buffer, sizeof(tx_buffer), 100);
}

esp_err_t lcd1602_init(lcd1602_t *lcd_t, i2c_master_dev_handle_t dev_handle)
{
    esp_err_t esp_err;
    lcd1602_t lcd_local;
    lcd_local = malloc(sizeof(struct lcd1602_struct));
    if (lcd_local == NULL)
        return ESP_ERR_NO_MEM;

    lcd_local->dev_handle = dev_handle;

    vTaskDelay(pdMS_TO_TICKS(500));
    LCD_CHECK(lcd1602_send(lcd_local, 0x30, LCD_CMD));
    vTaskDelay(pdMS_TO_TICKS(5));
    LCD_CHECK(lcd1602_send(lcd_local, 0x30, LCD_CMD));
    vTaskDelay(pdMS_TO_TICKS(1));
    LCD_CHECK(lcd1602_send(lcd_local, 0x30, LCD_CMD));
    vTaskDelay(pdMS_TO_TICKS(1));

    if (esp_err != ESP_OK)
    {
        free(lcd_local);
        return esp_err;
    }

    LCD_CHECK(lcd1602_send(lcd_local, 0x20, LCD_CMD));
    vTaskDelay(pdMS_TO_TICKS(10));
    LCD_CHECK(lcd1602_send(lcd_local, 0x28, LCD_CMD));
    vTaskDelay(pdMS_TO_TICKS(10));
    LCD_CHECK(lcd1602_send(lcd_local, 0x8, LCD_CMD));
    vTaskDelay(pdMS_TO_TICKS(10));
    LCD_CHECK(lcd1602_send(lcd_local, 0x1, LCD_CMD));
    vTaskDelay(pdMS_TO_TICKS(10));
    LCD_CHECK(lcd1602_send(lcd_local, 0x6, LCD_CMD));
    vTaskDelay(pdMS_TO_TICKS(10));
    LCD_CHECK(lcd1602_send(lcd_local, 0x0C, LCD_CMD));
    vTaskDelay(pdMS_TO_TICKS(10));

    lcd_local->cursor_state = 0x0C;
    *lcd_t = lcd_local;
    return ESP_OK;
}

esp_err_t lcd1602_destroy(lcd1602_t lcd_t)
{
    if (lcd_t == NULL)
        return ESP_ERR_INVALID_ARG;

    free(lcd_t);

    return ESP_OK;
}

esp_err_t lcd1602_set_cursor(lcd1602_t lcd_t, uint8_t col, uint8_t row)
{

    if (col > 2 || row >= 16 || lcd_t == NULL)
        return ESP_ERR_INVALID_ARG;

    switch (col)
    {
    case 0:
        row |= 0x80;
        break;
    case 1:
        row |= 0xC0;
        break;
    }
    ESP_RETURN_ON_ERROR(lcd1602_send(lcd_t, row, LCD_CMD), "LCD1602", "Failed to set cursor position");
    return ESP_OK;
}

esp_err_t lcd1602_send_string(lcd1602_t lcd_t, const char *str)
{
    uint8_t tx_buffer[LCD_STR_BUF];
    int nip_count = 0;

    if (str == NULL || lcd_t == NULL)
        return ESP_ERR_INVALID_ARG;

    while (*str && nip_count + 4 <= LCD_STR_BUF)
    {
        encode_byte((uint8_t)*str, tx_buffer, nip_count, LCD_RS);

        nip_count += LCD_BYTES_PER_CHAR;
        str++;
    }

    return i2c_master_transmit(lcd_t->dev_handle, tx_buffer, nip_count, 100);
}

esp_err_t lcd1602_send_char(lcd1602_t lcd_t, const uint8_t ch)
{
    return lcd1602_send(lcd_t, ch, LCD_RS);
}

esp_err_t lcd1602_clr_custom_chars(lcd1602_t lcd_t)
{
    esp_err_t esp_err;
    uint8_t blank_pattern[] = {
        0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0};

    if (lcd_t == NULL)
        return ESP_ERR_INVALID_ARG;

    for (int i = 0; i < 8; i++)
    {
        esp_err = lcd1602_custom_char(lcd_t, i, blank_pattern);
        if (esp_err != ESP_OK)
            return esp_err;
    }
    return ESP_OK;
}

esp_err_t lcd1602_custom_char(lcd1602_t lcd_t, uint8_t cgram_address, const uint8_t *pattern)
{
    uint8_t address, tx_buffer[LCD_CST_CHAR_BUF];

    if (lcd_t == NULL || pattern == NULL || cgram_address > 8)
        return ESP_ERR_INVALID_ARG;

    address = (cgram_address << 3) | 0x40;

    ESP_RETURN_ON_ERROR(lcd1602_send(lcd_t, address, LCD_CMD), "LCD1602", "Failed to write custom character");

    for (int i = 0; i < 8; i++)
    {
        encode_byte(pattern[i], tx_buffer, i * LCD_BYTES_PER_CHAR, LCD_RS);
    }
    return i2c_master_transmit(lcd_t->dev_handle, tx_buffer, sizeof(tx_buffer), 300);
}

esp_err_t lcd1602_home(lcd1602_t lcd_t)
{

    if (lcd_t == NULL)
        return ESP_ERR_INVALID_ARG;

    ESP_RETURN_ON_ERROR(lcd1602_send(lcd_t, LCD_HOME, LCD_CMD), "LCD1602", "Failed to send HOME command");

    vTaskDelay(pdMS_TO_TICKS(10));
    return ESP_OK;
}

esp_err_t lcd1602_clear(lcd1602_t lcd_t)
{
    if (lcd_t == NULL)
        return ESP_ERR_INVALID_ARG;

    ESP_RETURN_ON_ERROR(lcd1602_send(lcd_t, LCD_CLR, LCD_CMD), "LCD1602", "Failed to send CLEAR command");
    vTaskDelay(pdMS_TO_TICKS(10));
    return ESP_OK;
}

esp_err_t lcd1602_cursor(lcd1602_t lcd_t)
{
    if (lcd_t == NULL)
        return ESP_ERR_INVALID_ARG;

    lcd_t->cursor_state |= LCD_CURSOR;
    ESP_RETURN_ON_ERROR(lcd1602_send(lcd_t, LCD_HOME, LCD_CMD), "LCD1602", "Failed to disable cursor");
    return ESP_OK;
}

esp_err_t lcd1602_no_cursor(lcd1602_t lcd_t)
{

    if (lcd_t == NULL)
        return ESP_ERR_INVALID_ARG;

    lcd_t->cursor_state &= ~LCD_CURSOR;
    ESP_RETURN_ON_ERROR(lcd1602_send(lcd_t, LCD_HOME, LCD_CMD), "LCD1602", "Failed to enable cursor");
    return ESP_OK;
}

esp_err_t lcd1602_blink(lcd1602_t lcd_t)
{
    if (lcd_t == NULL)
        return ESP_ERR_INVALID_ARG;

    lcd_t->cursor_state |= LCD_BLINK;
    ESP_RETURN_ON_ERROR(lcd1602_send(lcd_t, LCD_HOME, LCD_CMD), "LCD1602", "Failed to enable cursor blink");
    return ESP_OK;
}

esp_err_t lcd1602_no_blink(lcd1602_t lcd_t)
{
    if (lcd_t == NULL)
        return ESP_ERR_INVALID_ARG;

    lcd_t->cursor_state &= ~LCD_BLINK;
    ESP_RETURN_ON_ERROR(lcd1602_send(lcd_t, LCD_HOME, LCD_CMD), "LCD1602", "Failed to disable cursor blink");
    return ESP_OK;
}
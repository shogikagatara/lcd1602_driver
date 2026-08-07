#  LCD1602 DRIVER for ESP-IDF
![Description of image](assets/header.PNG)

A lightweight driver for lcd1602 display connected via a PCF8574 I2C backpack
## 🚀 FEATURES
-Supports multiple LCD instances  
-Supports only 4 bit mode  
-Supports Write-only operation  
-Cursor and display control  
-Custom character support (CGRAM)  
-ESP-IDF v5.x compatible  
-I2C (PCF8574) interface  

## 📦 INSTALLATION
Copy the source and header files from the 'src/' into your project

## 🔌 WIRING


    |  ESP32    |  LCD  |
    |-------------------|
    |   GND    <-> GND  |
    |   5V     <-> VCC  |
    |  GPIO 21 <-> SDA  |
    |  GPIO 22 <-> SCL  |

![Description of image](assets/wiring_wokwi.png)  
Wiring diagram created using Wokwi

## 🛠️ EXAMPLE
For a complete example, see the `examples/main/` directory.

```c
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
```
## 📄 LICENSE 
This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation. See the [LICENSE](LICENSE.md) file for details.

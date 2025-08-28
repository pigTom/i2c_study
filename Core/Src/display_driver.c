#include "display_driver.h"
#include "font_data.h"
#include <string.h>
#include <stdio.h>

/* Private variables ---------------------------------------------------------*/
Display_Info_t display_info = {0};
static uint8_t display_buffer[DISPLAY_WIDTH * DISPLAY_PAGES] = {0};
static bool animation_running = false;
static uint16_t animation_delay = ANIMATION_DELAY_MS;

/* Private function prototypes -----------------------------------------------*/
static bool Display_DetectType(void);
static void Display_UpdateBuffer(void);

/**
 * @brief Initialize I2C display
 * @retval true if successful, false if failed
 */
bool Display_Init(void)
{
    uint8_t addr_list[] = {DISPLAY_I2C_ADDR_1, DISPLAY_I2C_ADDR_2, DISPLAY_I2C_ADDR_3};
    uint8_t i;
    
    // Try to find the display by testing different addresses
    for (i = 0; i < sizeof(addr_list); i++) {
        if (HAL_I2C_IsDeviceReady(&hi2c2, addr_list[i] << 1, 3, 1000) == HAL_OK) {
            display_info.address = addr_list[i];
            display_info.initialized = true;
            break;
        }
    }
    
    if (!display_info.initialized) {
        return false;
    }
    
    // Detect display type
    if (!Display_DetectType()) {
        display_info.type = DISPLAY_TYPE_OLED; // Default to OLED
    }
    
    // Initialize display with basic commands
    if (display_info.type == DISPLAY_TYPE_OLED) {
        // OLED initialization sequence
        uint8_t init_commands[] = {
            DISPLAY_CMD_DISPLAY_OFF,
            DISPLAY_CMD_SET_DISPLAY_CLOCK_DIV, 0x80,
            DISPLAY_CMD_SET_PRE_CHARGE_PERIOD, 0xF1,
            DISPLAY_CMD_SET_VCOMH_DESELECT, 0x40,
            DISPLAY_CMD_MEMORY_MODE, 0x00,
            DISPLAY_CMD_SEG_REMAP | 0x1,
            DISPLAY_CMD_COM_SCAN_DEC,
            DISPLAY_CMD_CHARGE_PUMP, 0x14,
            DISPLAY_CMD_DISPLAY_ON
        };
        
        if (!Display_SendCommandSequence(init_commands, sizeof(init_commands))) {
            return false;
        }
    }
    
    // Set default contrast and clear display
    Display_SetContrast(128);
    Display_Clear();
    
    return true;
}

/**
 * @brief Deinitialize display
 * @retval true if successful, false if failed
 */
bool Display_Deinit(void)
{
    if (!display_info.initialized) {
        return false;
    }
    
    Display_SendCommand(DISPLAY_CMD_DISPLAY_OFF);
    display_info.initialized = false;
    
    return true;
}

/**
 * @brief Check if display is ready
 * @retval true if ready, false otherwise
 */
bool Display_IsReady(void)
{
    return display_info.initialized;
}

/**
 * @brief Set display contrast
 * @param contrast: Contrast value (0-255)
 */
void Display_SetContrast(uint8_t contrast)
{
    if (!display_info.initialized) return;
    
    display_info.contrast = contrast;
    Display_SendCommand(0x81);
    Display_SendCommand(contrast);
}

/**
 * @brief Set display inverted mode
 * @param inverted: true for inverted, false for normal
 */
void Display_SetInverted(bool inverted)
{
    if (!display_info.initialized) return;
    
    display_info.inverted = inverted;
    Display_SendCommand(inverted ? 0xA7 : 0xA6);
}

/**
 * @brief Send command to display
 * @param command: Command byte to send
 * @retval true if successful, false if failed
 */
bool Display_SendCommand(uint8_t command)
{
    if (!display_info.initialized) return false;
    
    uint8_t buffer[2];
    buffer[0] = 0x00;  // Command mode
    buffer[1] = command;
    
    return (HAL_I2C_Master_Transmit(&hi2c2, display_info.address << 1, buffer, 2, 1000) == HAL_OK);
}

/**
 * @brief Send data to display
 * @param data: Data byte to send
 * @retval true if successful, false if failed
 */
bool Display_SendData(uint8_t data)
{
    if (!display_info.initialized) return false;
    
    uint8_t buffer[2];
    buffer[0] = 0x40;  // Data mode
    buffer[1] = data;
    
    return (HAL_I2C_Master_Transmit(&hi2c2, display_info.address << 1, buffer, 2, 1000) == HAL_OK);
}

/**
 * @brief Send command sequence to display
 * @param commands: Array of commands
 * @param length: Number of commands
 * @retval true if successful, false if failed
 */
bool Display_SendCommandSequence(const uint8_t* commands, uint16_t length)
{
    if (!display_info.initialized || !commands) return false;
    
    for (uint16_t i = 0; i < length; i++) {
        if (!Display_SendCommand(commands[i])) {
            return false;
        }
    }
    
    return true;
}

/**
 * @brief Send data sequence to display
 * @param data: Array of data bytes
 * @param length: Number of data bytes
 * @retval true if successful, false if failed
 */
bool Display_SendDataSequence(const uint8_t* data, uint16_t length)
{
    if (!display_info.initialized || !data) return false;
    
    for (uint16_t i = 0; i < length; i++) {
        if (!Display_SendData(data[i])) {
            return false;
        }
    }
    
    return true;
}

/**
 * @brief Clear the display
 * @retval true if successful, false if failed
 */
bool Display_Clear(void)
{
    if (!display_info.initialized) return false;
    
    // Clear buffer
    memset(display_buffer, 0, sizeof(display_buffer));
    
    // Clear display memory
    for (uint8_t page = 0; page < DISPLAY_PAGES; page++) {
        Display_SendCommand(DISPLAY_CMD_PAGE_ADDR);
        Display_SendCommand(page);
        Display_SendCommand(DISPLAY_CMD_COLUMN_ADDR);
        Display_SendCommand(0);
        Display_SendCommand(DISPLAY_WIDTH - 1);
        
        for (uint8_t col = 0; col < DISPLAY_WIDTH; col++) {
            Display_SendData(0x00);
        }
    }
    
    return true;
}

/**
 * @brief Fill display with pattern
 * @param pattern: Pattern to fill with
 * @retval true if successful, false if failed
 */
bool Display_Fill(uint8_t pattern)
{
    if (!display_info.initialized) return false;
    
    // Fill buffer
    memset(display_buffer, pattern, sizeof(display_buffer));
    
    // Fill display memory
    for (uint8_t page = 0; page < DISPLAY_PAGES; page++) {
        Display_SendCommand(DISPLAY_CMD_PAGE_ADDR);
        Display_SendCommand(page);
        Display_SendCommand(DISPLAY_CMD_COLUMN_ADDR);
        Display_SendCommand(0);
        Display_SendCommand(DISPLAY_WIDTH - 1);
        
        for (uint8_t col = 0; col < DISPLAY_WIDTH; col++) {
            Display_SendData(pattern);
        }
    }
    
    return true;
}

/**
 * @brief Set pixel in display buffer
 * @param x: X coordinate (0-127)
 * @param y: Y coordinate (0-63)
 * @param on: true to turn on, false to turn off
 * @retval true if successful, false if failed
 */
bool Display_SetPixel(uint8_t x, uint8_t y, bool on)
{
    if (!display_info.initialized || x >= DISPLAY_WIDTH || y >= DISPLAY_HEIGHT) {
        return false;
    }
    
    uint8_t page = y / 8;
    uint8_t bit = y % 8;
    uint16_t buffer_index = page * DISPLAY_WIDTH + x;
    
    if (on) {
        display_buffer[buffer_index] |= (1 << bit);
    } else {
        display_buffer[buffer_index] &= ~(1 << bit);
    }
    
    return true;
}

/**
 * @brief Update display from buffer
 * @retval true if successful, false if failed
 */
bool Display_Update(void)
{
    if (!display_info.initialized) return false;
    
    for (uint8_t page = 0; page < DISPLAY_PAGES; page++) {
        Display_SendCommand(DISPLAY_CMD_PAGE_ADDR);
        Display_SendCommand(page);
        Display_SendCommand(DISPLAY_CMD_COLUMN_ADDR);
        Display_SendCommand(0);
        Display_SendCommand(DISPLAY_WIDTH - 1);
        
        uint16_t buffer_offset = page * DISPLAY_WIDTH;
        for (uint8_t col = 0; col < DISPLAY_WIDTH; col++) {
            Display_SendData(display_buffer[buffer_offset + col]);
        }
    }
    
    return true;
}

/**
 * @brief Write character to display
 * @param x: X coordinate
 * @param y: Y coordinate
 * @param ch: Character to write
 * @param large_font: true for large font, false for small font
 * @retval true if successful, false if failed
 */
bool Display_WriteChar(uint8_t x, uint8_t y, char ch, bool large_font)
{
    if (!display_info.initialized || ch < 32 || ch > 127) return false;
    
    uint8_t char_index = ch - 32;
    const uint8_t* font_data;
    uint8_t font_width, font_height;
    
    if (large_font) {
        font_data = font_large[char_index];
        font_width = FONT_LARGE_WIDTH;
        font_height = FONT_LARGE_HEIGHT;
    } else {
        font_data = font_small[char_index];
        font_width = FONT_SMALL_WIDTH;
        font_height = FONT_SMALL_HEIGHT;
    }
    
    // Draw character to buffer
    for (uint8_t fy = 0; fy < font_height; fy++) {
        for (uint8_t fx = 0; fx < font_width; fx++) {
            uint8_t byte = font_data[fy];
            if (byte & (0x80 >> fx)) {
                Display_SetPixel(x + fx, y + fy, true);
            }
        }
    }
    
    return true;
}

/**
 * @brief Write string to display
 * @param x: X coordinate
 * @param y: Y coordinate
 * @param str: String to write
 * @param large_font: true for large font, false for small font
 * @retval true if successful, false if failed
 */
bool Display_WriteString(uint8_t x, uint8_t y, const char* str, bool large_font)
{
    if (!display_info.initialized || !str) return false;
    
    uint8_t current_x = x;
    uint8_t font_width = large_font ? FONT_LARGE_WIDTH : FONT_SMALL_WIDTH;
    
    while (*str && current_x < DISPLAY_WIDTH - font_width) {
        Display_WriteChar(current_x, y, *str, large_font);
        current_x += font_width;
        str++;
    }
    
    return true;
}

/**
 * @brief Write string centered on display
 * @param y: Y coordinate
 * @param str: String to write
 * @param large_font: true for large font, false for small font
 * @retval true if successful, false if failed
 */
bool Display_WriteStringCentered(uint8_t y, const char* str, bool large_font)
{
    if (!display_info.initialized || !str) return false;
    
    uint8_t font_width = large_font ? FONT_LARGE_WIDTH : FONT_SMALL_WIDTH;
    uint8_t str_length = strlen(str);
    uint8_t total_width = str_length * font_width;
    uint8_t x = (DISPLAY_WIDTH - total_width) / 2;
    
    return Display_WriteString(x, y, str, large_font);
}

/**
 * @brief Start animation
 */
void Display_StartAnimation(void)
{
    animation_running = true;
}

/**
 * @brief Stop animation
 */
void Display_StopAnimation(void)
{
    animation_running = false;
}

/**
 * @brief Check if animation is running
 * @retval true if running, false otherwise
 */
bool Display_IsAnimating(void)
{
    return animation_running;
}

/**
 * @brief Set animation speed
 * @param delay_ms: Delay in milliseconds
 */
void Display_SetAnimationSpeed(uint16_t delay_ms)
{
    animation_delay = delay_ms;
}

/**
 * @brief Get display width
 * @retval Display width in pixels
 */
uint8_t Display_GetWidth(void)
{
    return DISPLAY_WIDTH;
}

/**
 * @brief Get display height
 * @retval Display height in pixels
 */
uint8_t Display_GetHeight(void)
{
    return DISPLAY_HEIGHT;
}

/**
 * @brief Get display pages
 * @retval Number of display pages
 */
uint8_t Display_GetPages(void)
{
    return DISPLAY_PAGES;
}

/**
 * @brief Delay function
 * @param ms: Milliseconds to delay
 */
void Display_Delay(uint32_t ms)
{
    uint32_t start = HAL_GetTick();
    while ((HAL_GetTick() - start) < ms) {
        // Wait
    }
}

/**
 * @brief Detect display type
 * @retval true if successful, false if failed
 */
static bool Display_DetectType(void)
{
    // Simple detection based on address
    if (display_info.address == DISPLAY_I2C_ADDR_3) {
        display_info.type = DISPLAY_TYPE_LCD;
    } else {
        display_info.type = DISPLAY_TYPE_OLED;
    }
    
    return true;
}

/**
 * @brief Update display buffer
 */
static void Display_UpdateBuffer(void)
{
    // This function can be used for advanced buffer management
    // Currently not implemented
}

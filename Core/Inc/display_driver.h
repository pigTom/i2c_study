#ifndef __DISPLAY_DRIVER_H
#define __DISPLAY_DRIVER_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <stdint.h>
#include <stdbool.h>

/* Exported defines ----------------------------------------------------------*/
// I2C Display addresses
#define DISPLAY_I2C_ADDR_1    0x3C    // Common OLED display address
#define DISPLAY_I2C_ADDR_2    0x3D    // Alternative OLED display address
#define DISPLAY_I2C_ADDR_3    0x27    // LCD display address

// Display dimensions
#define DISPLAY_WIDTH          128
#define DISPLAY_HEIGHT         64
#define DISPLAY_PAGES          8

// Display commands
#define DISPLAY_CMD_DISPLAY_OFF    0xAE
#define DISPLAY_CMD_DISPLAY_ON     0xAF
#define DISPLAY_CMD_SET_DISPLAY_CLOCK_DIV 0xD5
#define DISPLAY_CMD_SET_PRE_CHARGE_PERIOD 0xD9
#define DISPLAY_CMD_SET_VCOMH_DESELECT 0xDB
#define DISPLAY_CMD_SET_LOW_COLUMN 0x00
#define DISPLAY_CMD_SET_HIGH_COLUMN 0x10
#define DISPLAY_CMD_SET_START_LINE 0x40
#define DISPLAY_CMD_MEMORY_MODE   0x20
#define DISPLAY_CMD_COLUMN_ADDR   0x21
#define DISPLAY_CMD_PAGE_ADDR     0x22
#define DISPLAY_CMD_COM_SCAN_INC  0xC0
#define DISPLAY_CMD_COM_SCAN_DEC  0xC8
#define DISPLAY_CMD_SEG_REMAP     0xA0
#define DISPLAY_CMD_CHARGE_PUMP   0x8D
#define DISPLAY_CMD_EXTERNAL_VCC  0x01
#define DISPLAY_CMD_SWITCH_CAP_VCC 0x02

// Animation timing
#define ANIMATION_DELAY_MS    500
#define SCROLL_DELAY_MS       100
#define TEXT_DELAY_MS         2000

// Font sizes
#define FONT_SMALL_WIDTH      6
#define FONT_SMALL_HEIGHT     8
#define FONT_LARGE_WIDTH      8
#define FONT_LARGE_HEIGHT     16

/* Exported types ------------------------------------------------------------*/
typedef enum {
    DISPLAY_TYPE_OLED = 0,
    DISPLAY_TYPE_LCD,
    DISPLAY_TYPE_UNKNOWN
} Display_Type_t;

typedef struct {
    uint8_t address;
    Display_Type_t type;
    bool initialized;
    uint8_t contrast;
    bool inverted;
} Display_Info_t;

/* Exported variables --------------------------------------------------------*/
extern Display_Info_t display_info;

/* Exported functions prototypes ---------------------------------------------*/
// Core display functions
bool Display_Init(void);
bool Display_Deinit(void);
bool Display_IsReady(void);
void Display_SetContrast(uint8_t contrast);
void Display_SetInverted(bool inverted);

// Command and data functions
bool Display_SendCommand(uint8_t command);
bool Display_SendData(uint8_t data);
bool Display_SendCommandSequence(const uint8_t* commands, uint16_t length);
bool Display_SendDataSequence(const uint8_t* data, uint16_t length);

// Display control functions
bool Display_Clear(void);
bool Display_Fill(uint8_t pattern);
bool Display_SetPixel(uint8_t x, uint8_t y, bool on);
bool Display_Update(void);

// Text functions
bool Display_WriteChar(uint8_t x, uint8_t y, char ch, bool large_font);
bool Display_WriteString(uint8_t x, uint8_t y, const char* str, bool large_font);
bool Display_WriteStringCentered(uint8_t y, const char* str, bool large_font);
bool Display_WriteStringScrolling(const char* str, bool large_font);

// Graphics functions
bool Display_DrawLine(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2);
bool Display_DrawRectangle(uint8_t x, uint8_t y, uint8_t width, uint8_t height, bool filled);
bool Display_DrawCircle(uint8_t x, uint8_t y, uint8_t radius, bool filled);
bool Display_DrawBitmap(uint8_t x, uint8_t y, const uint8_t* bitmap, uint8_t width, uint8_t height);

// Animation functions
void Display_StartAnimation(void);
void Display_StopAnimation(void);
bool Display_IsAnimating(void);
void Display_SetAnimationSpeed(uint16_t delay_ms);

// Utility functions
uint8_t Display_GetWidth(void);
uint8_t Display_GetHeight(void);
uint8_t Display_GetPages(void);
void Display_Delay(uint32_t ms);

// Special effects
bool Display_ScrollLeft(uint8_t lines);
bool Display_ScrollRight(uint8_t lines);
bool Display_ScrollUp(uint8_t lines);
bool Display_ScrollDown(uint8_t lines);
void Display_FadeIn(void);
void Display_FadeOut(void);

#ifdef __cplusplus
}
#endif

#endif /* __DISPLAY_DRIVER_H */

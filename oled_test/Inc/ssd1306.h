#ifndef SSD1306_H
#define SSD1306_H

#include <stdint.h>
#include <stddef.h>
#include "ssd1306_fonts.h" // Assumes you have your fonts file

// Configuration from your old 'ssd1306_conf.h'
// You can move these to a _conf.h file if you prefer
#define SSD1306_I2C_ADDR        (0x78) // Or 0x7A
#define SSD1306_WIDTH           128
#define SSD1306_HEIGHT          64
#define SSD1306_BUFFER_SIZE     (SSD1306_WIDTH * SSD1306_HEIGHT / 8)

// Color enum for drawing
typedef enum {
    SSD1306_COLOR_BLACK = 0x00,
    SSD1306_COLOR_WHITE = 0x01
} SSD1306_COLOR;

/**
 * @brief Initializes the SSD1306 display
 * @return 0 on failure, 1 on success
 */
uint8_t ssd1306_Init(void);

/**
 * @brief Fills the entire local screen buffer with a color
 * @param color: SSD1306_COLOR_BLACK or SSD1306_COLOR_WHITE
 */
void ssd1306_Fill(SSD1306_COLOR color);

/**
 * @brief Clears the local screen buffer (fills with BLACK)
 */
void ssd1306_Clear(void);

/**
 * @brief Pushes the local buffer to the display RAM
 * Nothing will appear on screen until this is called.
 */
void ssd1306_UpdateScreen(void);

/**
 * @brief Sets the cursor position for text
 * @param x: X-coordinate
 * @param y: Y-coordinate
 */
void ssd1306_SetCursor(uint8_t x, uint8_t y);

/**
 * @brief Draws a single character to the local buffer
 * @param c: Character to draw
 * @param font: Font definition
 * @param color: Color of the character
 * @return The character written
 */
char ssd1306_WriteChar(char c, FontDef font, SSD1306_COLOR color);

/**
 * @brief Draws a string to the local buffer
 * @param str: String to draw
 * @param font: Font definition
 * @param color: Color of the string
 * @return The first character of the string
 */
char ssd1306_WriteString(char* str, FontDef font, SSD1306_COLOR color);

/**
 * @brief Draws a single pixel to the local buffer
 * @param x: X-coordinate
 * @param y: Y-coordinate
 * @param color: Color of the pixel
 */
void ssd1306_DrawPixel(uint8_t x, uint8_t y, SSD1306_COLOR color);

#endif // SSD1306_H

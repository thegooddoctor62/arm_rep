#ifndef SSD1306_FONTS_H
#define SSD1306_FONTS_H

#include <stdint.h> // For uint8_t, uint16_t

/**
 * @brief Font definition structure
 */
typedef struct {
    const uint8_t width;    // Character width in pixels
    uint8_t height;   // Character height in pixels
    const uint8_t* data;    // Pointer to font data (bitmap)
} FontDef;


// --- Font Declarations ---
// Add or remove fonts here as needed

/**
 * @brief 7x10 Font
 */
extern FontDef Font_7x10;

/**
 * @brief 11x18 Font
 */
extern FontDef Font_11x18;


#endif // SSD1306_FONTS_H

#ifndef SSD1306_CONF_H
#define SSD1306_CONF_H

// --- I2C Configuration ---

// This is the 8-bit write address.
// Common values are 0x78 (for 7-bit 0x3C) or 0x7A (for 7-bit 0x3D).
// Check your module's datasheet or silkscreen.
#define SSD1306_I2C_ADDR        (0x7A)

// --- Display Geometry ---

// Screen width in pixels
#define SSD1306_WIDTH           128

// Screen height in pixels (common values are 64 or 32)
#define SSD1306_HEIGHT          64

// --- Internal Buffer Size (Calculated) ---
// Do not change this
#define SSD1306_BUFFER_SIZE     (SSD1306_WIDTH * SSD1306_HEIGHT / 8)

#endif // SSD1306_CONF_H

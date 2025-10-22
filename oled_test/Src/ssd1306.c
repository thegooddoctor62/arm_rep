#include "ssd1306.h"
#include "i2c.h"  // Our bare-metal I2C functions
#include "bsp.h"  // For I2C_SR1_BTF_Pos

// --- Private Variables ---

// Screen buffer (128 * 64 / 8 = 1024 bytes)
static uint8_t SSD1306_Buffer[SSD1306_BUFFER_SIZE];

// Current cursor position
static struct {
    uint8_t X;
    uint8_t Y;
} SSD1306_Cursor;

// --- Private Functions ---

/**
 * @brief Sends a single command byte to the display
 */
static void ssd1306_WriteCommand(uint8_t command) {
    I2C1_Start();
    I2C1_Address(SSD1306_I2C_ADDR);
    I2C1_Write(0x00); // 0x00 = Control Byte for Command
    I2C1_Write(command);
    // Wait for Byte Transfer Finished
    while (!(*I2C1_SR1 & (1 << I2C_SR1_BTF_Pos)));
    I2C1_Stop();
}

/**
 * @brief Sends a block of data to the display RAM
 */
static void ssd1306_WriteData(uint8_t* data, size_t size) {
    I2C1_Start();
    I2C1_Address(SSD1306_I2C_ADDR);
    I2C1_Write(0x40); // 0x40 = Control Byte for Data

    for (size_t i = 0; i < size; i++) {
        I2C1_Write(data[i]);
    }

    // Wait for Byte Transfer Finished
    while (!(*I2C1_SR1 & (1 << I2C_SR1_BTF_Pos)));
    I2C1_Stop();
}

// --- Public Functions ---

uint8_t ssd1306_Init(void) {
    // A proper delay function is needed here.
    // We'll use a rough blocking loop for now.
    for (volatile uint32_t i = 0; i < 1000000; i++); // ~100ms delay

    // Standard 128x64 Init Sequence
    ssd1306_WriteCommand(0xAE); // Display OFF
    ssd1306_WriteCommand(0x20); // Set Memory Addressing Mode
    ssd1306_WriteCommand(0x10); // 00=Horizontal, 01=Vertical, 10=Page, 11=Invalid
    ssd1306_WriteCommand(0xB0); // Set Page Start Address (0)
    ssd1306_WriteCommand(0xC8); // Set COM Output Scan Direction (re-mapped)
    ssd1306_WriteCommand(0x00); // Set low column address
    ssd1306_WriteCommand(0x10); // Set high column address
    ssd1306_WriteCommand(0x40); // Set start line address (0)
    ssd1306_WriteCommand(0x81); // Set contrast control
    ssd1306_WriteCommand(0xFF); // Max contrast
    ssd1306_WriteCommand(0xA1); // Set segment re-map (col 127 -> SEG0)
    ssd1306_WriteCommand(0xA6); // Normal display (not inverted)
    ssd1306_WriteCommand(0xA8); // Set multiplex ratio
    ssd1306_WriteCommand(0x3F); // 1/64 duty
    ssd1306_WriteCommand(0xA4); // Output follows RAM content
    ssd1306_WriteCommand(0xD3); // Set display offset
    ssd1306_WriteCommand(0x00); // No offset
    ssd1306_WriteCommand(0xD5); // Set display clock ratio
    ssd1306_WriteCommand(0xF0); // High freq
    ssd1306_WriteCommand(0xD9); // Set pre-charge period
    ssd1306_WriteCommand(0x22);
    ssd1306_WriteCommand(0xDA); // Set COM pins config
    ssd1306_WriteCommand(0x12);
    ssd1306_WriteCommand(0xDB); // Set VCOMH deselect level
    ssd1306_WriteCommand(0x20); // 0.77x Vcc
    ssd1306_WriteCommand(0x8D); // Charge Pump setting
    ssd1306_WriteCommand(0x14); // Enable charge pump
    ssd1306_WriteCommand(0xAF); // Display ON

    ssd1306_Clear();
    ssd1306_UpdateScreen();

    SSD1306_Cursor.X = 0;
    SSD1306_Cursor.Y = 0;

    return 1;
}

void ssd1306_Fill(SSD1306_COLOR color) {
    uint8_t fill_val = (color == SSD1306_COLOR_BLACK) ? 0x00 : 0xFF;
    for (uint16_t i = 0; i < SSD1306_BUFFER_SIZE; i++) {
        SSD1306_Buffer[i] = fill_val;
    }
}

void ssd1306_Clear(void) {
    ssd1306_Fill(SSD1306_COLOR_BLACK);
}

void ssd1306_UpdateScreen(void) {
    // Set column and page addressing
    ssd1306_WriteCommand(0x21); // Set Column Address
    ssd1306_WriteCommand(0);    // Start 0
    ssd1306_WriteCommand(SSD1306_WIDTH - 1); // End 127

    ssd1306_WriteCommand(0x22); // Set Page Address
    ssd1306_WriteCommand(0);    // Start 0
    ssd1306_WriteCommand(7);    // End 7 (for 64 bits / 8 pages)

    // Send the entire 1KB buffer
    ssd1306_WriteData(SSD1306_Buffer, SSD1306_BUFFER_SIZE);
}

void ssd1306_DrawPixel(uint8_t x, uint8_t y, SSD1306_COLOR color) {
    if (x >= SSD1306_WIDTH || y >= SSD1306_HEIGHT) {
        return; // Out of bounds
    }

    // Find byte in buffer and bit in byte
    uint16_t byte_index = x + (y / 8) * SSD1306_WIDTH;
    uint8_t  bit_index  = y % 8;

    if (color == SSD1306_COLOR_WHITE) {
        SSD1306_Buffer[byte_index] |= (1 << bit_index);
    } else {
        SSD1306_Buffer[byte_index] &= ~(1 << bit_index);
    }
}

void ssd1306_SetCursor(uint8_t x, uint8_t y) {
    SSD1306_Cursor.X = x;
    SSD1306_Cursor.Y = y;
}

char ssd1306_WriteChar(char c, FontDef font, SSD1306_COLOR color) {
    if (c < 32 || c > 126) {
        c = ' '; // Default to space for non-printable chars
    }

    // Check if char will fit
    if (SSD1306_Cursor.X + font.width > SSD1306_WIDTH) {
        // Wrap to next line
        SSD1306_Cursor.X = 0;
        SSD1306_Cursor.Y += font.height;

        if (SSD1306_Cursor.Y + font.height > SSD1306_HEIGHT) {
            return c; // Screen is full
        }
    }

    // Get font data for this character
    const uint8_t* font_data = &font.data[(c - 32) * font.width];

    // Draw the character
    for (uint8_t w = 0; w < font.width; w++) {
        for (uint8_t h = 0; h < font.height; h++) {
            if ((font_data[w] >> h) & 1) {
                ssd1306_DrawPixel(SSD1306_Cursor.X + w, SSD1306_Cursor.Y + h, color);
            } else {
                ssd1306_DrawPixel(SSD1306_Cursor.X + w, SSD1306_Cursor.Y + h, !color);
            }
        }
    }

    // Advance cursor
    SSD1306_Cursor.X += font.width;

    return c;
}

char ssd1306_WriteString(char* str, FontDef font, SSD1306_COLOR color) {
    while (*str) {
        if (ssd1306_WriteChar(*str, font, color) != *str) {
            // Char failed to write (screen full)
            return *str;
        }
        str++;
    }
    return *str;
}

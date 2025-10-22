#include "i2c.h"         // Our I2C driver
#include "ssd1306.h"     // Our complex OLED driver
#include "ssd1306_fonts.h" // The fonts for our driver

int main(void) {

    // 1. Initialize our bare-metal I2C driver
	// CORRECT
	I2C1_Init();

    // 2. Initialize the OLED display
    //    The complex library is void, it doesn't return 1
    ssd1306_Init();

    // 3. Clear the screen
    //    The color is 'Black' (capital B)
    ssd1306_Fill(SSD1306_COLOR_BLACK);
    // CORRECT

    // 4. Draw text
    ssd1306_SetCursor(0, 0);
    //    Function is 'ssd1306_WriteString' (capital S)
    //    Color is 'White' (capital W)
    ssd1306_WriteString("Hello,", Font_7x10,  SSD1306_COLOR_WHITE);

    ssd1306_SetCursor(0, 12);
    ssd1306_WriteString("Nira!", Font_7x10,  SSD1306_COLOR_WHITE);

    // 5. Send the buffer to the display
    ssd1306_UpdateScreen();

    while (1) {
        // Main loop
    }
}

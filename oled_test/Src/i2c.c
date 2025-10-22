#include "i2c.h"
#include "bsp.h" // Our new register definitions

void I2C1_Init(void) {
    // 1. Enable Clocks
    *RCC_AHB1ENR |= (1 << RCC_AHB1ENR_GPIOBEN_Pos); // Enable GPIOB
    *RCC_APB1ENR |= (1 << RCC_APB1ENR_I2C1EN_Pos);  // Enable I2C1

    // 2. Configure GPIO Pins (PB8, PB9)
    // Mode: 10 = Alternate Function
    *GPIOB_MODER &= ~((3 << (8 * 2)) | (3 << (9 * 2))); // Clear bits for PB8, PB9
    *GPIOB_MODER |=  ((2 << (8 * 2)) | (2 << (9 * 2))); // Set 10 for PB8, PB9

    // Type: 1 = Open-Drain
    *GPIOB_OTYPER |= ((1 << 8) | (1 << 9));

    // Speed: 10 = High Speed
    *GPIOB_OSPEEDR |= ((2 << (8 * 2)) | (2 << (9 * 2)));

    // Pull-up: 01 = Pull-up
    *GPIOB_PUPDR &= ~((3 << (8 * 2)) | (3 << (9 * 2))); // Clear
    *GPIOB_PUPDR |=  ((1 << (8 * 2)) | (1 << (9 * 2))); // Set 01

    // Alternate Function: AF4 (0100)
    *GPIOB_AFRH &= ~((0xF << (0 * 4)) | (0xF << (1 * 4))); // Clear AF bits for PB8, PB9
    *GPIOB_AFRH |=  ((4 << (0 * 4)) | (4 << (1 * 4))); // Set AF4 (0100)

    // 3. Configure I2C1 Peripheral (Assuming 16MHz HSI)
    *I2C1_CR1 |= (1 << I2C_CR1_SWRST_Pos);   // Put peripheral in reset
    *I2C1_CR1 &= ~(1 << I2C_CR1_SWRST_Pos);  // Take out of reset

    *I2C1_CR2 &= ~(0x3F << I2C_CR2_FREQ_Pos); // Clear FREQ[5:0]
    *I2C1_CR2 |= (16 << I2C_CR2_FREQ_Pos);    // Set to 16 (for 16MHz)

    *I2C1_CCR = 80;  // 80 for 100kHz @ 16MHz
    *I2C1_TRISE = 17; // 17 for 100kHz @ 16MHz

    // 4. Enable the I2C1 peripheral
    *I2C1_CR1 |= (1 << I2C_CR1_PE_Pos);
}

void I2C1_Start(void) {
    *I2C1_CR1 |= (1 << I2C_CR1_START_Pos);
    while (!(*I2C1_SR1 & (1 << I2C_SR1_SB_Pos))); // Wait for Start Bit flag
}

void I2C1_Stop(void) {
    *I2C1_CR1 |= (1 << I2C_CR1_STOP_Pos);
    while (*I2C1_SR2 & (1 << I2C_SR2_MSL_Pos)); // Wait until bus is no longer Master
}

void I2C1_Address(uint8_t address) {
    *I2C1_DR = address; // Send address
    while (!(*I2C1_SR1 & (1 << I2C_SR1_ADDR_Pos))); // Wait for Address flag
    // Clear ADDR flag by reading SR1 then SR2
    (void)*I2C1_SR1;
    (void)*I2C1_SR2;
}

void I2C1_Write(uint8_t data) {
    while (!(*I2C1_SR1 & (1 << I2C_SR1_TXE_Pos))); // Wait for Tx buffer empty
    *I2C1_DR = data;
}

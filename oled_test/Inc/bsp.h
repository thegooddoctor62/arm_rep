#ifndef BSP_H_
#define BSP_H_

#include <stdint.h> // We need this for uint32_t, etc.

// --- Register Addresses (from RM0368) ---
// RCC (Reset and Clock Control)
#define RCC_BASE        0x40023800
#define RCC_AHB1ENR     ((volatile uint32_t *)(RCC_BASE + 0x30))
#define RCC_APB1ENR     ((volatile uint32_t *)(RCC_BASE + 0x40))

// GPIOB (General-Purpose I/O)
#define GPIOB_BASE      0x40020400
#define GPIOB_MODER     ((volatile uint32_t *)(GPIOB_BASE + 0x00))
#define GPIOB_OTYPER    ((volatile uint32_t *)(GPIOB_BASE + 0x04))
#define GPIOB_OSPEEDR   ((volatile uint32_t *)(GPIOB_BASE + 0x08))
#define GPIOB_PUPDR     ((volatile uint32_t *)(GPIOB_BASE + 0x0C))
#define GPIOB_AFRH      ((volatile uint32_t *)(GPIOB_BASE + 0x24)) // AFR[1] for pins 8-15

// I2C1 (Inter-Integrated Circuit)
#define I2C1_BASE       0x40005400
#define I2C1_CR1        ((volatile uint32_t *)(I2C1_BASE + 0x00))
#define I2C1_CR2        ((volatile uint32_t *)(I2C1_BASE + 0x04))
#define I2C1_DR         ((volatile uint32_t *)(I2C1_BASE + 0x10))
#define I2C1_SR1        ((volatile uint32_t *)(I2C1_BASE + 0x14))
#define I2C1_SR2        ((volatile uint32_t *)(I2C1_BASE + 0x18))
#define I2C1_CCR        ((volatile uint32_t *)(I2C1_BASE + 0x1C))
#define I2C1_TRISE      ((volatile uint32_t *)(I2C1_BASE + 0x20))

// --- Bit Positions ---
// RCC
#define RCC_AHB1ENR_GPIOBEN_Pos (1)
#define RCC_APB1ENR_I2C1EN_Pos  (21)
// I2C
#define I2C_CR1_PE_Pos      (0)
#define I2C_CR1_START_Pos   (8)
#define I2C_CR1_STOP_Pos    (9)
#define I2C_CR1_SWRST_Pos   (15)
#define I2C_CR2_FREQ_Pos    (0)
#define I2C_SR1_SB_Pos      (0)
#define I2C_SR1_ADDR_Pos    (1)
#define I2C_SR1_BTF_Pos     (2)
#define I2C_SR1_TXE_Pos     (7)
#define I2C_SR2_MSL_Pos     (0)

#endif // BSP_H_

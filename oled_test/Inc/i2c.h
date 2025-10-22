#ifndef I2C_H_
#define I2C_H_

#include <stdint.h> // Include this for uint8_t

void I2C1_Init(void);
void I2C1_Start(void);
void I2C1_Stop(void);
void I2C1_Address(uint8_t address);
void I2C1_Write(uint8_t data);

#endif // I2C_H_

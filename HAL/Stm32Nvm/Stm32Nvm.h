#ifndef __STM32_NVM_H__
#define __STM32_NVM_H__

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define NVM_SIZE_ALIGHMENT    8u
#define NVM_START_ADDRESS     0x08000000
#define NVM_STOP_ADDRESS      0x0801FFFF

bool stm32NvmInit(void);
bool stm32NvmRead(uint32_t address, uint8_t *buff, size_t *buffSize);
bool stm32NvmWrite(uint32_t address, uint8_t *buff, size_t buffSize);
bool stm32NvmErase(uint32_t address);

/**
 * @brief Fill terminated string with information about last errorflash operation
 */
uint8_t *stm32NvmGetLogItem(void);

#endif
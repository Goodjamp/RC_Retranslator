#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "stm32g4xx_ll_system.h"
#include "stm32g4xx.h"

#include "Stm32Nvm.h"

/*
 * Read - 64 byte per read cycle
 * Page size of 2 Kbytes
 *
 * To correctly read data from flash memory, the number of wait states (LATENCY) must be
 * correctly programmed in the Flash access control register (FLASH_ACR) according to the
 * frequency of the CPU clock (HCLK) and the internal voltage range of the device VCORE.
 *
 * The Flash erase and programming is only possible in the voltage scaling range 1. The
 * VOS[1:0] bits in the PWR_CR1 must be programmed to 01b.                                       !!!!!!!!
 *

 *
 * The FLASH_CR register cannot be written when the BSY bit in the Flash status register
 * (FLASH_SR) is set. Any attempt to write to it with the BSY bit set causes the AHB bus to
 * stall until the BSY bit is cleared
 */

#define FLASH_KEY1                          0x45670123U
#define FLASH_KEY2                          0xCDEF89ABU
#define STM32_NVM_TEST_BIT(ADDR, BIT_OFFS)    (*((volatile uint32_t *)ADDR) & (1u << (BIT_OFFS)))
#define STM32_NVM_ERR_MASK                    (FLASH_SR_OPTVERR | FLASH_SR_RDERR    \
                                             | FLASH_SR_FASTERR | FLASH_SR_MISERR \
                                             | FLASH_SR_PGSERR | FLASH_SR_SIZERR  \
                                             | FLASH_SR_PGAERR | FLASH_SR_WRPERR  \
                                             | FLASH_SR_PROGERR | FLASH_SR_OPERR)
#define FLASH_PAGE_CNT                      63U
#define PAGE_SIZE                           2048u
#define FLASH_START_ADDRESS                 0x08000000
#define NVM_FLASH_MEM_ALIGMENT              8U

__attribute__((optimize("O0")))
static bool stm32NvmWaiteClearBit(uint32_t addr, uint32_t bitOffset, uint32_t wait_cnt)
{
    while(wait_cnt-- && STM32_NVM_TEST_BIT(addr, bitOffset)) {}
    return STM32_NVM_TEST_BIT(addr, bitOffset);
}

/**
 *@brief enable access to the FLASH_CR register (clear LOCK bit)
 */
static void stm32NvmUnlockFlash(void)
{
/*
 * The following sequence is used to unlock this register:
 * 1. Write KEY1 = 0x45670123 in the Flash key register (FLASH_KEYR)
 * 2. Write KEY2 = 0xCDEF89AB in the FLASH_KEYR register.
 * Any wrong sequence locks up the FLASH_CR register until the next
 */
    FLASH->KEYR = FLASH_KEY1;
    FLASH->KEYR = FLASH_KEY2;
}

/**
 * @brief Waits up to a predefined time for the FLASH BUSY flag to clear.
 *
 * The function polls the FLASH BUSY flag and returns immediately if the flag
 * is cleared before the timeout expires. If the BUSY flag remains set for the
 * entire wait period, the function returns after the timeout.
 *
 * @param waitCnt  Timeout period (number of polling iterations or time units)
 * @return true - FLASH is still BUSY after the timeout, false - FLASH BUSY flag cleared before timeout
 */
static bool stm32NvmWaitBusy(uint32_t waiteCnt)
{
    return stm32NvmWaiteClearBit((uint32_t)&FLASH->SR, FLASH_SR_BSY, waiteCnt);
}

static bool stm32NvmLockFlash(void)
{
#define UNLOCK_BUSY_WAITE_CNT    200
    if (stm32NvmWaitBusy(UNLOCK_BUSY_WAITE_CNT)) {
        return false;
    }
    FLASH->CR |= FLASH_CR_LOCK;
    return true;
}

bool stm32NvmInit(void)
{
    return true;
}

static void stm32NvmClearAllErr(void)
{
    if (FLASH->SR & FLASH_SR_OPTVERR) {
        FLASH->SR = FLASH_SR_OPTVERR;
    }
    if (FLASH->SR & FLASH_SR_RDERR) {
        FLASH->SR = FLASH_SR_RDERR;
    }
    if (FLASH->SR & FLASH_SR_FASTERR) {
        FLASH->SR = FLASH_SR_FASTERR;
    }
    if (FLASH->SR & FLASH_SR_MISERR) {
        FLASH->SR = FLASH_SR_MISERR;
    }
    if (FLASH->SR & FLASH_SR_PGSERR) {
        FLASH->SR = FLASH_SR_PGSERR;
    }
    if (FLASH->SR & FLASH_SR_SIZERR) {
        FLASH->SR = FLASH_SR_SIZERR;
    }
    if (FLASH->SR & FLASH_SR_PGAERR) {
        FLASH->SR = FLASH_SR_PGAERR;
    }
    if (FLASH->SR & FLASH_SR_WRPERR) {
        FLASH->SR = FLASH_SR_WRPERR;
    }
    if (FLASH->SR & FLASH_SR_PROGERR) {
        FLASH->SR = FLASH_SR_PROGERR;
    }
    if (FLASH->SR & FLASH_SR_OPERR) {
        FLASH->SR = FLASH_SR_OPERR;
    }
}

static bool stm32NvmIsErrSet(void)
{
    return FLASH->SR &= STM32_NVM_ERR_MASK;
}

bool stm32NvmErase(uint32_t address)
{
#define ERACE_BUSY_WAITE_CNT    10000
    if (address < NVM_START_ADDRESS) {
        return false;
    }
    if (address > NVM_STOP_ADDRESS) {
        return false;
    }

    if (address < FLASH_START_ADDRESS) {
        return false;
    }
    address -= FLASH_START_ADDRESS;
    if (address % PAGE_SIZE) {
        return false;
    }
    uint32_t page = address / PAGE_SIZE;
    if (page > FLASH_PAGE_CNT) {
        return false;
    }
    /*
     * Waite to complete previouse flash operation
     */
    stm32NvmUnlockFlash();
    if (stm32NvmWaitBusy(ERACE_BUSY_WAITE_CNT)) {
        return false;
    }
    stm32NvmClearAllErr();
    if (stm32NvmIsErrSet()) {
        return false;
    }
    FLASH->CR |= FLASH_CR_PER;
    FLASH->CR &= ~FLASH_CR_PNB;
    FLASH->CR |= page << FLASH_CR_PNB_Pos;
    FLASH->CR |= FLASH_CR_STRT;
    /*
     * Waite to complete erasing
     */
    if (stm32NvmWaitBusy(ERACE_BUSY_WAITE_CNT)) {
        return false;
    }
    /*
     * The step below (clear *Page erase* bit) is not pointed on the
     * original documentation. 
     */
    FLASH->CR &= ~FLASH_CR_PER;

    return stm32NvmLockFlash();
}

bool stm32NvmWrite(uint32_t address, uint8_t *buff, size_t buffSize)
{
    /*
     * According to documentation:
     * - the write memory address nust be alighment to 8 bytes
     * - the data write chung size must be 8 bytes
     */
    if (buffSize % NVM_FLASH_MEM_ALIGMENT) {
        return false;
    }
    if (address % NVM_FLASH_MEM_ALIGMENT) {
        return false;
    }
    if (address < NVM_START_ADDRESS){
        return false;
    }
    if ((address + buffSize) > NVM_STOP_ADDRESS) {
        return false;
    }
    stm32NvmUnlockFlash();
    /*
     * Waite to complete previouse flash operation
     */
    if (stm32NvmWaitBusy(ERACE_BUSY_WAITE_CNT)) {
        return false;
    }
    stm32NvmClearAllErr();
    if (stm32NvmIsErrSet()) {
        return false;
    }
    FLASH->CR |= FLASH_CR_PG;
    uint64_t wrBuff;
    while(buffSize) {
        memcpy(&wrBuff, buff, sizeof(wrBuff));
        *((volatile uint64_t *)address) = wrBuff;
        /*
         * Waite to complete writing
         */
        if (stm32NvmWaitBusy(ERACE_BUSY_WAITE_CNT)) {
            break;
        }
        if (stm32NvmIsErrSet()) {
            FLASH->CR &= ~FLASH_CR_PG;
            stm32NvmLockFlash();
            return false;
        }
        buffSize -= sizeof(wrBuff);
        buff += sizeof(wrBuff);
        address += sizeof(wrBuff);

        FLASH->SR = FLASH_SR_EOP;
    }
    FLASH->CR &= ~FLASH_CR_PG;
    if (buffSize != 0) {
        stm32NvmLockFlash();
        return false;
    }
    return stm32NvmLockFlash();
}

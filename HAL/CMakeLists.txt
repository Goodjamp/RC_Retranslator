add_library(Hal STATIC)

target_compile_definitions(Hal 
    PUBLIC 
        USE_FULL_LL_DRIVER 
        HSE_VALUE=8000000
        HSE_STARTUP_TIMEOUT=100 
        LSE_STARTUP_TIMEOUT=5000 
        LSE_VALUE=32768 
        EXTERNAL_CLOCK_VALUE=12288000 
        HSI_VALUE=16000000 
        LSI_VALUE=32000 
        VDD_VALUE=3300 
        PREFETCH_ENABLE=0 
        INSTRUCTION_CACHE_ENABLE=1 
        DATA_CACHE_ENABLE=1 
        STM32G431xx
        $<$<CONFIG:Debug>:DEBUG>
)

target_sources(Hal
    PRIVATE
    STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_dma.c
    STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_gpio.c
    STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_pwr.c
    STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_rcc.c
    STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_spi.c
    STM32G4xx_HAL_Driver/Src/stm32g4xx_ll_utils.c
    startup_stm32g431xx.s
    CMSIS/Device/ST/STM32G4xx/Source/Templates/system_stm32g4xx.c
    Stm32Nvm/Stm32Nvm.c
)

target_include_directories(Hal
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/HAL
    ${CMAKE_CURRENT_SOURCE_DIR}/STM32G4xx_HAL_Driver/Src
    ${CMAKE_CURRENT_SOURCE_DIR}/STM32G4xx_HAL_Driver/Inc

    ${CMAKE_CURRENT_SOURCE_DIR}/CMSIS/Include
    ${CMAKE_CURRENT_SOURCE_DIR}/CMSIS/Device/ST/STM32G4xx/Include
    ${CMAKE_CURRENT_SOURCE_DIR}/Stm32Nvm
)
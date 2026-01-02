Project structure

Project
 |
 +--App
 |   |
 |   +---main.c
 |   |
 |   +---main.h
 |   |
 |   +---Version.h
 |
 +--Middleware
 |   |
 |   +---Display
 |   |    |
 |   |    +---Display.c
 |   |    |
 |   |    +---Display.h
 |   |
 |   +---Fs
 |   |    |
 |   |    +---Fs.c
 |   |    |
 |   |    +---Fs.h
 |   |
 |   +---Gui
 |   |    |
 |   |    +---Gui.c
 |   |    |
 |   |    +---Gui.h
 |   |
 |   |
 |   +---Rtos
 |       |
 |       +---RTOS src (FreeRTOS for today)
 |
 +--BSP
 |   |
 |   +---BspDebug
 |   |    |
 |   |    +---Debug.c
 |   |    |
 |   |    +---Debug.h
 |   |
 |   +---BspGpio
 |   |    |
 |   |    +---BspGpio.c
 |   |    |
 |   |    +---BspGpio.h
 |   |
 |   +---BspNvm
 |   |    |
 |   |    +---BspNvm.c
 |   |    |
 |   |    +---BspNvm.h
 |   |
 |   +---BspServices
 |   |    |
 |   |    +---BspServices.c
 |   |    |
 |   |    +---BspServices.h
 |   |
 |   +---BspSpiDisplayIli9341
 |   |    |
 |   |    +---BspSpiDisplayIli9341.c
 |   |    |
 |   |    +---BspSpiDisplayIli9341.h
 |   |
 |   +---BSP.h  (General BSP definition like a ports, pins, tims and so on)
 |
 +---PortBsp   (Implement bridge between various Project levels, for example:
 |   |          - BspSpiDisplayIli9341 -> MiddlewareDisplay
 |   |          - MiddlewareDisplay -> Gui
 |   |          and so on )
 |   |
 |   +---BspGpio
 |
 +---HAL  (SDK and MCU specific code. The BSP layer is utilize files from HAL to implement BSP abstraction)
     |
     +---Stm32Nvm (Non volatile memory low level driver)
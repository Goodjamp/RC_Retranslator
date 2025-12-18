add_library(Bsp STATIC)

target_sources(Bsp
    PRIVATE
        BspServices/BspServices.c
        BspSpiDispIli9341/BspSpiDispIli9341.c
        BspSystemClock/BspSystemClock.c
        BspDebug/BspDebug.c
        BspGpio/BspGpio.c
)

target_include_directories(Bsp
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/BspServices
        ${CMAKE_CURRENT_SOURCE_DIR}/BspSpiDispIli9341
        ${CMAKE_CURRENT_SOURCE_DIR}/BspSystemClock
        ${CMAKE_CURRENT_SOURCE_DIR}/BspDebug
        ${CMAKE_CURRENT_SOURCE_DIR}/BspGpio
)

target_link_libraries(Bsp
    PRIVATE
		Hal
)
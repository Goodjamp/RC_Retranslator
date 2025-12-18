add_library(Rtos STATIC)

target_sources(Rtos
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/Source/croutine.c
        ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/Source/event_groups.c
        ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/Source/list.c
        ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/Source/queue.c
        ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/Source/stream_buffer.c
        ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/Source/tasks.c
        ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/Source/timers.c
        ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/Source/CMSIS_RTOS/cmsis_os.c
        ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/Source/portable/MemMang/heap_4.c
        ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/Source/portable/GCC/ARM_CM4F/port.c
)

target_include_directories(Rtos
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/Source/include
        ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/Source/CMSIS_RTOS
        ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/Source/portable/GCC/ARM_CM4F
)

target_link_libraries(Rtos
    PRIVATE
        Hal
)
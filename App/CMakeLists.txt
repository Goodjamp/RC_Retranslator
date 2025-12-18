add_library(App STATIC)

target_sources(App
    PRIVATE
        main.c
        ScreenMgr/ScreenMgr.c
        SupervisorTask/SupervisorTask.c
)

target_include_directories(App
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/ScreenMgr
        ${CMAKE_CURRENT_SOURCE_DIR}/SupervisorTask
)

target_link_libraries(App
    PUBLIC
        Display
        Fs
        Gui
        Rtos
        PortFs
        PortDisplay
        Bsp
        ImgSrc
        Hal
)
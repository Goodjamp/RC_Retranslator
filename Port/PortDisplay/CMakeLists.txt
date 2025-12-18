add_library(PortDisplay STATIC)

target_sources(PortDisplay
    PRIVATE
        PortDisplay.c
)

target_include_directories(PortDisplay
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(PortDisplay
    PUBLIC
        Display
        Bsp
        Gui
)

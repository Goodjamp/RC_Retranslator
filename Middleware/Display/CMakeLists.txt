add_library(Display STATIC)

target_sources(Display
    PRIVATE
        Display.c
)

target_include_directories(Display
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)
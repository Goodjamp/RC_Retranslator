add_library(PortFs STATIC)

target_sources(PortFs
    PRIVATE
        PortFs.c
)

target_include_directories(PortFs
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(PortFs
    PUBLIC
        Bsp
)

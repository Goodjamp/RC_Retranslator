add_library(ImgSrc STATIC)

target_sources(ImgSrc
    PRIVATE
        ZsyIcon.c
)

target_include_directories(ImgSrc
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(ImgSrc
    PRIVATE
        Gui
)
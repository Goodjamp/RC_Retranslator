add_library(Gui STATIC)

target_sources(Gui
    PRIVATE
        Gui.c
        Font/Font.c
    #    ${CMAKE_CURRENT_SOURCE_DIR/Font16.c
    #    ${CMAKE_CURRENT_SOURCE_DIR}/Font/Font20.c
    #    ${CMAKE_CURRENT_SOURCE_DIR}/Font/Font24_Compress.c
        Font/Font24_mono_1251_Compress.c
)

target_include_directories(Gui
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/Font
)
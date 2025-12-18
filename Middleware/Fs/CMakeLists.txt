add_library(Fs STATIC)

target_sources(Fs
    PRIVATE
        Fs.c
)

target_include_directories(Fs
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)
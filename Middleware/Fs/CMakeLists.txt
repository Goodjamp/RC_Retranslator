add_library(Fs STATIC)

target_sources(Fs
    PRIVATE
        Fs.c
        FsCrc.c
)

target_compile_definitions(Fs
    PRIVATE
    FS_STORAGE_SIZE=2048
)

target_include_directories(Fs
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)
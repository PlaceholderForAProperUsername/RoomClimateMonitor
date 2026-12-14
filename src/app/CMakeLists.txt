set(TARGET "App")

add_library(${TARGET} INTERFACE)

target_sources(${TARGET} PRIVATE
        app.tpp
)

target_include_directories(${TARGET} INTERFACE include)

target_link_libraries(${TARGET} INTERFACE Graphics ST7789 Status)

add_subdirectory(src)
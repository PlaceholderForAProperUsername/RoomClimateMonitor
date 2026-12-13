set(TARGET "App")

add_library(${TARGET} STATIC)

target_sources(${TARGET} PRIVATE
    app.cpp
)

target_include_directories(${TARGET} PUBLIC include)

target_link_libraries(${TARGET} PRIVATE Graphics ST7789 Status)

add_subdirectory(src)
set(TARGET "Graphics")

add_library(${TARGET} OBJECT)

target_sources(${TARGET} PUBLIC
    graphics.cpp
)

target_include_directories(${TARGET} PUBLIC include)

target_link_libraries(${TARGET} PRIVATE ST7789)
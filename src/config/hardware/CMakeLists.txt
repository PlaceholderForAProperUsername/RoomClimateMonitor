set(TARGET "Config_Hardware")

add_library(${TARGET} OBJECT)

target_sources(${TARGET} PRIVATE config_hardware.cpp)

target_include_directories(${TARGET} PUBLIC include)

target_link_libraries(${TARGET} PRIVATE RP2040_Hardware RP2040_System Status)
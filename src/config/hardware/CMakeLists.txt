set(TARGET "Config_Hardware")

add_library(${TARGET} OBJECT)

target_sources(${TARGET} PRIVATE hardware.cpp)

target_include_directories(${TARGET} PUBLIC include)

target_link_libraries(${TARGET} PRIVATE Config_Peripherals RP2040_Hardware RP2040_System Status)

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(${TARGET} PRIVATE DEBUG=1)
endif()
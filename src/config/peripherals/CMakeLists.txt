set(TARGET "Config_Peripherals")

add_library(${TARGET} INTERFACE)

target_include_directories(${TARGET} INTERFACE include)

target_link_libraries(${TARGET} INTERFACE Peripherals RP2040_Hardware_I2C RP2040_Hardware_SPI)
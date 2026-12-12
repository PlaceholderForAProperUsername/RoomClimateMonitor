set(TARGET "Config")

add_library(${TARGET} STATIC)

target_sources(${TARGET} PRIVATE
    $<TARGET_OBJECTS:Config_Clocks>
    $<TARGET_OBJECTS:Config_Hardware>
)

target_link_libraries(${TARGET}
        PUBLIC Config_Clocks Config_Hardware Config_Peripherals
)

add_subdirectory(clocks)
add_subdirectory(hardware)
add_subdirectory(peripherals)


set(TARGET "RoomClimateMonitor")

add_executable(${TARGET})

target_sources(${TARGET} PRIVATE main.cpp)

target_link_libraries(${TARGET} PRIVATE App Config Peripherals RP2040)

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(${TARGET} PRIVATE DEBUG=1)
endif()

add_subdirectory(app)
add_subdirectory(config)
add_subdirectory(peripherals)
add_subdirectory(rp2040)
add_subdirectory(status)

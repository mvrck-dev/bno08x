zephyr_include_directories(include)

if(CONFIG_BNO08X)
    zephyr_library()

    # Expose the public headers
    zephyr_include_directories(include)
    
    # Internal headers for the library compilation
    zephyr_include_directories(lib/sh2)

    # Hillcrest SH-2 library sources
    zephyr_library_sources(
        lib/sh2/sh2.c
        lib/sh2/sh2_SensorValue.c
        lib/sh2/sh2_util.c
        lib/sh2/shtp.c
    )

    # Our Zephyr wrapper sources
    zephyr_library_sources(
        src/bno08x.c
        src/sh2_hal.c
    )
endif()

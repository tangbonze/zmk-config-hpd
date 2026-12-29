zephyr_include_directories(include)

if(CONFIG_KEEBNERD_TRACKBALL_MODE)
    target_sources(app PRIVATE src/keebnerd_trackball_mode.c)
endif()

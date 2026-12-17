idf_component_register(SRCS "main.c" "audio.S" INCLUDE_DIRS "../include"
    REQUIRES esp_driver_gpio esp_driver_i2s esp_driver_pcnt esp_timer)

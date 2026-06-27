idf_component_register(
    SRCS "main.c"
    INCLUDE_DIRS "."
    PRIV_REQUIRES
        wifi
        static_images
        nvs_flash
        esp_timer
)
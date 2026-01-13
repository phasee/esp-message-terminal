idf_component_register(SRCS "esp-message-terminal.c"
                    INCLUDE_DIRS "."
                    REQUIRES recorder
                    PRIV_REQUIRES esp_driver_gpio
                )

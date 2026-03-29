idf_component_register(SRCS "lora_sx1262.cpp"
                            "lora_send.cpp"
                            "lora_recv.cpp"
                    INCLUDE_DIRS "include"
                    REQUIRES "jgromes__radiolib" "driver" "esp_timer" "sensors")
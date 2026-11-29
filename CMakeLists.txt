cmake_minimum_required(VERSION 3.22)

set(MUSE_ESP32 "${CMAKE_CURRENT_LIST_DIR}/vendor/muse-gadget-sdk/esp32")
if(NOT EXISTS "${MUSE_ESP32}/cmake/project.cmake")
    message(FATAL_ERROR "Fetch the Muse SDK with git submodule update --init --recursive")
endif()

# ESP-IDF also loads sdkconfig.defaults.<target> beside the SDK defaults.
set(SDKCONFIG_DEFAULTS "${MUSE_ESP32}/sdkconfig.defaults;${CMAKE_CURRENT_LIST_DIR}/sdkconfig.clover")
set(PRODUCT_CONTROL_COMPONENT clover)
set(PRODUCT_CONTROL_EXTENSION_HEADER clover_commands.h)
set(PRODUCT_CONTROL_EXTENSION_IMPL clover_commands.inc)
include("${MUSE_ESP32}/cmake/project.cmake")
project(muse-gadget-clover)
include("${MUSE_ESP32}/cmake/validate_config.cmake")
include("${MUSE_ESP32}/cmake/esp_lvgl_adapter_fix.cmake")

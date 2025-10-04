
#
# Main component of TF Micro project 'micro_speech'.
#

idf_component_register(
    SRCS main.cc main_functions.cc constants.cc qat_lstm_model_32.cc
    PRIV_REQUIRES spi_flash esp_psram esp_timer
    REQUIRES esp-tflite-micro esp-nn
    INCLUDE_DIRS "")

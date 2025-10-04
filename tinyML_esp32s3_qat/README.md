
# Install environment 
Install package:
Follow the instructions of the [ESP-IDF get started guide](https://docs.espressif.com/projects/esp-idf/en/latest/get-started/index.html) to setup the toolchain and the ESP-IDF itself.

run file `. ./export.sh` in espidf folder 

# ESP32S3 quantization inference

After training successfully, the .cc will be generated (qat_lsmt_model_32.cc for example).
Copy and paste it to tinyML_esp32s3_qat/main, and then config file at /main/CMakeLists.txt with the same name

## Deploy to ESP32

`idf.py -p PORT flash monitor`

Use `Ctrl+]` to exit.

### Result

With 96 LSTM units, the model achieves the highest accuracy of ~93.55%, with an average inference time of 660 ms.
With 64 LSTM units, the inference time is reduced to 352 ms, while accuracy remains competitive at 92.40%.
With 32 LSTM units, the model achieves the fastest inference time of 120 ms, with an accuracy of 91.96%.


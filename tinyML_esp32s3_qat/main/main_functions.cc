/* Copyright 2020 The TensorFlow Authors. All Rights Reserved.

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
==============================================================================*/


#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/system_setup.h"
#include "tensorflow/lite/schema/schema_generated.h"
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "main_functions.h"
#include "constants.h"
#include "dummy_data.h"
#include "qat_lstm_model.h"  // File .cc đã chứa mảng model
#include "esp_psram.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_timer.h" 


// Globals, used for compatibility with Arduino-style sketches.
namespace {
const tflite::Model* model = nullptr;
tflite::MicroInterpreter* interpreter = nullptr;
TfLiteTensor* input = nullptr;
TfLiteTensor* output = nullptr;
int inference_count = 0;
constexpr int kTensorArenaSize = 3000*1024;
uint8_t* tensor_arena = nullptr;
//uint8_t tensor_arena[kTensorArenaSize];

}  // namespace

void setup() {
  if (esp_psram_is_initialized()) {
    MicroPrintf("PSRAM initialized and ready");
  } else {
    MicroPrintf("PSRAM not initialized");
  }
  ESP_LOGI("PSRAM", "Available PSRAM before allocation: %d bytes", heap_caps_get_free_size(MALLOC_CAP_SPIRAM));
  tensor_arena = (uint8_t*) heap_caps_calloc(1, kTensorArenaSize, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);

  if (tensor_arena == nullptr) {
    MicroPrintf("Failed to allocate tensor_arena in PSRAM");
    return;
  }
  // Lấy con trỏ tới model đã convert (từ model_lstm_qat_int8.h/.cc)
  model = tflite::GetModel(lstm_model_int8_tflite);
  if (model->version() != TFLITE_SCHEMA_VERSION) {
    MicroPrintf("Model version mismatch: got %d, expected %d",
                model->version(), TFLITE_SCHEMA_VERSION);
    return;
  }

  // Chọn toán tử LSTM và các toán tử cần thiết khác
 // Tăng kích thước để chứa đủ 16 ops (theo danh sách bạn cung cấp)
  static tflite::MicroMutableOpResolver<16> resolver;

  resolver.AddAdd();                      // ADD
  resolver.AddDequantize();              // DEQUANTIZE
  resolver.AddFill();                    // FILL
  resolver.AddFullyConnected();          // FULLY_CONNECTED
  resolver.AddLogistic();                // LOGISTIC (Sigmoid)
  resolver.AddMul();                     // MUL
  resolver.AddPack();                    // PACK
  resolver.AddQuantize();                // QUANTIZE
  resolver.AddShape();                   // SHAPE
  resolver.AddSoftmax();                 // SOFTMAX
  resolver.AddSplit();                   // SPLIT
  resolver.AddStridedSlice();            // STRIDED_SLICE
  resolver.AddTanh();                    // TANH
  resolver.AddTranspose();               // TRANSPOSE
  resolver.AddUnpack();                  // UNPACK


  // Khởi tạo interpreter
  static tflite::MicroInterpreter static_interpreter(
      model, resolver, tensor_arena, kTensorArenaSize);
  interpreter = &static_interpreter;

  // Phân bổ bộ nhớ cho tensor
  TfLiteStatus allocate_status = interpreter->AllocateTensors();
  if (allocate_status != kTfLiteOk) {
    MicroPrintf("AllocateTensors() failed");
    return;
  }

  // Lấy con trỏ đến input/output tensor
  input = interpreter->input(0);
  output = interpreter->output(0);

  MicroPrintf("LSTM model ready.");
}


// The name of this function is important for Arduino compatibility.
void loop() {
  // Gán dữ liệu test_sample[j] vào input
  int correct = 0;
for (int sample_id = 0; sample_id < TEST_SAMPLES; sample_id++) {
  int index = 0;
  for (int i = 0; i < 128; i++) {
    for (int j = 0; j < 9; j++) {
      float val = test_samples[sample_id][i][j];
      input->data.f[index++] = val;
    }
  }

  // Đo thời gian bắt đầu
  int64_t start_time = esp_timer_get_time();

  interpreter->Invoke();  // Gọi suy luận

  // Đo thời gian kết thúc
  int64_t end_time = esp_timer_get_time();
  int64_t inference_time = end_time - start_time;

  float* y_pred = output->data.f;
  int predicted_label = 0;
  float max_val = y_pred[0];
  for (int i = 1; i < NUM_CLASSES; i++) {
    if (y_pred[i] > max_val) {
      max_val = y_pred[i];
      predicted_label = i;
    }
  }

  if (predicted_label == test_labels[sample_id]) {
    correct++;
  }

  MicroPrintf("Sample %d: predicted=%d, actual=%d, inference_time=%lld us",
              sample_id, predicted_label, test_labels[sample_id], inference_time);
}


  float accuracy = (float)correct / TEST_SAMPLES;
  MicroPrintf("Accuracy: %.2f%%\n", accuracy * 100.0f);
  vTaskDelay(pdMS_TO_TICKS(500));

}

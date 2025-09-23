
# Quantization Aware Training 

This project explores the application of Quantization-Aware Training (QAT) for compressing an LSTM model to enable deployment on the ESP32-S3 microcontroller.

The study leverages the  [Human Activity Recognition dataset](https://archive.ics.uci.edu/dataset/240/human+activity+recognition+using+smartphones) to evaluate model performance and measure inference latency. Advanced techniques, including Hyperparameter Optimization and Quantization-Aware Training, were employed to enhance classification accuracy while optimizing the computational efficiency of each model layer.

Experimental results demonstra
# Quantization Aware Training 

This project explores the application of Quantization-Aware Training (QAT) for compressing an LSTM model to enable deployment on the ESP32-S3 microcontroller.

The study leverages the  [Human Activity Recognition dataset](https://archive.ics.uci.edu/dataset/240/human+activity+recognition+using+smartphones) to evaluate model performance and measure inference latency. Advanced techniques, including Hyperparameter Optimization and Quantization-Aware Training, were employed to enhance classification accuracy while optimizing the computational efficiency of each model layer.

Experimental results demonstrate that the baseline model achieved a maximum accuracy of 92% on the HAR dataset. After applying the proposed hybrid QAT approach, the quantized model preserved nearly the same performance, reaching an accuracy of 91.8%, while being optimized for microcontroller deployment.

### The implementation workflow is structured into two main stages: ##

#### 1. Model training and compression, detailed in the [LSTM_QAT](./LSTM_QAT.ipynb)

#### 2. Deployment and inference on the ESP32-S3, evaluated on 300 test samples, as documented in the [tinyML_esp32s3](./tinyML_esp32s3) directory.
te that the baseline model achieved a maximum accuracy of 92% on the HAR dataset. After applying the proposed hybrid QAT approach, the quantized model preserved nearly the same performance, reaching an accuracy of 91.8%, while being optimized for microcontroller deployment.

### The implementation workflow is structured into two main stages: ##

#### 1. Model training and compression, detailed in the [LSTM_QAT](./LSTM_QAT.ipynb)

#### 2. Deployment and inference on the ESP32-S3, evaluated on 300 test samples, as documented in the [tinyML_esp32s3](./tinyML_esp32s3) directory.

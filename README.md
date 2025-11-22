# Full Stack SmartSpectra Vitals Application

This project consists of two services:
1.  **C++ Microservice (Port 8080)**: Uses SmartSpectra SDK to capture video and estimate vitals.
2.  **Python Flask App (Port 5000)**: Provides a REST API to control the C++ service and retrieve data.

## Prerequisites
- Ubuntu 22.04 LTS
- SmartSpectra SDK (`libsmartspectra-dev`)
- OpenCV (`libopencv-dev`)
- CMake 3.27+
- Python 3.8+
- `nlohmann-json3-dev`

## 1. Build & Run C++ Microservice

1.  Navigate to the service directory:
    ```bash
    cd smartspectra-service
    ```
2.  Build:
    ```bash
    mkdir build && cd build
    cmake ..
    make
    ```
3.  Run:
    ```bash
    ./vitals_service
    ```
    *The service will start on port 8080.*

## 2. Setup & Run Flask App

1.  Navigate to the app directory:
    ```bash
    cd flask-vitals-app
    ```
2.  Install dependencies:
    ```bash
    pip install -r requirements.txt
    ```
3.  Configure API Key:
    Edit `.env` and add your SmartSpectra API Key:
    ```
    SMARTSPECTRA_API_KEY=your_actual_key_here
    ```
4.  Run:
    ```bash
    python app.py
    ```
    *The app will start on port 5000.*

## API Usage

You can interact with the Flask app (Port 5000) from your frontend or via curl:

-   **Start Measurement**:
    ```bash
    curl -X POST http://localhost:5000/api/vitals/start
    ```

-   **Get Current Vitals**:
    ```bash
    curl http://localhost:5000/api/vitals/current
    ```
    *Response: `{"pulse": 72.5, "breathing": 16.2}`*

-   **Stop Measurement**:
    ```bash
    curl -X POST http://localhost:5000/api/vitals/stop
    ```

-   **Health Check**:
    ```bash
    curl http://localhost:5000/health
    ```

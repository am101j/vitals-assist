# SmartSpectra Real-time Vitals Sender

This application uses the **SmartSpectra C++ SDK** to capture video, estimate vitals (Heart Rate, Respiration Rate), and send them to a local Flask backend.

## Prerequisites

- **Ubuntu 22.04 LTS**
- **SmartSpectra SDK**: `libsmartspectra-dev` (and dependencies)
- **OpenCV**: `libopencv-dev`
- **CURL**: `libcurl4-openssl-dev`
- **CMake**: Version 3.27.0 or newer
- **Presage API Key**: Get one from [https://physiology.presagetech.com](https://physiology.presagetech.com)

## Build Instructions

1.  **Navigate to the service directory**:
    ```bash
    cd c:/Users/maksa/Projects/Health/cpp_vitals_service
    ```

2.  **Create a build directory**:
    ```bash
    mkdir build
    cd build
    ```

3.  **Configure with CMake**:
    ```bash
    cmake ..
    ```

4.  **Compile**:
    ```bash
    make
    ```

## Usage

1.  **Start your Flask Backend**:
    Ensure it is listening on `http://localhost:5000/vitals`.

2.  **Run the Application**:
    You can pass the API key as an argument or set it as an environment variable.

    **Option A: Argument**
    ```bash
    ./smart_vitals_sender YOUR_API_KEY_HERE
    ```

    **Option B: Environment Variable**
    ```bash
    export SMARTSPECTRA_API_KEY=YOUR_API_KEY_HERE
    ./smart_vitals_sender
    ```

3.  **Controls**:
    - Press `q` or `Esc` in the video window to quit.

## Troubleshooting

- **"SmartSpectra package not found"**: Ensure you have added the Presage repository and installed `libsmartspectra-dev` as per the official docs.
- **"CMake version too low"**: The SDK requires CMake 3.27+. You may need to install a newer version manually if `apt` provides an older one.
- **"Failed to initialize"**: Check if your webcam is connected (device index 0) and not used by another application.

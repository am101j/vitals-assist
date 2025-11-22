# SmartSpectra Vitals Monitoring System

A real-time, contactless vital signs monitoring application that uses camera-based physiological measurement to detect heart rate and breathing rate through the SmartSpectra SDK.

## 🏗️ Architecture

This system consists of two microservices working together:

1. **C++ Processing Service (Port 8080)**: Captures video, processes it using SmartSpectra SDK, and extracts vital signs
2. **Flask API Gateway (Port 5000)**: Provides REST API endpoints for client applications with CORS support

## 🚀 Quick Start

### Prerequisites
- Ubuntu 22.04 LTS
- SmartSpectra SDK (`libsmartspectra-dev`)
- OpenCV (`libopencv-dev`)
- CMake 3.27+
- Python 3.8+
- SmartSpectra API Key from [Presage Technologies](https://physiology.presagetech.com)

### 1. Build the C++ Service

```bash
cd smartspectra-service
mkdir build && cd build
cmake ..
make
```

### 2. Setup Flask API

```bash
cd flask-vitals-app
pip install -r requirements.txt

# Configure your API key
echo "SMARTSPECTRA_API_KEY=your_actual_key_here" > .env
```

### 3. Run Both Services

**Terminal 1 - C++ Service:**
```bash
cd smartspectra-service/build
./vitals_service
```

**Terminal 2 - Flask API:**
```bash
cd flask-vitals-app
python app.py
```

## 📡 API Endpoints

### Health Check
```bash
curl http://localhost:5000/health
```

### Start Measurement
```bash
curl -X POST http://localhost:5000/api/vitals/start
```

### Get Current Vitals
```bash
curl http://localhost:5000/api/vitals/current
```
Response: `{"pulse": 72.5, "breathing": 16.2}`

### Stop Measurement
```bash
curl -X POST http://localhost:5000/api/vitals/stop
```

## 🔧 How It Works

1. **Video Capture**: The C++ service captures video from your webcam
2. **Processing**: SmartSpectra SDK analyzes subtle color changes in facial skin to detect blood flow
3. **Vital Extraction**: Heart rate (pulse) and breathing rate are calculated in real-time
4. **API Access**: Flask service provides REST endpoints for easy integration
5. **Visual Feedback**: OpenCV window shows live video with vitals overlay

## 📁 Project Structure

```
Health/
├── smartspectra-service/       # C++ processing service
│   ├── CMakeLists.txt
│   ├── vitals_service.cpp     
│   ├── include/
│   │   └── httplib.h          # HTTP server library
│   └── build/
│       └── vitals_service      # Compiled executable
├── flask-vitals-app/           # Python API gateway
│   ├── app.py                  # Flask application
│   ├── smartspectra_client.py  # Client for C++ service
│   ├── requirements.txt        
│   └── .env                    # API key configuration
├── README.md                   # This file
└── UBUNTU_SETUP.md            # Detailed setup guide
```

## 🔐 Security Notes

- Never commit `.env` file with your API key
- API key is required for SmartSpectra cloud processing
- Consider using HTTPS in production
- Implement authentication for production deployments

## 📊 Use Cases

- **Telehealth**: Remote patient monitoring
- **Fitness**: Real-time heart rate during workouts
- **Wellness**: Stress and relaxation monitoring
- **Research**: Physiological data collection

## 🐛 Troubleshooting

- **Webcam Issues**: Ensure no other application is using the camera
- **Port Conflicts**: Check ports 8080 and 5000 are available
- **API Key**: Verify your SmartSpectra API key is valid
- **Dependencies**: See `UBUNTU_SETUP.md` for detailed installation

## 📚 Documentation

For detailed setup instructions, see [UBUNTU_SETUP.md](UBUNTU_SETUP.md)

## 📞 Support

- SmartSpectra SDK: [https://physiology.presagetech.com](https://physiology.presagetech.com)
- Create an issue in this repository for project-specific problems

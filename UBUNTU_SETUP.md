# Ubuntu Setup Guide - SmartSpectra Vitals Application

This guide provides step-by-step instructions for setting up and running the Full Stack SmartSpectra Vitals Application on **Ubuntu 22.04 LTS**.

## 📋 System Requirements

- **Operating System**: Ubuntu 22.04 LTS (or newer)
- **Python**: 3.8 or higher
- **CMake**: 3.27.0 or higher
- **Internet Connection**: Required for installing dependencies and accessing SmartSpectra API

---

## 🔧 Part 1: Install System Dependencies

### Step 1: Update Package Lists
```bash
sudo apt update
```

### Step 2: Install Build Tools & Libraries
```bash
sudo apt install -y build-essential cmake git
```

### Step 3: Install Python & pip
```bash
sudo apt install -y python3 python3-pip python3-venv
```

### Step 4: Install OpenCV
```bash
sudo apt install -y libopencv-dev
```

### Step 5: Install CURL Development Library
```bash
sudo apt install -y libcurl4-openssl-dev
```

### Step 6: Install JSON Library
```bash
sudo apt install -y nlohmann-json3-dev
```

### Step 7: Install SmartSpectra SDK

> [!IMPORTANT]
> You need to add the Presage Technologies repository and install the SmartSpectra SDK. Visit [https://physiology.presagetech.com](https://physiology.presagetech.com) for the latest installation instructions.

Follow the official instructions from Presage to add their repository and install:
```bash
# Example (check official docs for exact commands):
# Add Presage repository (replace with actual commands from Presage)
# sudo add-apt-repository <presage-repo-url>
# sudo apt update
sudo apt install -y libsmartspectra-dev
```

### Step 8: Upgrade CMake (if needed)

Check your CMake version:
```bash
cmake --version
```

If it's older than 3.27.0, you'll need to install a newer version manually. You can use the official CMake installer:
```bash
# Remove old CMake
sudo apt remove cmake

# Download and install latest CMake
wget https://github.com/Kitware/CMake/releases/download/v3.28.1/cmake-3.28.1-linux-x86_64.sh
chmod +x cmake-3.28.1-linux-x86_64.sh
sudo ./cmake-3.28.1-linux-x86_64.sh --skip-license --prefix=/usr/local

# Verify installation
cmake --version
```

---

## 🔑 Part 2: Get Your API Key

1. Visit [https://physiology.presagetech.com](https://physiology.presagetech.com)
2. Create an account or log in
3. Generate an API key
4. Keep this key handy - you'll need it in the next steps

---

## 🚀 Part 3: Clone and Setup the Project

### Step 1: Clone the Repository (if not already done)
```bash
# If you haven't cloned the project yet:
cd ~
git clone <your-repository-url> Health
cd Health
```

If you already have the project:
```bash
cd ~/Health  # or wherever your project is located
```

---

## 🔨 Part 4: Build the C++ Microservice

### Step 1: Navigate to the Service Directory
```bash
cd smartspectra-service
```

### Step 2: Create Build Directory
```bash
mkdir -p build
cd build
```

### Step 3: Configure with CMake
```bash
cmake ..
```

> [!NOTE]
> If this step fails, check that all dependencies are installed and CMake version is 3.27+

### Step 4: Compile the Service
```bash
make
```

### Step 5: Verify the Build
```bash
ls -lh vitals_service
```

You should see an executable file named `vitals_service`.

---

## 🐍 Part 5: Setup the Flask Application

### Step 1: Navigate to Flask App Directory
```bash
cd ~/Health/flask-vitals-app  # Adjust path if needed
```

### Step 2: Create a Python Virtual Environment (Recommended)
```bash
python3 -m venv venv
source venv/bin/activate
```

> [!TIP]
> Using a virtual environment keeps dependencies isolated and prevents conflicts

### Step 3: Install Python Dependencies
```bash
pip install -r requirements.txt
```

### Step 4: Configure API Key

Edit the `.env` file:
```bash
nano .env
```

Add your SmartSpectra API key:
```
SMARTSPECTRA_API_KEY=your_actual_api_key_here
```

Save and exit (Ctrl+X, then Y, then Enter in nano).

---

## ▶️ Part 6: Run the Application

You need to run both services in separate terminal windows.

### Terminal 1: Start the C++ Microservice

```bash
cd ~/Health/smartspectra-service/build
./vitals_service
```

> [!NOTE]
> The C++ service will start on **port 8080** and display a video feed from your webcam

**Controls:**
- Press `q` or `Esc` to quit

### Terminal 2: Start the Flask App

Open a new terminal window:
```bash
cd ~/Health/flask-vitals-app
source venv/bin/activate  # If using virtual environment
python3 app.py
```

> [!NOTE]
> The Flask app will start on **port 5000**

---

## 🧪 Part 7: Test the Application

### Option 1: Using curl (from a third terminal)

**Health Check:**
```bash
curl http://localhost:5000/health
```

**Start Measurement:**
```bash
curl -X POST http://localhost:5000/api/vitals/start
```

**Get Current Vitals:**
```bash
curl http://localhost:5000/api/vitals/current
```

**Stop Measurement:**
```bash
curl -X POST http://localhost:5000/api/vitals/stop
```

### Option 2: Using a Web Browser

Open your browser and navigate to:
```
http://localhost:5000/health
http://localhost:5000/api/vitals/current
```

---

## 🐛 Troubleshooting

### CMake Version Too Low
```bash
# Check version
cmake --version

# If < 3.27, follow Step 8 in Part 1 to upgrade
```

### SmartSpectra SDK Not Found
```bash
# Verify installation
dpkg -l | grep smartspectra

# If not found, reinstall following Presage documentation
```

### Webcam Access Issues
```bash
# Check if webcam is available
ls /dev/video*

# Ensure no other application is using the webcam
# Try running with sudo (not recommended for production, but useful for testing)
sudo ./vitals_service
```

### Port Already in Use
```bash
# Check what's using port 8080
sudo lsof -i :8080

# Check what's using port 5000
sudo lsof -i :5000

# Kill process if needed
sudo kill -9 <PID>
```

### Python Module Not Found
```bash
# Make sure virtual environment is activated
source venv/bin/activate

# Reinstall dependencies
pip install -r requirements.txt
```

### Missing .env File
```bash
cd ~/Health/flask-vitals-app
touch .env
nano .env
# Add: SMARTSPECTRA_API_KEY=your_key_here
```

---

## 📁 Project Structure

```
Health/
├── smartspectra-service/       # C++ microservice (Port 8080)
│   ├── CMakeLists.txt
│   ├── vitals_service.cpp      # Main C++ service implementation
│   ├── include/
│   │   └── httplib.h           # HTTP server library
│   └── build/
│       └── vitals_service      # Compiled executable
├── flask-vitals-app/           # Python Flask app (Port 5000)
│   ├── app.py                  # Main Flask application
│   ├── smartspectra_client.py  # Client for C++ service
│   ├── requirements.txt        # Python dependencies
│   └── .env                    # API key configuration
├── README.md                   # Project overview
└── UBUNTU_SETUP.md            # This setup guide
```

---

## 🔄 Starting Fresh (Clean Rebuild)

If you encounter issues and want to start fresh:

### Clean C++ Build:
```bash
cd ~/Health/smartspectra-service
rm -rf build
mkdir build
cd build
cmake ..
make
```

### Clean Python Environment:
```bash
cd ~/Health/flask-vitals-app
deactivate  # If venv is active
rm -rf venv
python3 -m venv venv
source venv/bin/activate
pip install -r requirements.txt
```

---

## 📝 Quick Start Script

Create a script to automate startup:

```bash
# Save this as start.sh in the Health directory
cd ~/Health
cat > start.sh << 'EOF'
#!/bin/bash

# Start C++ service in background
cd smartspectra-service/build
./vitals_service &
CPP_PID=$!

# Start Flask app
cd ../../flask-vitals-app
source venv/bin/activate
python3 app.py &
FLASK_PID=$!

echo "Services started!"
echo "C++ Service PID: $CPP_PID"
echo "Flask App PID: $FLASK_PID"
echo ""
echo "To stop services, run:"
echo "kill $CPP_PID $FLASK_PID"

# Wait for both processes
wait
EOF

chmod +x start.sh
```

Run it:
```bash
./start.sh
```

---

## 🎯 Next Steps

Once everything is running:
1. Access the Flask API at `http://localhost:5000`
2. The C++ service provides video visualization with real-time vitals overlay
3. Build your frontend application that consumes the Flask API
4. Monitor vitals data in real-time

---

## 📞 Support

- **SmartSpectra SDK**: [https://physiology.presagetech.com](https://physiology.presagetech.com)
- **Project Issues**: Check the project's issue tracker

---

## ⚠️ Important Notes

> [!WARNING]
> Make sure your webcam is not being used by another application before starting the C++ service.

> [!CAUTION]
> Never commit your `.env` file with the actual API key to version control. It should be in `.gitignore`.

> [!TIP]
> For production deployment, consider using systemd services, Docker containers, or a process manager like supervisord to manage both services.

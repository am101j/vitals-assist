from flask import Flask, jsonify, request
from flask_cors import CORS
from dotenv import load_dotenv
import os
from smartspectra_client import SmartSpectraClient

# Load environment variables
load_dotenv()

app = Flask(__name__)
CORS(app) # Enable CORS for frontend access

# Initialize Client
client = SmartSpectraClient()

@app.route('/health', methods=['GET'])
def health():
    """Check health of both Flask and C++ service"""
    cpp_health = client.health_check()
    return jsonify({
        "status": "running",
        "cpp_service": "connected" if cpp_health else "disconnected"
    })

@app.route('/api/vitals/start', methods=['POST'])
def start_vitals():
    """Start measuring vitals"""
    result = client.start_measurement()
    if "error" in result:
        return jsonify(result), 500
    return jsonify(result)

@app.route('/api/vitals/stop', methods=['POST'])
def stop_vitals():
    """Stop measuring vitals"""
    result = client.stop_measurement()
    if "error" in result:
        return jsonify(result), 500
    return jsonify(result)

@app.route('/api/vitals/current', methods=['GET'])
def get_vitals():
    """Get current vitals"""
    metrics = client.get_metrics()
    if "error" in metrics:
        return jsonify(metrics), 500
    return jsonify(metrics)

if __name__ == '__main__':
    port = int(os.getenv("PORT", 5000))
    app.run(host='0.0.0.0', port=port, debug=True)

import requests
import os
from typing import Dict, Optional

class SmartSpectraClient:
    def __init__(self, base_url: str = "http://localhost:8080"):
        self.base_url = base_url
        self.api_key = os.getenv("SMARTSPECTRA_API_KEY")

    def start_measurement(self) -> Dict:
        """Starts the vitals measurement."""
        if not self.api_key:
            raise ValueError("SMARTSPECTRA_API_KEY not found in environment")
            
        url = f"{self.base_url}/api/start"
        payload = {"api_key": self.api_key}
        
        try:
            response = requests.post(url, json=payload)
            response.raise_for_status()
            return response.json()
        except requests.exceptions.RequestException as e:
            return {"error": str(e)}

    def stop_measurement(self) -> Dict:
        """Stops the vitals measurement."""
        url = f"{self.base_url}/api/stop"
        try:
            response = requests.post(url)
            response.raise_for_status()
            return response.json()
        except requests.exceptions.RequestException as e:
            return {"error": str(e)}

    def get_metrics(self) -> Dict:
        """Gets current vitals metrics."""
        url = f"{self.base_url}/api/metrics"
        try:
            response = requests.get(url)
            response.raise_for_status()
            return response.json()
        except requests.exceptions.RequestException as e:
            return {"error": str(e)}

    def health_check(self) -> bool:
        """Checks if C++ service is running."""
        url = f"{self.base_url}/health"
        try:
            response = requests.get(url)
            return response.status_code == 200
        except:
            return False

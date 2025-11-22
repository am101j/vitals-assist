// smart_vitals_sender.cpp
// SmartSpectra Real-time Vitals Sender
// Captures video, estimates vitals, and sends them to a Flask backend.

#include <smartspectra/container/foreground_container.hpp>
#include <smartspectra/container/settings.hpp>
#include <smartspectra/gui/opencv_hud.hpp>
#include <physiology/modules/messages/metrics.h>
#include <physiology/modules/messages/status.h>
#include <glog/logging.h>
#include <opencv2/opencv.hpp>
#include <curl/curl.h>
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <memory>

using namespace presage::smartspectra;

// --- Helper Function: Send Vitals to Flask Backend ---
void send_vitals_to_backend(double hr, double rr, const std::string& url) {
    CURL* curl;
    CURLcode res;

    curl = curl_easy_init();
    if (curl) {
        struct curl_slist* headers = NULL;
        headers = curl_slist_append(headers, "Content-Type: application/json");

        // Create JSON string: {"hr": 72.5, "rr": 16.2}
        std::stringstream json_ss;
        json_ss << "{\"hr\": " << std::fixed << std::setprecision(1) << hr 
                << ", \"rr\": " << std::fixed << std::setprecision(1) << rr << "}";
        std::string json_str = json_ss.str();

        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, json_str.c_str());
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, 500L); // Short timeout for real-time

        // Perform the request
        res = curl_easy_perform(curl);

        if (res != CURLE_OK) {
            LOG(ERROR) << "curl_easy_perform() failed: " << curl_easy_strerror(res);
        }

        // Cleanup
        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
    }
}

int main(int argc, char** argv) {
    // Initialize logging
    google::InitGoogleLogging(argv[0]);
    FLAGS_alsologtostderr = true;

    // Configuration
    const std::string BACKEND_URL = "http://localhost:5000/vitals";
    
    // Get API key
    std::string api_key;
    if (argc > 1) {
        api_key = argv[1];
    } else if (const char* env_key = std::getenv("SMARTSPECTRA_API_KEY")) {
        api_key = env_key;
    } else {
        std::cout << "Usage: ./smart_vitals_sender YOUR_API_KEY\n";
        std::cout << "Or set SMARTSPECTRA_API_KEY environment variable\n";
        return 1;
    }
    
    std::cout << "Starting SmartSpectra Vitals Sender...\n";
    
    // Initialize libcurl
    curl_global_init(CURL_GLOBAL_ALL);

    try {
        // Create settings for Continuous Rest mode
        container::settings::Settings<
            container::settings::OperationMode::Continuous,
            container::settings::IntegrationMode::Rest
        > settings;
        
        // Configure camera
        settings.video_source.device_index = 0;
        settings.video_source.resolution_selection_mode = video_source::ResolutionSelectionMode::Auto;
        settings.video_source.capture_width_px = 1280;
        settings.video_source.capture_height_px = 720;
        settings.video_source.codec = presage::camera::CaptureCodec::MJPG;
        settings.video_source.auto_lock = true;
        
        // Basic settings
        settings.headless = false; // Set to true if you don't want the OpenCV window
        settings.enable_edge_metrics = true;
        settings.verbosity_level = 1;
        
        // Continuous mode buffer
        settings.continuous.preprocessed_data_buffer_duration_s = 0.5;
        
        // API key for REST
        settings.integration.api_key = api_key;
        
        // Create container
        auto container = std::make_unique<container::CpuContinuousRestForegroundContainer>(settings);
        auto hud = std::make_unique<gui::OpenCvHud>(10, 0, 1260, 400);
        
        // --- Callback: Core Metrics Output (Vitals) ---
        auto status = container->SetOnCoreMetricsOutput(
            [&hud, BACKEND_URL](const presage::physiology::MetricsBuffer& metrics, int64_t timestamp) {
                // Extract vitals
                // Note: .strict().value() throws if value is missing/invalid, consider checking .has_value() if needed
                double pulse = metrics.pulse().strict().value();
                double breathing = metrics.breathing().strict().value();
                
                std::cout << "Vitals - Pulse: " << pulse << " BPM, Breathing: " << breathing << " BPM\n";
                
                // Send to Flask Backend
                send_vitals_to_backend(pulse, breathing, BACKEND_URL);

                // Update HUD
                hud->UpdateWithNewMetrics(metrics);
                return absl::OkStatus();
            }
        ); 
        if (!status.ok()) {
            std::cerr << "Failed to set metrics callback: " << status.message() << "\n";
            return 1;
        }
        
        // --- Callback: Video Output (Display) ---
        status = container->SetOnVideoOutput(
            [&hud](cv::Mat& frame, int64_t timestamp) {
                if (auto render_status = hud->Render(frame); !render_status.ok()) {
                    std::cerr << "HUD render failed: " << render_status.message() << "\n";
                }
                cv::imshow("SmartSpectra Vitals Sender", frame);
                
                char key = cv::waitKey(1) & 0xFF;
                if (key == 'q' || key == 27) {
                    return absl::CancelledError("User quit");
                }
                return absl::OkStatus();
            }
        ); 
        if (!status.ok()) {
            std::cerr << "Failed to set video callback: " << status.message() << "\n";
            return 1;
        }
        
        // --- Callback: Status Change ---
        status = container->SetOnStatusChange(
            [](presage::physiology::StatusValue imaging_status) {
                std::cout << "Imaging/processing status: " << presage::physiology::GetStatusDescription(imaging_status.value()) << "\n";
                return absl::OkStatus();
            }
        ); 
        if(!status.ok()) {
            std::cerr << "Failed to set status callback: " << status.message() << "\n";
            return 1;
        }
        
        // Initialize and run
        std::cout << "Initializing camera and processing...\n";
        if (auto status = container->Initialize(); !status.ok()) {
            std::cerr << "Failed to initialize: " << status.message() << "\n";
            return 1;
        }
        
        std::cout << "Ready! Press 'q' to quit.\n";
        if (auto status = container->Run(); !status.ok()) {
            // If Run() returns, it might be due to error or user quit (CancelledError)
            if (absl::IsCancelled(status)) {
                std::cout << "Stopped by user.\n";
            } else {
                std::cerr << "Processing failed: " << status.message() << "\n";
                return 1;
            }
        }
        
        cv::destroyAllWindows();
        curl_global_cleanup();
        std::cout << "Done!\n";
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        curl_global_cleanup();
        return 1;
    }
}

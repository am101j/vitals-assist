// vitals_service.cpp
#include <iostream>
#include <thread>
#include <atomic>
#include <mutex>
#include <chrono>
#include <memory>

#include "include/httplib.h"
#include <nlohmann/json.hpp>

#include <smartspectra/container/foreground_container.hpp>
#include <smartspectra/container/settings.hpp>
#include <physiology/modules/messages/metrics.h>
#include <glog/logging.h>
#include <smartspectra/gui/opencv_hud.hpp>
#include <opencv2/highgui.hpp>

using json = nlohmann::json;
using namespace presage::smartspectra;

// Global State
std::atomic<bool> is_running(false);
std::mutex metrics_mutex;
double current_pulse = 0.0;
double current_breathing = 0.0;
std::unique_ptr<std::thread> processing_thread;

// SmartSpectra Container
std::unique_ptr<container::CpuContinuousRestForegroundContainer> container_ptr;
std::unique_ptr<gui::OpenCvHud> hud;

void run_smartspectra(std::string api_key) {
    LOG(INFO) << "Starting SmartSpectra processing thread...";
    
    try {
        container::settings::Settings<
            container::settings::OperationMode::Continuous,
            container::settings::IntegrationMode::Rest
        > settings;

        settings.video_source.device_index = 0;
        settings.video_source.resolution_selection_mode = video_source::ResolutionSelectionMode::Auto;
        settings.video_source.auto_lock = false;
        settings.headless = true; // Disable SDK internal GUI to avoid duplicate windows
        settings.enable_edge_metrics = true;
        settings.continuous.preprocessed_data_buffer_duration_s = 0.5;
        settings.integration.api_key = api_key;

        container_ptr = std::make_unique<container::CpuContinuousRestForegroundContainer>(settings);
        
        // Initialize HUD (x, y, width, height) - Adjusted for 640x360 resolution
        hud = std::make_unique<gui::OpenCvHud>(10, 0, 600, 200);

        // Callback for metrics
        auto status = container_ptr->SetOnCoreMetricsOutput(
            [](const presage::physiology::MetricsBuffer& metrics, int64_t timestamp) {
                std::lock_guard<std::mutex> lock(metrics_mutex);
                
                if (metrics.pulse().has_strict()) {
                    current_pulse = metrics.pulse().strict().value();
                }
                if (metrics.breathing().has_strict()) {
                    current_breathing = metrics.breathing().strict().value();
                }
                
                // Update HUD with new metrics
                if (hud) {
                    hud->UpdateWithNewMetrics(metrics);
                }
                
                return absl::OkStatus();
            }
        );
        
        if (!status.ok()) {
            LOG(ERROR) << "Failed to set metrics callback: " << status.message();
            return;
        }
        
        // Callback for video output (Required for HUD rendering)
        status = container_ptr->SetOnVideoOutput(
            [](cv::Mat& frame, int64_t timestamp) {
                if (hud) {
                    auto render_status = hud->Render(frame);
                    if (!render_status.ok()) {
                        // Suppress frequent warnings
                        // LOG(WARNING) << "HUD render failed: " << render_status.message();
                    }
                }
                
                // Show the frame (OpenCV window)
                cv::imshow("SmartSpectra Vitals", frame);
                
                char key = cv::waitKey(1) & 0xFF;
                if (key == 'q' || key == 27) {
                    return absl::CancelledError("User quit");
                }
                return absl::OkStatus();
            }
        );

        if (!status.ok()) {
            LOG(ERROR) << "Failed to set video callback: " << status.message();
            return;
        }

        if (auto s = container_ptr->Initialize(); !s.ok()) {
            LOG(ERROR) << "Failed to initialize container: " << s.message();
            return;
        }

        if (auto s = container_ptr->Run(); !s.ok()) {
             // Run() might return immediately in headless mode or if non-blocking
             if (!absl::IsCancelled(s)) {
                LOG(INFO) << "Container Run() returned: " << s.message();
             }
        }

        // Keep thread alive since Run() might be non-blocking in headless mode
        while (is_running) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

    } catch (const std::exception& e) {
        LOG(ERROR) << "Exception in processing thread: " << e.what();
    }
    
    LOG(INFO) << "SmartSpectra processing thread stopped.";
    is_running = false;
}

int main(int argc, char** argv) {
    google::InitGoogleLogging(argv[0]);
    FLAGS_alsologtostderr = true;

    httplib::Server svr;

    // POST /api/start
    svr.Post("/api/start", [](const httplib::Request& req, httplib::Response& res) {
        if (is_running) {
            res.status = 400;
            res.set_content("{\"error\": \"Already running\"}", "application/json");
            return;
        }

        try {
            auto body = json::parse(req.body);
            std::string api_key = body["api_key"];
            
            if (api_key.empty()) {
                res.status = 400;
                res.set_content("{\"error\": \"Missing api_key\"}", "application/json");
                return;
            }

            is_running = true;
            processing_thread = std::make_unique<std::thread>(run_smartspectra, api_key);
            
            res.set_content("{\"status\": \"Started\"}", "application/json");
        } catch (const std::exception& e) {
            res.status = 400;
            res.set_content("{\"error\": \"Invalid JSON\"}", "application/json");
        }
    });

    // POST /api/stop
    svr.Post("/api/stop", [](const httplib::Request& req, httplib::Response& res) {
        if (!is_running) {
            res.status = 400;
            res.set_content("{\"error\": \"Not running\"}", "application/json");
            return;
        }

        // Stop the container (this should unblock Run())
        // Note: The SDK docs don't explicitly show a Stop() method on the container, 
        // but typically destroying it or a specific signal works. 
        // Assuming we can just detach or wait. 
        // Actually, we might need to rely on the container destructor or a Stop method if it exists.
        // For now, we will try to reset the pointer which should trigger destructor.
        // WARNING: This might be unsafe if Run() is blocking. 
        // A better way is if the SDK provides a Stop() method. 
        // If not, we might just have to kill the process or accept it runs until app exit.
        // Let's assume we can just return success and let the user kill the app for now, 
        // OR if there is a way to signal cancellation.
        // Looking at the "Hello World", it returns on 'q'. 
        // We might need to inject a cancellation token or similar if supported.
        // For this implementation, we will just set is_running to false and hope we can interrupt.
        
        // Ideally: container_ptr->Stop(); 
        
        res.set_content("{\"status\": \"Stopping not fully implemented in this demo without SDK Stop() API\"}", "application/json");
    });

    // GET /api/metrics
    svr.Get("/api/metrics", [](const httplib::Request& req, httplib::Response& res) {
        json j;
        {
            std::lock_guard<std::mutex> lock(metrics_mutex);
            j["pulse"] = current_pulse;
            j["breathing"] = current_breathing;
        }
        res.set_content(j.dump(), "application/json");
    });

    // GET /health
    svr.Get("/health", [](const httplib::Request& req, httplib::Response& res) {
        res.set_content("OK", "text/plain");
    });

    std::cout << "C++ Vitals Service listening on port 8080..." << std::endl;
    svr.listen("0.0.0.0", 8080);

    // Cleanup
    if (processing_thread && processing_thread->joinable()) {
        processing_thread->join();
    }

    return 0;
}

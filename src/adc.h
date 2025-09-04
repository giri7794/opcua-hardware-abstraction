#ifndef ADC_H
#define ADC_H

#include <iostream>
#include <thread>
#include <atomic>
#include <cmath>
#include <chrono>
#include <mutex>
#include <stdexcept>
#include <string>

class ADC {
public:
    // Configuration struct for ADC parameters
    struct Config {
        int sampleRate;  // Samples per second
        int amplitude;   // Peak ADC value
        double frequency; // Sine frequency (Hz)

        Config(int rate = 1000, int amp = 1024, double freq = 1.0)
            : sampleRate(rate), amplitude(amp), frequency(freq) {}
    };

    // Constructor with optional configuration
    explicit ADC(const Config& config = Config());

    // Initialize ADC with parameters
    void initialize(const Config& config);

    // Start ADC simulation
    void start();

    // Read the latest ADC value
    int read() const;

    // Stop ADC simulation
    void stop();

    // Check if ADC is running
    bool isRunning() const;

    // Get current configuration
    Config getConfig() const;

    // Destructor
    ~ADC();

private:
    // Validate configuration parameters
    void validateConfig(const Config& config) const;

    // Simulation loop
    void simulationLoop();

    // Logging utility
    void log(const std::string& message) const;

    std::atomic<bool> running_;
    std::thread simThread_;
    mutable std::mutex mutex_;

    Config config_;
    double phase_;
    int latestValue_;
};

#endif // ADC_H

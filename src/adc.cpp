#include "adc.h"
#include <cmath>

// Define M_PI if not available (for compatibility with some compilers)
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

ADC::ADC(const Config &config)
    : running_(false), phase_(0.0), latestValue_(0)
{
    initialize(config);
}

ADC::~ADC()
{
    stop();
    log("ADC closed and resources released");
}

void ADC::initialize(const Config &config)
{
    validateConfig(config);

    {
        std::lock_guard<std::mutex> lock(mutex_);
        config_ = config;
        phase_ = 0.0;
        latestValue_ = 0;
    }

    log("ADC initialized with sampleRate=" + std::to_string(config.sampleRate) +
        "Hz, amplitude=" + std::to_string(config.amplitude) +
        ", frequency=" + std::to_string(config.frequency) + "Hz");
}

void ADC::start()
{
    if (running_.load())
    {
        log("ADC already running");
        return;
    }

    running_.store(true);
    try
    {
        simThread_ = std::thread(&ADC::simulationLoop, this);
        log("ADC simulation started");
    }
    catch (const std::exception &e)
    {
        running_.store(false);
        throw std::runtime_error("Failed to start ADC simulation: " + std::string(e.what()));
    }
}

void ADC::simulationLoop()
{
    using namespace std::chrono;
    auto period = microseconds(1000000 / config_.sampleRate);
    double t = 0.0;

    while (running_.load())
    {
        try
        {
            {
                std::lock_guard<std::mutex> lock(mutex_);
                latestValue_ = static_cast<int>(
                    config_.amplitude * std::sin(2 * M_PI * config_.frequency * t + phase_));
            }
            // Print the simulation output
            std::cout << "ADC value: " << latestValue_ << std::endl;
            t += 1.0 / config_.sampleRate;
            std::this_thread::sleep_for(period);
        }
        catch (const std::exception &e)
        {
            log("Error in simulation loop: " + std::string(e.what()));
            running_.store(false);
            break;
        }
    }
}

int ADC::read() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return latestValue_;
}

void ADC::stop()
{
    if (!running_.load())
    {
        log("ADC not running");
        return;
    }

    running_.store(false);
    try
    {
        if (simThread_.joinable())
        {
            simThread_.join();
        }
        log("ADC simulation stopped");
    }
    catch (const std::exception &e)
    {
        log("Error stopping ADC: " + std::string(e.what()));
    }
}

bool ADC::isRunning() const
{
    return running_.load();
}

ADC::Config ADC::getConfig() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return config_;
}

void ADC::validateConfig(const Config &config) const
{
    if (config.sampleRate <= 0)
    {
        throw std::invalid_argument("Sample rate must be positive");
    }
    if (config.amplitude < 0)
    {
        throw std::invalid_argument("Amplitude must be non-negative");
    }
    if (config.frequency < 0.0)
    {
        throw std::invalid_argument("Frequency must be non-negative");
    }
}

void ADC::log(const std::string &message) const
{
    std::cout << "[ADC] " << message << std::endl;
}
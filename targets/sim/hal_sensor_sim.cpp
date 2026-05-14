extern "C" {
#include "app_os.h"
#include "hal_sensor.h"
}

#include <atomic>
#include <chrono>
#include <functional>
#include <random>
#include <thread>

namespace
{
class Sensor
{
  public:
    Sensor(uint32_t interval_seconds) : interval_seconds_(interval_seconds), stop_(false)
    {
        worker_thread_ = std::thread(&Sensor::Run, this);
    }

    // Destructor: stops the thread
    ~Sensor()
    {
        Stop();
    }

    void Start()
    {
        set_interrupt_.store(true);
    }

    void Stop()
    {
        stop_.store(true);
        if (worker_thread_.joinable())
        {
            worker_thread_.join();
        }
    }

    int16_t GetTemperature()
    {
        const auto condition = interrupt_occurred_.load() && set_interrupt_.load();
        if (!condition)
        {
            return -100;
        }
        static std::default_random_engine generator;
        static std::uniform_real_distribution<float> step_dist(0.0f, 5.0f);
        const float step = step_dist(generator);
        if (temp_rising_)
        {
            temperature_ += step;
            if (temperature_ >= 100.0f)
            {
                temperature_ = 100.0f;
                temp_rising_ = false;
            }
        }
        else
        {
            temperature_ -= step;
            if (temperature_ <= -40.0f)
            {
                temperature_ = -40.0f;
                temp_rising_ = true;
            }
        }
        return static_cast<int16_t>(temperature_ * 2.0f);
    }

    uint32_t GetHumidity()
    {
        const auto condition = interrupt_occurred_.load() && set_interrupt_.load();
        if (!condition)
        {
            return 101;
        }
        static std::default_random_engine generator;
        static std::uniform_int_distribution<uint32_t> step_dist(0, 5);
        const uint32_t step = step_dist(generator);
        if (humidity_rising_)
        {
            humidity_ += step;
            if (humidity_ >= 100u)
            {
                humidity_ = 100u;
                humidity_rising_ = false;
            }
        }
        else
        {
            if (step > humidity_)
            {
                humidity_ = 0u;
                humidity_rising_ = true;
            }
            else
            {
                humidity_ -= step;
                if (humidity_ == 0u)
                {
                    humidity_rising_ = true;
                }
            }
        }
        return humidity_;
    }

  private:
    void Run()
    {
        auto start = std::chrono::steady_clock::now();
        auto timeout = std::chrono::seconds(interval_seconds_);

        while (!stop_)
        {
            auto now = std::chrono::steady_clock::now();
            auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - start);

            if (elapsed >= timeout)
            {
                if (set_interrupt_.load())
                {
                    // Simulate sensor measurement complete
                    app_os_post(EVT_SENSOR_READ_COMPLETE);
                    interrupt_occurred_.store(true);
                }
                start = std::chrono::steady_clock::now();
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
    std::atomic<bool> interrupt_occurred_{false};
    std::atomic<bool> set_interrupt_{false};
    float temperature_{20.0f};
    bool temp_rising_{true};
    uint32_t humidity_{50u};
    bool humidity_rising_{true};
    uint32_t interval_seconds_;
    std::thread worker_thread_;
    std::atomic<bool> stop_;
};

static constexpr uint32_t SENSOR_READ_INTERVAL_MS = 5000;
Sensor sensor_instance_(SENSOR_READ_INTERVAL_MS / 1000);

}  // namespace

extern "C" void hal_sensor_init(void)
{
    // Do nothing
}

extern "C" void hal_sensor_configure(void)
{
    sensor_instance_.Start();
}

extern "C" int16_t hal_sensor_get_temperature(void)
{
    return sensor_instance_.GetTemperature();
}

extern "C" uint32_t hal_sensor_get_humidity(void)
{
    return sensor_instance_.GetHumidity();
}

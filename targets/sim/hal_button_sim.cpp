extern "C" {
#include "hal_button.h"

#include "app_os.h"
#include "global_defs.h"
}

#include <atomic>
#include <iostream>
#include <string>
#include <thread>

namespace
{
class Button
{
  public:
    ~Button()
    {
        Stop();
    }

    void Start()
    {
        running_.store(true);
        thread_ = std::thread(&Button::ButtonThread, this);
    }

    void Stop()
    {
        if (!running_.load())
        {
            return;
        }
        running_.store(false);
        if (thread_.joinable())
        {
            thread_.join();
        }
    }

  private:
    void ButtonThread()
    {
        // Thread function to read Button input in simulator
        while (running_.load())
        {
            std::string input;
            std::getline(std::cin, input);

            if (input == "b")
            {
                app_os_post(EVT_BUTTON_SHORT_PRESS);
            }
            else if (input == "err")
            {
                app_os_post(EVT_ERROR);
            }
            else
            {
                // Just ignore input
            }

            std::cout << "\033[1A";  // Move cursor up 1 line
            std::cout << "\033[1G";  // Move cursor to the beginning of the line
            std::cout << "\033[2K";  // Clear the entire line
        }
    }
    std::atomic<bool> running_{false};
    std::thread thread_;
};

Button button_;

}  // namespace

extern "C" void hal_button_init(void)
{
    button_.Start();
}

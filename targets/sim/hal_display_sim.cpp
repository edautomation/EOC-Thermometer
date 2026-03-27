extern "C" {
#include "hal_display.h"

#include "global_defs.h"
}

#include "etl/array.h"
#include "etl/string.h"

#include <iomanip>
#include <iostream>
#include <sstream>

#include <etl/array.h>
#include <etl/string.h>

// Maximum string length for display
static constexpr size_t kDisplayLength = 32;

// Each digit is represented by 3 rows of 3 characters
using DigitPattern = etl::array<const char*, 3>;

namespace
{
class SegmentDisplay
{
  public:
    void ShowAllSegments()
    {
        Clear();
        Show("8.8.8.8");
    }

    void ShowDashes()
    {
        Clear();
        Show("----");
    }

    // Display temperature with degree symbol
    void ShowTemperature(float temp)
    {
        if (temp < -99.9f || temp > 99.9f)
        {
            return;
        }
        Clear();
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(1) << temp << "O";
        etl::string<16> temp_str(oss.str().c_str());
        Show(temp_str.c_str());
    }

    // Display percentage value
    void ShowHumidity(uint32_t humidity)
    {
        if (humidity > 100)
        {
            return;
        }

        Clear();
        std::ostringstream oss;
        oss << humidity << "rh";
        etl::string<8> pct_str(oss.str().c_str());
        Show(pct_str.c_str());
    }

  private:
    bool has_already_displayed_{false};

    // Segment patterns for each character
    static constexpr DigitPattern get_pattern(char c)
    {
        switch (c)
        {
            case '0':
                return {" _ ", "| |", "|_|"};
            case '1':
                return {"   ", "  |", "  |"};
            case '2':
                return {" _ ", " _|", "|_ "};
            case '3':
                return {" _ ", " _|", " _|"};
            case '4':
                return {"   ", "|_|", "  |"};
            case '5':
                return {" _ ", "|_ ", " _|"};
            case '6':
                return {" _ ", "|_ ", "|_|"};
            case '7':
                return {" _ ", "  |", "  |"};
            case '8':
                return {" _ ", "|_|", "|_|"};
            case '9':
                return {" _ ", "|_|", " _|"};
            case ' ':
                return {"   ", "   ", "   "};
            case '-':
                return {"   ", " - ", "   "};
            case '.':
                return {"   ", "   ", " . "};
            case ':':
                return {"   ", " . ", " . "};
            case 'O':
                return {" _ ", "|_|", "   "};  // degree symbol
            case 'r':
                return {"   ", " _ ", "|  "};
            case 'H':
                return {"   ", "|_|", "| |"};
            default:
                return {"   ", "   ", "   "};
        }
    }

    // Display a string of text as 7-segment display
    void Show(const char* text)
    {
        has_already_displayed_ = true;

        etl::string<kDisplayLength> input(text);

        // Convert to uppercase
        for (auto& ch : input)
        {
            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        }

        // Pre-process: attach '.' to the preceding character so every slot is
        // uniformly 4 chars wide (matching a real segment display where the
        // decimal point is part of the digit, not a separate slot).
        struct CharEntry
        {
            char ch;
            bool has_period;
        };
        etl::array<CharEntry, kDisplayLength> entries{};
        size_t entry_count = 0;

        for (char ch : input)
        {
            if (ch == '.')
            {
                if (entry_count > 0)
                {
                    entries[entry_count - 1].has_period = true;
                }
            }
            else if (entry_count < kDisplayLength)
            {
                entries[entry_count++] = {ch, false};
            }
        }

        // Build three lines — each slot is 4 chars wide
        etl::string<kDisplayLength * 4> lines[3];

        for (size_t idx = 0; idx < entry_count; idx++)
        {
            DigitPattern pattern = get_pattern(entries[idx].ch);

            for (int i = 0; i < 3; i++)
            {
                lines[i].append(pattern[i]);
                // Period dot sits at the bottom-right of the slot; other rows get a space
                if (i == 2)
                {
                    lines[i].append(entries[idx].has_period ? "." : " ");
                }
                else
                {
                    lines[i].append(" ");
                }
            }
        }

        // Pad each line with whitespaces to fill the displayWidth
        for (int i = 0; i < 3; i++)
        {
            if (lines[i].length() < kDisplayLength)
            {
                lines[i].append(kDisplayLength - lines[i].length(), ' ');
            }
        }

        // Print the result using std::cout
        for (int i = 0; i < 3; i++)
        {
            std::cout << lines[i].c_str() << std::endl;
        }

        std::cout << std::endl;
        std::cout << "Commands: b => button press, err => simulate sensor error, ctrl-c => quit" << std::endl;
    }

    // Clear the display by moving the cursor up and overwriting with spaces
    void Clear()
    {
        if (!has_already_displayed_)
        {
            return;
        }

        // Move cursor up 5 lines and clear each line
        std::cout << "\033[5A";  // Move cursor up 5 lines (to start of display)
        for (int i = 0; i < 5; i++)
        {
            std::cout << "\033[2K\n";  // Clear the entire line and advance to next
        }
        std::cout << "\033[5A";  // Move cursor back up 5 lines (to start of display)
    }
};

SegmentDisplay display_{};

}  // namespace

extern "C" void hal_display_init(void)
{
    // Nothing to do
}

extern "C" void hal_display_show_splash(void)
{
    display_.ShowAllSegments();
}

extern "C" void hal_display_show_temperature(float temp)
{
    temp = std::round(temp * 2) / 2;  // to nearest 0.5
    display_.ShowTemperature(temp);
}

extern "C" void hal_display_show_humidity(uint32_t humidity)
{
    display_.ShowHumidity(humidity);
}

extern "C" void hal_display_show_error(void)
{
    display_.ShowDashes();
}

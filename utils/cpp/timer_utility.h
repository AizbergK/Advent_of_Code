#pragma once

import std;

class TimerUtility
{
public:
    void startTimer()
    {
        start = Clock::now();
    }

    void getDuration(std::string_view comment = "") const
    {
        auto const end = Clock::now();

        double const ns = std::chrono::duration<double, std::nano>(end - start).count();

        std::string message;

        if (ns >= 1'000'000'000)
        {
            message = std::format("{:.3f}s", ns / 1'000'000'000);
        }
        else if (ns >= 1'000'000)
        {
            message = std::format("{:.3f}ms", ns / 1'000'000);
        }
        else if (ns >= 1'000)
        {
            message = std::format("{:.3f}\u00B5s", ns / 1'000);
        }
        else
        {
            message = std::format("{:.0f}ns", ns);
        }

        std::scoped_lock const lock(output_mutex);

        if (!comment.empty())
        {
            std::println("{:<10}: {}", message, comment);
        }
        else
        {
            std::println("{}", message);
        }
    }

private:
    using Clock = std::chrono::steady_clock;

    Clock::time_point start{};

    inline static std::mutex output_mutex;
};
#include "Timer.hpp"

// Reference: https://www.geeksforgeeks.org/cpp/measure-execution-time-function-cpp/

Timer::Timer()
{
    // https://en.cppreference.com/cpp/chrono/time_point
    // https://en.cppreference.com/cpp/chrono/time_point/min

    // Initialize start_time to minimum possible duration (equivalent to zero)
    start_time = std::chrono::high_resolution_clock::time_point::min();
}

Timer::~Timer()
{
}

void Timer::start()
{
    start_time = std::chrono::high_resolution_clock::now();
}

unsigned long Timer::stop()
{
    /* Return value in microseconds and reset to zero.
     * Requirements say time the code in nanoseconds, but only "in certain situations",
     * without specifying which, and we believe that
     * nanosecond precision is excessive and it is not needed
     * to prove time complexity (since it's asymptotic, and therefore, the decimals
     * don't matter too much, even milliseconds could be enough for this.
     */
    std::chrono::time_point<std::chrono::high_resolution_clock>
        stop_time = std::chrono::high_resolution_clock::now();

    unsigned long time = std::chrono::duration_cast<std::chrono::microseconds>
        (stop_time - start_time).count();

    start_time = stop_time; // Set start time to stop time, since forgetting to call
                            // start() will return zero, instead of a plausible, but wrong,
                            // reading

    return time;
}

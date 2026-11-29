#ifndef TIMER_HPP
#define TIMER_HPP

#include <chrono>

class Timer
{
    // https://en.cppreference.com/cpp/chrono/high_resolution_clock
    std::chrono::time_point<std::chrono::high_resolution_clock> start_time;

public:
    Timer();
    ~Timer();

    void start();

    // Returns timer reading in microseconds
    unsigned long stop();
};

#endif // TIMER_HPP

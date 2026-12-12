#pragma once
#include "../logger/logger.hpp"
#include <windows.h>

namespace heartCore {

    enum class TimeUnit : size_t {
        Seconds = 1ULL,
        Milliseconds = 1000ULL,
        Microseconds = 1000'000ULL,
        Nanoseconds = 1000'000'000ULL,
        Picoseconds = 1000'000'000'000ULL
    };

    class Timer {

    public:

        Timer();
        Timer(const Timer& other) = default;
        Timer(Timer&& other) = default;
        virtual ~Timer() = default;

        Timer& operator=(const Timer& other) = default;
        Timer& operator=(Timer&& other) = default;

        void start();
        void stop();
        void resume();
        void reset();
        double elapsed(TimeUnit unit = TimeUnit::Milliseconds);

    private:
        long long current_total_ticks() const;

        bool m_paused;
        LARGE_INTEGER m_start;
        long long m_accumuleted;
        LARGE_INTEGER m_frequency;
    };
}

inline heartCore::Timer::Timer() 
    : m_paused(true), m_accumuleted(0)
{
    QueryPerformanceFrequency(&m_frequency);
    if (m_frequency.QuadPart <= 0) {
        LOG_FATAL("QueryPerformanceFrequency is not supported on this system.")
    }

    this->start();
}

inline void heartCore::Timer::start() {
    if (m_paused) {
        QueryPerformanceCounter(&m_start);
        m_paused = false;
    }
    
}

inline void heartCore::Timer::resume() {
    if (!m_paused) {
        return;
    }
    QueryPerformanceCounter(&m_start);
    m_paused = false;
}

inline void heartCore::Timer::stop() {
    if (!m_paused) {
        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        m_accumuleted += (now.QuadPart - m_start.QuadPart);
        m_paused = true;
    }
}

inline void heartCore::Timer::reset() {
    m_accumuleted = 0;
    if (!m_paused) {
        QueryPerformanceCounter(&m_start);
    }
}

inline double heartCore::Timer::elapsed(TimeUnit unit) {
    long long now = current_total_ticks();
    long double result = static_cast<long double> (
        now * static_cast<long double>(unit) / (long double)m_frequency.QuadPart
    );

    return result;

}

inline long long heartCore::Timer::current_total_ticks() const {
    if (m_paused) {
        return m_accumuleted;
    }
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    return m_accumuleted + (now.QuadPart - m_start.QuadPart);
}

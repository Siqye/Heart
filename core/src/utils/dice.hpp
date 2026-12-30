#pragma once

#include <random>

namespace heartCore {

    class Dice {
    public:
        Dice(int minValue, int maxValue)
            : m_minValue(minValue), m_maxValue(maxValue) {
            if (minValue > maxValue) {
                 LOG_ERROR("Dice minimum must not exceed its maximum");
            }
        }

        [[nodiscard]] 
        int roll() const {
            static thread_local std::mt19937 generator{std::random_device{}()};
            std::uniform_int_distribution<int> distribution{m_minValue, m_maxValue};
            return distribution(generator);
        }

    private:
        int m_minValue;
        int m_maxValue;
    };
}

#pragma once

#include "timer.hpp"
namespace heartCore {
	class Accumulator : public Timer {
	private:
		double m_period;
		TimeUnit m_unit;
		double m_accumulatedTime;
	public:
		Accumulator(double time, TimeUnit unit = TimeUnit::Milliseconds);

		bool ready();

		void setAccumulatorTime(double time, TimeUnit unit = TimeUnit::Milliseconds);
	};
}

inline heartCore::Accumulator::Accumulator(double time, TimeUnit unit)
	: Timer(), m_period(std::move(time)), m_unit(std::move(unit))
{}

inline bool heartCore::Accumulator::ready() {
	return elapsed(m_unit) >= m_period;
}

inline void heartCore::Accumulator::setAccumulatorTime(double time, TimeUnit unit) {
	m_period = std::move(time);
	m_unit = std::move(unit);
}

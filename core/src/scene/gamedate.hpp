#pragma once
#include <chrono>
#include <unordered_map>


namespace heartCore {
	using std::chrono::operator""y;
	using std::chrono::operator""d;
	
	class GameDate {
	private:
		std::chrono::year_month_day m_date;
		std::chrono::month m_currentMonth;
		std::chrono::year m_currentYear;
	public:
		GameDate(std::chrono::year_month_day startDate = 0y / std::chrono::January / 0d);
		//GameDate(std::chrono::year startYear = std::chrono::year{ 0 }, std::chrono::month startMonth = std::chrono::January, std::chrono::day startDay = std::chrono::day {0});

		~GameDate() = default;

		std::pair<bool, bool> nextDay();

		std::chrono::year_month_day getDate();
	};
}
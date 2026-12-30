#include "gamedate.hpp"

namespace heartCore {
	GameDate::GameDate(std::chrono::year_month_day startDate) 
		: m_date(startDate)
	{}

	//GameDate::GameDate(std::chrono::year startYear, std::chrono::month startMonth, std::chrono::day startDay) 
	//	: m_date(startYear / startMonth / startDay)
	//{}


	std::pair<bool, bool> GameDate::nextDay() {
		m_date = std::chrono::sys_days{ m_date } + std::chrono::days{ 1 };
		std::pair<bool, bool> month_year_change = std::pair<bool, bool>(m_date.month() == m_currentMonth, m_date.year() == m_currentYear);

		m_currentMonth = m_date.month();
		m_currentYear = m_date.year();

		return month_year_change;
	}

	/*std::string GameDate::getCurrentMonth() {
		switch (static_cast<unsigned>(m_date.month())) {
		case 1:
			return "Jan.";
		case 2:
			return "Feb.";
		case 3:
			return "Mar.";
		case 4:
			return "Apr.";
		case 5:
			return "May ";
		case 6:
			return "Jun.";
		case 7:
			return "Jul.";
		case 8:
			return "Aug.";
		case 9:
			return "Sep.";
		case 10:
			return "Nov.";
		case 11:
			return "Oct.";
		case 12:
			return "Dec.";
		default:
			return "unk.";
		}
	}

	int GameDate::getCurrentYear() {
		return static_cast<int>(m_date.year());
	}

	unsigned int GameDate::getCurrentDayInMonth() {
		return static_cast<unsigned int>(m_date.day());
	}*/

	std::chrono::year_month_day GameDate::getDate() {
		return m_date;
	}
}
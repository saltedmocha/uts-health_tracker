#ifndef HTLIB_H

#define HTLIB_H

#include <cstddef>
#include <cstdint>
#include <vector>

namespace ht
{
struct HealthData {
	uint8_t drinkCount, stepCount, sleepHourCount;
};

struct DayData {
	uint8_t day;
	HealthData dailyData;
};

struct WeeklyAverage {
	float drinkCountAverage;
	float stepCountAverage;
	float sleepHourAverage;
};

struct WeeklyData {
	std::vector<DayData> dailyData;
};

void addTodayData(WeeklyData *weekData, DayData todayData);
WeeklyAverage avg(WeeklyData weekData);
} // namespace ht
#endif

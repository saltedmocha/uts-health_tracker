#ifndef HTLIB_H

#define HTLIB_H

#include <cstddef>
#include <cstdint>
#include <vector>
struct HealthData {
	uint8_t drinkCount, stepCount, sleepHourCount;
};

struct DayData {
	char *date;
	uint8_t day;
	HealthData *dailyData;
};

struct WeeklyData {
	std::vector<DayData> dailyData;

	size_t len();
	void addTodayData(DayData todayData);
};

struct WeeklyAverage {
	float drinkCountAverage;
	float stepCountAverage;
	float sleepHourAverage;

	float avg(WeeklyData weeklyData);
};
#endif

#ifndef HTLIB_H

#define HTLIB_H

#include <cstdint>
struct HealthData {
	uint8_t drinkCount, stepCount, sleepHourCount;
};

struct DayData {
	uint8_t day;
	HealthData *dailyData;
};


struct WeeklyData {
	DayData dailyData[7];
};

struct WeeklyAverage {
	float drinkCountAverage;
	float stepCountAverage;
	float sleepHourAverage;

	float getWeeklyAverage(WeeklyData weeklyData);
};
#endif

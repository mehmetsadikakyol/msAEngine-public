#pragma once

#include <string>

class profileRepository
{
	
public:
	
	static void setCountryCode(std::string val);

	static std::string getCountryCode();

	static void setMobileId(std::string val);

	static std::string getMobileId();

	static void setSavePath(std::string val);

	static std::string getSavePath();

	static void setMarketReady(int val);

	static int getMarketReady();

	static void setAdvertisementReady(int index, int val);

	static int getAdvertisementReady(int index);

	static void setDeviceQuality(int val);

	static int getDeviceQuality();

	static void setTime(std::string time);

	static void getTime(int *hour, int *minute, int *second);

	static void setDate(std::string date);

	static void getDate(int *year, int *month, int *day);

	static void update(float dt);

	static void getTimeFromString(std::string time, int *hour, int *minute, int *second);

	static void getDateFromString(std::string date, int *year, int *month, int *day);

	static int getDayDiff(int year1, int month1, int day1, int hour1, int minute1, int second1, int year2, int month2, int day2, int hour2, int minute2, int second2);
};
 

#include "profileRepository.h"
#include "glUtil.h"
#include <iostream>
#include <string>
#include <sstream>
#include <ctime>

#define MAX_ADVERTISEMENT_TYPE 3

std::string gCountryCode;
std::string gMobileId;
std::string gSavePath;

int gDeviceQuality = 0;

int gMarketReady = 0;
int gAdvertisementReady[MAX_ADVERTISEMENT_TYPE] = {0,0,0}; 
std::string gAdvertisementDefs[MAX_ADVERTISEMENT_TYPE] = {"admob inters","chartboost inters","chartboost r_video"}; 

int gHour = 0;
int gMinute = 0;
int gSecond = 0;
float gfSeconds = 0.0f;

int gYear = 0;
int gMonth = 0;
int gDay = 0;

//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profileRepository::setCountryCode(std::string val)
{
	gCountryCode = val;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
std::string profileRepository::getCountryCode()
{
	return gCountryCode;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profileRepository::setMobileId(std::string val)
{
	gMobileId = val;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
std::string profileRepository::getMobileId()
{
	return gMobileId;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profileRepository::setSavePath(std::string val)
{
	gSavePath = val;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
std::string profileRepository::getSavePath()
{
	return gSavePath;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profileRepository::setMarketReady(int val)
{
	gMarketReady = val;
	LOGE("Market Ready");
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
int profileRepository::getMarketReady()
{
	return gMarketReady;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profileRepository::setDeviceQuality(int val)
{
	gDeviceQuality = val;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
int profileRepository::getDeviceQuality()
{
	return gDeviceQuality;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profileRepository::setAdvertisementReady(int index, int val)
{
	gAdvertisementReady[index] = val;
	LOGE("%s Ready", gAdvertisementDefs[index].c_str());
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
int profileRepository::getAdvertisementReady(int index)
{
	return gAdvertisementReady[index];
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profileRepository::getDate(int *year, int *month, int *day)
{
	(*year) = gYear;
	(*month) = gMonth;
	(*day) = gDay;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profileRepository::getDateFromString(std::string date, int *year, int *month, int *day)
{
	std::string yearstr;
	std::string monthstr;
	std::string daystr;

	int currentpos = 0;

	for (int i = 0; i < date.length(); i++)
	{
		if (date[i] != '0' &&
			date[i] != '1' &&
			date[i] != '2' &&
			date[i] != '3' &&
			date[i] != '4' &&
			date[i] != '5' &&
			date[i] != '6' &&
			date[i] != '7' &&
			date[i] != '8' &&
			date[i] != '9' )
		{
			if (currentpos == 0)
			{
				daystr = date.substr(currentpos, i - currentpos);
				currentpos = i + 1;
				continue;
			}
			else
			{
				monthstr = date.substr(currentpos, i - currentpos);
				currentpos = i + 1;

				yearstr = date.substr(currentpos, date.length() - currentpos);
				break;
			}
		}

	}
	std::stringstream syear;
	syear << yearstr;
	syear >> (*year);

	std::stringstream smonth;
	smonth << monthstr;
	smonth >> (*month);

	std::stringstream sday;
	sday << daystr;
	sday >> (*day);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
int profileRepository::getDayDiff(int year1, int month1, int day1, int hour1, int minute1, int second1, int year2, int month2, int day2, int hour2, int minute2, int second2)
{
	struct std::tm a = {second1,minute1,hour1,day1,month1 - 1,year1 - 1900}; /* June 24, 2004 */
    struct std::tm b = {second2,minute2,hour2,day2,month2 - 1,year2 - 1900}; /* July 5, 2004 */
    std::time_t x = std::mktime(&a);
    std::time_t y = std::mktime(&b);

    //LOGE("year 1 %i , x %ld", year1, x);
    //LOGE("year 2 %i , y %ld", year2, y);
    if ( x != (std::time_t)(-1) && y != (std::time_t)(-1) )
    {
        double difference = std::difftime(y, x) /*/ (60 * 60 * 24)*/;
        //LOGE("diff %f ", difference);
		return difference;
    }
    return 0;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profileRepository::setDate(std::string date)
{

	getDateFromString(date, &gYear, &gMonth, &gDay);


	LOGE("msA Date Settled : %i %i %i", gYear, gMonth, gDay);

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profileRepository::getTimeFromString(std::string time, int *hour, int *minute, int *second)
{
	std::string hourstr;
	std::string minstr;
	std::string secstr;

	int currentpos = 0;

	for (int i = 0; i < time.length(); i++)
	{
		if (time[i] != '0' &&
			time[i] != '1' &&
			time[i] != '2' &&
			time[i] != '3' &&
			time[i] != '4' &&
			time[i] != '5' &&
			time[i] != '6' &&
			time[i] != '7' &&
			time[i] != '8' &&
			time[i] != '9' )
		{
			if (currentpos == 0)
			{
				hourstr = time.substr(currentpos, i - currentpos);
				currentpos = i + 1;
				continue;
			}
			else
			{
				minstr = time.substr(currentpos, i - currentpos);
				currentpos = i + 1;

				secstr = time.substr(currentpos, time.length() - currentpos);
				break;
			}
		}

	}
	std::stringstream shour;
	shour << hourstr;
	shour >> (*hour);

	std::stringstream smin;
	smin << minstr;
	smin >> (*minute);

	std::stringstream ssec;
	ssec << secstr;
	ssec >> (*second);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profileRepository::setTime(std::string time)
{
	getTimeFromString(time, &gHour, &gMinute, &gSecond);
	

	gfSeconds = gSecond;
	
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profileRepository::getTime(int *hour, int *minute, int *second)
{
	(*hour) = gHour;
	(*minute) = gMinute;
	(*second) = gSecond;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profileRepository::update(float dt)
{
	gfSeconds += dt;
	gSecond = gfSeconds;
	if (gSecond >= 60)
	{
		gSecond -= 60;
		gfSeconds -= 60.0f;

		gMinute ++;
		if (gMinute >= 60)
		{
			gMinute -= 60;
			gHour ++;
			if (gHour >= 24)
			{
				gHour -= 24;
			}
		}
	}
}

#pragma once

#include <string>

#define MAX_FLAGS 227

class flags{

public:
	
	static void init();

	static int getCountryIndex(std::string  countryCode);

	static std::string getCountry(int index);

};

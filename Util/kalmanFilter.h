#pragma once

#include <vector>


class kalmanFilter
{

public:
	kalmanFilter(double initValue, double q, double r);

	void measurementUpdate();			 

    double update(double measurement);

protected:
	
	double Q; 

	double R;

	double X;
	
	double P;
	
	double K;
};

#include "kalmanFilter.h"


kalmanFilter::kalmanFilter(double initValue, double q, double r)
{
	X = initValue;

	//Q = 0.00001;
	//R = 0.001;

	//Q = 0.022;
	//R = 0.617;

	Q = q;
	R = r;

	X = 0;
	
	P = 1;
	
}

void kalmanFilter::measurementUpdate()
{

	K = (P + Q) / (P + Q + R);

	P = R * (P + Q) / (R + P + Q);

}

double kalmanFilter::update(double measurement)
{

	measurementUpdate();

	X = X + (measurement - X) * K;

	return X;

}

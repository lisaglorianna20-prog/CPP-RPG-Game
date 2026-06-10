#ifndef CIRCLE
#define CIRCLE
#include "Figure.h"

class Circle: public Figure{
private:
	double radious;
public:
	//constructors
	Circle();
	Circle(double r, string d, double u);


	//setter & getter
	void setRadious(double r);
	double getRadious();


	//實作父類別的virtual vunction
	virtual double CompPrice();


	//實作父類別的pure virtual function
	void printInfo();
};
#endif
#ifndef RECTANGLE
#define RECTANGLE
#include "Figure.h"
#include <string>

class Rectangle: public Figure{
private:
	double width;
	double height;
public:
	//constructors
	Rectangle();
	Rectangle(double w, double h, string date, double uprice);

	
	//setter & getter
	void setWidth(double w);
	void setHeight(double h);
	double getWidth();
	double getHeight();


	//實作父類別的virtual function
	virtual double CompPrice();


	//實作父類別的pure virtual function
	void printInfo();

};
#endif

#ifndef FIGURE_H
#define FIGURE_H

#include <string>
using namespace std;

class Figure{
private:
	double area;
	double uprice;
	string date;
public:
	///constructors
	Figure();
	Figure(double _area, double _uprice, string _date);

	///setter
	void setArea(double _area);
	void setUprice(double _uprice);
	void setDate(string _date);

	///getter
	double getArea();
	double getUprice();
	string getDate();

	///overloaded operators
	friend const bool operator <(const Figure& f1, const Figure& f2);
	friend const bool operator >(const Figure& f1, const Figure& f2);
	
	///virtual function
	virtual double CompPrice();


	//pure virtual function
	virtual void printInfo() = 0;
};
#endif
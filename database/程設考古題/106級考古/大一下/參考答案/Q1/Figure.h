#ifndef FIGURE_H
#define FIGURE_H
#include <string>
using namespace std;

class Figure{
private:
	int area;
	double uprice;
	string date;
public:
	///constructors
	Figure();
	Figure(int _area, double _uprice, string _date);

	///setter
	void setArea(int _area);
	void setUprice(double _uprice);
	void setDate(string _date);

	///getter
	int getArea();
	double getUprice();
	string getDate();


	///show
	void show();

	///overloaded operators
	friend const Figure operator +(const Figure& f1, const Figure& f2);
	friend const bool operator <(const Figure& f1, const Figure& f2);
	friend const bool operator >(const Figure& f1, const Figure& f2);
	
	///virtual function
	virtual double CompPrice();
};
#endif
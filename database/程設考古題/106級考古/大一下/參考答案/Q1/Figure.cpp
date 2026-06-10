#include "StdAfx.h"
#include <iostream>
#include <string>
#include "Figure.h"
using namespace std;

///constructors
Figure::Figure(){
	area = 0;
	uprice = 0.0;
	date = "";
}
Figure::Figure(int _area, double _uprice, string _date):area(_area), uprice(_uprice), date(_date){}

///setter
void Figure::setArea(int _area){area = _area;}
void Figure::setUprice(double _uprice){uprice = _uprice;}
void Figure::setDate(string _date){date = _date;}

///getter
int Figure::getArea(){return area;}
double Figure::getUprice(){return uprice;}
string Figure::getDate(){return date;}


///show object info
void Figure::show(){
	cout << "    area: " << getArea() << endl;
	cout << "    uprice: " << getUprice() << endl;
	cout << "    date: " << getDate() << endl;
}



///overloaded operators
const Figure operator +(const Figure& f1, const Figure& f2){
	int newArea = f1.area + f2.area; //area相加
	double avg_uprice = f1.uprice + f2.uprice; //uprice 取平均
	string newDate = "2013/06/24";

	return Figure(newArea, avg_uprice, newDate);
}
const bool operator <(const Figure& f1, const Figure& f2){
	if(f1.area < f2.area)
		return true;
	else 
		return false;
}
const bool operator >(const Figure& f1, const Figure& f2){
	if(f1.area > f2.area)
		return true;
	else 
		return false;
}


///virtual function
double Figure::CompPrice(){
	return area*uprice;
}
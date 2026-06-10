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
Figure::Figure(double _area, double _uprice, string _date):area(_area), uprice(_uprice), date(_date){}

///setter
void Figure::setArea(double _area){area = _area;}
void Figure::setUprice(double _uprice){uprice = _uprice;}
void Figure::setDate(string _date){date = _date;}

///getter
double Figure::getArea(){return area;}
double Figure::getUprice(){return uprice;}
string Figure::getDate(){return date;}


///overloaded operators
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
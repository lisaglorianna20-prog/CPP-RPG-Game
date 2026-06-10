#include "stdafx.h"
#include "Circle.h"
#include "Figure.h"
#include <iostream>
using namespace std;

//constructor
Circle::Circle():Figure(), radious(0.0){}
Circle::Circle(double r, string d, double u):Figure(r*r*3.14, u, d), radious(r){}


//setter & getter
void Circle::setRadious(double r){radious = r;}
double Circle::getRadious(){return radious;}


//virtual function
double Circle::CompPrice(){
	return getArea()*getUprice()*1.4;
}


//pure virtual function
void Circle::printInfo(){
	cout << "radious: " << getRadious() << endl;
	cout << "area: " << getArea() << endl;
	cout << "uprice: " << getUprice() << endl;
	cout << "date: " << getDate() << endl;
}
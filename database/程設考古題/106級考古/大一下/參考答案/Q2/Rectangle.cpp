#include "stdafx.h"
#include "Rectangle.h"
#include "Figure.h"
#include <iostream>
using namespace std;

//constructors
Rectangle::Rectangle(): Figure(), width(0.0), height(0.0){}
Rectangle::Rectangle(double w, double h, string date, double uprice): Figure(w*h, uprice, date), width(w), height(h){}


//setter & getter
void Rectangle::setWidth(double w){width = w;}
void Rectangle::setHeight(double h){height = h;}
double Rectangle::getWidth(){return width;}
double Rectangle::getHeight(){return height;}


//virtual function
double Rectangle::CompPrice(){
	return getArea()*getUprice()*2.1;
}


//pure virture function
void Rectangle::printInfo(){
	cout << "width: " << getWidth() << endl;
	cout << "height: " << getHeight() << endl;
	cout << "area: " << getArea() << endl;
	cout << "uprice: " << getUprice() << endl;
	cout << "date: " << getDate() << endl;
}
// Q2.cpp : 定義主控台應用程式的進入點。
//

#include "stdafx.h"
#include "Figure.h"
#include "Circle.h"
#include "Rectangle.h"
#include <iostream>
using namespace std;

int _tmain(int argc, _TCHAR* argv[])
{
	Figure *cr[4] = {new Circle(15.6, "2009/3/3", 10.8), new Circle(20.8, "2009/2/2", 12.4), 
		new Rectangle(10.4, 8.2, "2009/1/1", 14.2), new Rectangle(12.4, 5.6, "2009/1/2", 18.4)};


	//use loop to print out the info of the 4 objects  & use "late binding" to print price by CompPrice()
	double largest = 0;
	int index = 0;
	for(int i=0; i<4; i++){
		cout << "*cr[" << i << "]:" << endl;
		(*cr[i]).printInfo();
		cout << "price: " << (*cr[i]).CompPrice() << endl;
		cout << endl;

		if((*cr[i]).CompPrice() > largest){
			largest = (*cr[i]).CompPrice();
			index = i;
		}
	}


	//print info of the object with the largest price
	cout << "==========LARGEST==========" << endl;
	(*cr[index]).printInfo();


	system("pause");
	return 0;
}


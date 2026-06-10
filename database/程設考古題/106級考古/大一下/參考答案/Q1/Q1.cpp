// Q1.cpp : 定義主控台應用程式的進入點。
//

#include "stdafx.h"
#include <iostream>
#include <string>
#include "Figure.h"
using namespace std;

template<class T> 
T avegRate(T n1, T n2){
	T avgUprice = (n1+n2) / 2;
	return (avgUprice);
}


int _tmain(int argc, _TCHAR* argv[])
{
	///1. Hard coded Figure objects
	Figure f[4];
	f[0] = Figure(2500, 12.5, "2009/6/6");
	f[1] = Figure(3200, 18.5, "2009/5/5");
	f[2] = Figure(4000, 10.5, "2008/4/4");
	f[3] = f[0] + f[1];


	///2. Output all attributes of the four objects
	for(int i=0; i<sizeof(f)/sizeof(Figure); i++){
		cout << "f[" << i << "]: " << endl;
		f[i].show();
	}


	cout << endl << endl;

	///3.use loop to find and print the largest and the smallest Figure objects.
	Figure largest=Figure(), smallest=Figure(10000, 20.0, "");
	for(int i=0; i<sizeof(f)/sizeof(Figure); i++){
		if(f[i].CompPrice() > largest.CompPrice())
			largest = f[i];
		if(f[i].CompPrice() < smallest.CompPrice())
			smallest = f[i];
	}
	cout << "Largest: " << endl;
	largest.show();
	cout << "smallest: " << endl;
	smallest.show();



	///4. Use template function to compute & output the average unite price of f[0] and f[1]
	cout << avegRate<double>(f[0].getUprice(), f[1].getUprice()) << endl;


	system("pause");
	return 0;
}


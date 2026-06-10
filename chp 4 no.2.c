/*
  Programmer: Lisa glorianna					 Date: 2025/10/26
  Instructor: Chow-Sing Lin						Class: Program Design

*/
#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
int main(void) {
	float wt_lb;	//input - weight
	float ht_in;	//input - height
	float BMI;		//output- Body mass index

	//display and input the value
	printf("Enter your weight=");
	scanf_s("%f", &wt_lb);
	printf("Enter your height=");
	scanf_s("%f", &ht_in);
	//count the BMI
	BMI = 703 * wt_lb / (ht_in * ht_in);
	
	//display message based on Body Mass Index (BMI)						
	if (BMI <= 18.5) {
		printf("underweight.\n", BMI);
	}
	else if (BMI < 24.9) {
		printf("Normal.\n", BMI);
	}
	else if (BMI < 29.9) {
		printf("Overweight\n", BMI);
	}
	else{
		printf("Obese\n", BMI);
	}
	
	return 0;

}
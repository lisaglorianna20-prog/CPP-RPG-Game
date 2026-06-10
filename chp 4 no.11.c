/*
  Programmer: Lisa glorianna					 Date: 2025/10/26
  Instructor: Chow-Sing Lin						Class: Program Design

*/
#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
//bool function
bool within_x_percent(int ref, int data, int x);
int main(void) {
	int subtance; //input - subtance

// display and input the value
	printf("Enter boiling points=>");
	scanf("%d", &subtance);

//display perception of several subtance
	if (within_x_percent(100, subtance, 5)) {
		printf(" water");
	}
	else if (within_x_percent(357, subtance, 5)) {
		printf("Mercury");
	}
	else if (within_x_percent(1187, subtance, 5)) {
		printf("copper");
	}
	else if (within_x_percent(2193, subtance, 5)) {
		printf("silver");
	}
	else if (within_x_percent(2660, subtance, 5)) {
		printf("Gold");
	}
	else {
		printf("subtance unknown");
	}
}
// function returning boolean value
bool within_x_percent(int ref, int data, int x) {
	bool value;
	if (ref - (x / 100.0) * ref <= data && (ref + (x / 100.0) * ref)>= data) {
		value = true;
	}
	else {
		value = false;

	}
	return (value);
 }


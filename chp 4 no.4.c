/*
  Programmer: Lisa glorianna					 Date: 2025/10/26
  Instructor: Chow-Sing Lin						Class: Program Design

*/
#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
int main(void) {
	char color;	//input-color
	// display and input the value
	printf("Enter the first letter of the given colors => ");
	scanf("%c", &color);
	//Display first character followed by compresseed-gas cylinder
	switch (color) {
	case 'O':
	case 'o':
		printf("ammonia");
		break;
	case 'B':
	case 'b':
		printf("carbon monoxide");
		break;
	case 'Y':
	case 'y':
		printf("hydrogen");
		break;
	case 'G':
	case 'g':
		printf("oxygen");
		break;

	default:
		printf("invalid letter");
	}

	return 0;

}
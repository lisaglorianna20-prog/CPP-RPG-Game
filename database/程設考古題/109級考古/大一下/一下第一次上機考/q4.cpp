#include <iostream>
using namespace std;

const double MileToKilometer = 1.61;	/* one mile is approximately 1.61 kilometers	*/
const int SecPerHour = 3600;			/* one hour is 3600 seconds						*/

double ConvertToMPH(int min, int sec);
double ConvertToMPH(double KPH);

int main() {
	int inp = 0;		/* store the number that user input				*/
	int min = 0;		/* store the number of minute that user input	*/
	int sec = 0;		/* store the number of second that user input	*/
	double KPH = 0.0;	/* store the KPH that user input				*/

	/* prompt user to decide a method to compute MPH or exit this program */
	while (true) {
		cout << "Input a number to decide what you want to do.\n";
		cout << "1. Input minutes and seconds per mile to get MPH.\n";
		cout << "2. Input KPH to get MPH.\n";
		cout << "3. exit this program.\n";
		cin >> inp;

		/* accroiding the user input to decide to compute MPH or exit the program
		   prompt user to input again if he/she input the other numbers				*/
		switch (inp) {
			case 1:
				cout << "Input minutes.\n";
				cin >> min;
				cout << "Input seconds.\n";
				cin >> sec;
				cout << "MPH is " << ConvertToMPH(min, sec) << ".\n\n";
				break;
			case 2:
				cout << "Input KPH.\n";
				cin >> KPH;
				cout << "MPH is " << ConvertToMPH(KPH) << ".\n\n";
				break;
			case 3:
				system("pause");
				return 0;
			default:
				cout << "Please input again.\n\n";
		}
	}
}

/* compute the MPH by time per mile and return it */
double ConvertToMPH(int min, int sec) {
	double time = min * 60 + sec;

	return SecPerHour / time;
}

/* compute the MPH by KPH and return it */
double ConvertToMPH(double KPH) {
	return KPH / MileToKilometer;
}
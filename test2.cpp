#include <iostream>
using namespace std;

class Temperature {
private:
    double kelvin;

public:
    void setTempKelvin(double k) {
        kelvin = k;
    }

    void setTempCelsius(double c) {
        kelvin = c + 273.15;
    }

    void setTempFahrenheit(double f) {
        kelvin = (5.0 / 9) * (f - 32) + 273.15;
    }

    double getTempKelvin() const {
        return kelvin;
    }

    double getTempCelsius() const {
        return kelvin - 273.15;
    }

    double getTempFahrenheit() const {
        return (9.0 / 5) * (kelvin - 273.15) + 32;
    }
};

int main() {
    Temperature t;

    double input;

    // Input 1
    cout << "Enter temperature in Celsius: ";
    cin >> input;
    t.setTempCelsius(input);

    cout << "\nTemperature in Celsius: " << t.getTempCelsius() << endl;
    cout << "Temperature in Kelvin: " << t.getTempKelvin() << endl;
    cout << "Temperature in Fahrenheit: " << t.getTempFahrenheit() << endl;

    // Input 2
    cout << "\nEnter temperature in Celsius: ";
    cin >> input;
    t.setTempCelsius(input);

    cout << "\nTemperature in Celsius: " << t.getTempCelsius() << endl;
    cout << "Temperature in Kelvin: " << t.getTempKelvin() << endl;
    cout << "Temperature in Fahrenheit: " << t.getTempFahrenheit() << endl;

    // Input 3
    cout << "\nEnter temperature in Celsius: ";
    cin >> input;
    t.setTempCelsius(input);

    cout << "\nTemperature in Celsius: " << t.getTempCelsius() << endl;
    cout << "Temperature in Kelvin: " << t.getTempKelvin() << endl;
    cout << "Temperature in Fahrenheit: " << t.getTempFahrenheit() << endl;

    return 0;
}
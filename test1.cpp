#include <iostream>
using namespace std;

class Money {
private:
    int dollars;
    int cents;

public:
    // Constructor
    Money(int d = 0, int c = 0) {
        setMoney(d, c);
    }

    // Mutator
    void setMoney(int d, int c) {
        dollars = d;
        cents = c;

        // Normalisasi cents
        if (cents >= 100) {
            dollars += cents / 100;
            cents = cents % 100;
        }
    }

    // Accessors
    int getDollars() const {
        return dollars;
    }

    int getCents() const {
        return cents;
    }

    // Convert ke double
    double getAmount() const {
        return dollars + cents / 100.0;
    }

    void display() const {
        cout << "$" << dollars << ".";
        if (cents < 10) cout << "0";
        cout << cents << endl;
    }
};

int main() {
    int d1, c1, d2, c2;

    // Input object pertama
    cout << "Masukkan uang pertama (dollars cents): ";
    cin >> d1 >> c1;

    // Input object kedua
    cout << "Masukkan uang kedua (dollars cents): ";
    cin >> d2 >> c2;

    // Buat object
    Money m1(d1, c1);
    Money m2(d2, c2);

    // Output
    cout << "\nMoney 1: ";
    m1.display();

    cout << "Money 2: ";
    m2.display();

    cout << "\nMoney 1 (double): " << m1.getAmount() << endl;
    cout << "Money 2 (double): " << m2.getAmount() << endl;

    return 0;
}
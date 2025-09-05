#include <iostream>
#include "Calculator.h"
using namespace std;

const double PI = 3.14159265358979323846;

// ---------- Basic Operations ----------
double Calculator::add(double a, double b) { return a + b; }
double Calculator::subtract(double a, double b) { return a - b; }
double Calculator::multiply(double a, double b) { return a * b; }
double Calculator::divide(double a, double b) { return (b != 0) ? a / b : 0; }

// ---------- Factorial ----------
long long Calculator::factorial(int n) {
    if (n < 0) return -1;
    long long result = 1;
    for (int i = 1; i <= n; i++) result *= i;
    return result;
}

// ---------- Power ----------
double Calculator::power(double base, int exp) {
    double result = 1;
    for (int i = 0; i < (exp > 0 ? exp : -exp); i++) result *= base;
    return exp < 0 ? 1.0 / result : result;
}

// ---------- Square Root (Newton-Raphson) ----------
double Calculator::sqrt(double num) {
    if (num < 0) return -1; // error
    double guess = num / 2.0;
    for (int i = 0; i < 20; i++) {
        guess = (guess + num / guess) / 2.0;
    }
    return guess;
}

// ---------- Natural Logarithm (Taylor series) ----------
double Calculator::log(double x) {
    if (x <= 0) return -1; // error
    double y = (x - 1) / (x + 1);
    double result = 0;
    for (int n = 1; n < 100; n += 2) {
        result += (1.0 / n) * power(y, n);
    }
    return 2 * result;
}

// ---------- Trigonometric Functions (Taylor series) ----------
double Calculator::sin(double x) {
    // Normalize angle to [-PI, PI]
    while (x > PI) x -= 2 * PI;
    while (x < -PI) x += 2 * PI;

    double result = 0;
    for (int n = 0; n < 10; n++) {
        double term = power(-1, n) * power(x, 2 * n + 1) / factorial(2 * n + 1);
        result += term;
    }
    return result;
}

double Calculator::cos(double x) {
    // Normalize angle to [-PI, PI]
    while (x > PI) x -= 2 * PI;
    while (x < -PI) x += 2 * PI;

    double result = 0;
    for (int n = 0; n < 10; n++) {
        double term = power(-1, n) * power(x, 2 * n) / factorial(2 * n);
        result += term;
    }
    return result;
}

double Calculator::tan(double x) {
    double c = cos(x);
    if (c == 0) return 1e9; // approx infinity
    return sin(x) / c;
}

// ---------- Menu ----------
void Calculator::showMenu() {
    cout << "\n==== Scientific Calculator (No Libraries) ====\n";
    cout << "1. Addition\n";
    cout << "2. Subtraction\n";
    cout << "3. Multiplication\n";
    cout << "4. Division\n";
    cout << "5. Power (x^y)\n";
    cout << "6. Square Root\n";
    cout << "7. Logarithm (base e)\n";
    cout << "8. Sine\n";
    cout << "9. Cosine\n";
    cout << "10. Tangent\n";
    cout << "11. Factorial\n";
    cout << "0. Exit\n";
    cout << "Choose an option: ";
}

// ---------- Perform Operation ----------
void Calculator::performOperation(int choice) {
    double num1, num2;
    int n;

    switch(choice) {
        case 1:
            cout << "Enter two numbers: "; 
            cin >> num1 >> num2;
            cout << "Result: " << add(num1, num2) << endl;
            break;
        case 2:
            cout << "Enter two numbers: "; 
            cin >> num1 >> num2;
            cout << "Result: " << subtract(num1, num2) << endl;
            break;
        case 3:
            cout << "Enter two numbers: "; 
            cin >> num1 >> num2;
            cout << "Result: " << multiply(num1, num2) << endl;
            break;
        case 4:
            cout << "Enter two numbers: "; 
            cin >> num1 >> num2;
            if (num2 != 0) cout << "Result: " << divide(num1, num2) << endl;
            else cout << "Error! Division by zero.\n";
            break;
        case 5:
            cout << "Enter base and exponent: "; 
            cin >> num1 >> n;
            cout << "Result: " << power(num1, n) << endl;
            break;
        case 6:
            cout << "Enter number: "; 
            cin >> num1;
            if (num1 >= 0) cout << "Result: " << sqrt(num1) << endl;
            else cout << "Error! Negative number.\n";
            break;
        case 7:
            cout << "Enter number: "; 
            cin >> num1;
            if (num1 > 0) cout << "Result: " << log(num1) << endl;
            else cout << "Error! Log undefined.\n";
            break;
        case 8:
            cout << "Enter angle (radians): "; 
            cin >> num1;
            cout << "Result: " << sin(num1) << endl;
            break;
        case 9:
            cout << "Enter angle (radians): "; 
            cin >> num1;
            cout << "Result: " << cos(num1) << endl;
            break;
        case 10:
            cout << "Enter angle (radians): "; 
            cin >> num1;
            cout << "Result: " << tan(num1) << endl;
            break;
        case 11:
            cout << "Enter integer: "; cin >> n;
            if (n >= 0) cout << "Result: " << factorial(n) << endl;
            else cout << "Error! Negative factorial undefined.\n";
            break;
        case 0:
            cout << "Exiting... Goodbye!\n";
            break;
        default:
            cout << "Invalid choice! Try again.\n";
    }
}

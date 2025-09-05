#include "Calculator.h"
#include <iostream.h>
using namespace std;

int main() {
    Calculator calc;
    int choice;

    do {
        calc.showMenu();
        cin >> choice;
        calc.performOperation(choice);
    } while (choice != 0);

    return 0;
}

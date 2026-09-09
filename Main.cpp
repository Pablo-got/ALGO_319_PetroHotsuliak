//Завдання Begin 11
#include <iostream>
#include <cmath> // Бібліотека для математичних функцій 

using namespace std;

int main() {
    // Декларація змінних дійсного типу (double)
    double L, R, S;
    const double PI = 3.14; // Константа Пі 

    // Повідомлення про початок виконання завдання
    cout << "Task Begin11" << endl;

    // 1. Запрошення до введення та зчитування даних
    cout << "Enter circle length L: ";
    cin >> L;

    // 2. Обчислення за формулами: R = L / (2 * PI) та S = PI * R^2
    R = L / (2 * PI);
    S = PI * pow(R, 2); // pow(R, 2) підносить зміну R до 2-го степеня

    // 3. Виведення обчислених результатів у консоль
    cout << "Radius R = " << R << endl;
    cout << "Area S = " << S << endl;

    return 0; // Завершення роботи програми
}

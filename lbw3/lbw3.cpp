// Лабораторна робота №3. Реалізація алгоритмів з розгалуженням мовою С++
// Виконав: Гоцуляк Петро, група 319, варіант 9
// Завдання 1: If21, If38; Завдання 2: фігура, варіант 25; Завдання 3: меню
#include <iostream>
#include <limits>
using namespace std;

// Очищення потоку введення після помилки (щоб меню працювало далі)
void clear_input();

// If21. Дано цілочисельні координати точки на площині. Якщо точка
// збігається з початком координат, то вивести 0. Якщо точка не збігається
// з початком координат, але лежить на осі OX або OY, то вивести відповідно
// 1 або 2.
// Якщо точка не лежить на координатних осях, то вивести 3.
void task_if21();  // завдання 1.1, декларація функції

// If38. Для заданого дійсного x знайти значення функції r цілого типу:
// r(x) = x^2 - 4, якщо x < -2;  x, якщо -2 <= x <= 2;  4, якщо x > 2.
void task_if38();  // завдання 1.2, декларація функції

// Дано координати точки на площині (x, y). Визначити, чи потрапляє точка
// у фігуру заданого кольору (варіант 25, помаранчева область) і вивести
// відповідне повідомлення.
void task_geom25();  // завдання 2, декларація функції

int main() {
    int menu;  // номер обраного пункту меню
    do {
        cout << endl << "========== MENU ==========" << endl;
        cout << "1 - If21 (point on axes)" << endl;
        cout << "2 - If38 (function r(x))" << endl;
        cout << "3 - Figure, variant 25" << endl;
        cout << "0 - Exit" << endl;
        cout << "Task number: ";
        cin >> menu;
        if (!cin) {                    // введено не ціле число
            clear_input();
            menu = -1;                 // свідомо неіснуючий пункт меню
        }
        // перемикання між завданнями
        switch (menu) {
            case 1: task_if21(); break;     // Завдання 1, задача If21
            case 2: task_if38(); break;     // Завдання 1, задача If38
            case 3: task_geom25(); break;   // Завдання 2
            case 0: cout << "Exit." << endl; break;
            default:                                 // помилковий вибір
                cout << "Wrong task! (Only 0, 1, 2, 3)" << endl;
        }
    } while (menu != 0);               // повтор, доки не обрано вихід
    return 0;
}

// Очищення стану та буфера потоку cin
void clear_input() {
    cin.clear();                        // скидання прапорця помилки
    cin.ignore(numeric_limits<streamsize>::max(), '\n');  // пропуск рядка
}

// Завдання 1.1, реалізація If21
void task_if21() {
    int x, y;  // цілочисельні координати точки
    cout << "************* If 21 *************" << endl;
    cout << "Integer coordinates x y: ";
    cin >> x >> y;
    if (!cin) {                        // перевірка коректності введення
        cout << "Wrong input! Integers expected." << endl;
        clear_input();
        return;
    }
    int result;                        // код положення точки
    if (x == 0 && y == 0)              // точка у початку координат
        result = 0;
    else if (y == 0)                   // точка на осі OX
        result = 1;
    else if (x == 0)                   // точка на осі OY
        result = 2;
    else                               // точка не на осях
        result = 3;
    cout << "Result: " << result << endl;
}

// Завдання 1.2, реалізація If38
void task_if38() {
    double x;  // аргумент функції
    cout << "************* If 38 *************" << endl;
    cout << "Real number x: ";
    cin >> x;
    if (!cin) {                        // перевірка коректності введення
        cout << "Wrong input! Real number expected." << endl;
        clear_input();
        return;
    }
    int r;                             // значення функції (int за умовою)
    if (x < -2)                        // перша гілка: x < -2
        r = static_cast<int>(x * x - 4);
    else if (x <= 2)                   // друга гілка: -2 <= x <= 2
        r = static_cast<int>(x);
    else                               // третя гілка: x > 2
        r = 4;
    cout << "r(" << x << ") = " << r << endl;
}

// Завдання 2, реалізація: фігура варіанту 25
// Квадрат зі стороною a і коло радіуса r з центром у початку координат.
// Область 25 = чверть круга у III чверті
//            + трикутник у IV чверті між віссю OX і діагоналлю y = -x,
//              розташований поза колом.
void task_geom25() {
    double a, r;  // сторона квадрата і радіус кола
    double x, y;  // координати точки
    cout << "********* Figure, variant 25 *********" << endl;
    cout << "Square side a and circle radius r: ";
    cin >> a >> r;
    // коло має бути всередині квадрата: 0 < r <= a/2
    if (!cin || a <= 0 || r <= 0 || r > a / 2) {
        cout << "Wrong data! Need a > 0 and 0 < r <= a/2." << endl;
        clear_input();
        return;
    }
    cout << "Point coordinates x y: ";
    cin >> x >> y;
    if (!cin) {                        // перевірка, що введено числа
        cout << "Wrong data! Numbers expected." << endl;
        clear_input();
        return;
    }
    double d2 = x * x + y * y;         // квадрат відстані до центру кола

    // частина 1: чверть круга у III чверті
    bool inCircleQ3 = x <= 0 && y <= 0 && d2 <= r * r;
    // частина 2: трикутник у IV чверті (0 >= y >= -x, x <= a/2) поза колом
    bool inTriangleQ4 = y <= 0 && y >= -x && x <= a / 2 && d2 >= r * r;

    if (inCircleQ3 || inTriangleQ4)
        cout << "The point belongs to the orange area." << endl;
    else
        cout << "The point does NOT belong to the orange area." << endl;
}

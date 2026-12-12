// Лабораторна робота №4. Структурування програм з використанням функцій
// Виконав: Гоцуляк Петро, група 319, варіант 9
// Завдання 1: Proc41, Proc9; Завдання 2: Integer22; Завдання 3: меню
#include <iostream>
#include <limits>
using namespace std;

// ===================== ОГОЛОШЕННЯ ФУНКЦІЙ =====================

// Очищення потоку введення після помилки (щоб меню працювало далі)
void clear_input();

// Proc41. Функція DegToRad(D) дійсного типу знаходить величину кута в
// радіанах за його величиною D у градусах (0 <= D < 360).
// Співвідношення: 180 градусів = pi радіан, pi = 3.14.
// pD - вхідний параметр (передається за значенням)
double DegToRad(double pD);

// Proc9. Процедура AddLeftDigit(D, K) додає до цілого додатного числа K
// зліва цифру D (1 <= D <= 9, 0 < K < 1000).
// pD - вхідний параметр (за значенням),
// pK - вхідний і вихідний параметр (за посиланням)
void AddLeftDigit(int pD, int &pK);

// Integer22. Введення N (секунд з початку доби) з перевіркою коректності.
// pN - вихідний параметр (за посиланням); повертає true, якщо дані
// некоректні
bool in_N(int &pN);

// Integer22. Підрахунок кількості секунд з початку останньої години
int sec_from_hour(int pN);

// Integer22. Виведення результату в консоль
void out_res(int pr);

// Процедури завдань (функції без параметрів)
void task_proc41();  // завдання 1.1: переведення п'яти кутів у радіани
void task_proc9();   // завдання 1.2: додавання цифр D1 і D2 зліва до K
void task_int22();   // завдання 2: задача Integer22 цілком

// ============================ MAIN ============================
int main() {
    int menu;  // номер обраного пункту меню
    do {
        cout << endl << "========== MENU ==========" << endl;
        cout << "1 - Proc41 (DegToRad)" << endl;
        cout << "2 - Proc9 (AddLeftDigit)" << endl;
        cout << "3 - Integer22" << endl;
        cout << "0 - Exit" << endl;
        cout << "Task number: ";
        cin >> menu;
        if (!cin) {                    // введено не ціле число
            clear_input();
            menu = -1;                 // свідомо неіснуючий пункт меню
        }
        // перемикання між завданнями
        switch (menu) {
            case 1: task_proc41(); break;   // Завдання 1, задача Proc41
            case 2: task_proc9(); break;    // Завдання 1, задача Proc9
            case 3: task_int22(); break;    // Завдання 2, задача Integer22
            case 0: cout << "Exit." << endl; break;
            default:                        // помилковий вибір
                cout << "Wrong task! (Only 0, 1, 2, 3)" << endl;
        }
    } while (menu != 0);               // повтор, доки не обрано вихід
    return 0;
}

// ===================== ВИЗНАЧЕННЯ ФУНКЦІЙ =====================

// Очищення стану та буфера потоку cin
void clear_input() {
    cin.clear();                        // скидання прапорця помилки
    cin.ignore(numeric_limits<streamsize>::max(), '\n');  // пропуск рядка
}

// ---------------------- Завдання 1: Proc41 ----------------------
double DegToRad(double pD) {
    const double PI = 3.14;             // значення pi за умовою задачі
    return pD * PI / 180;               // 180 градусів = pi радіан
}

void task_proc41() {
    double d1, d2, d3, d4, d5;          // п'ять кутів у градусах
    cout << "************* Proc 41 *************" << endl;
    cout << "Five angles in degrees [0; 360): ";
    cin >> d1 >> d2 >> d3 >> d4 >> d5;
    if (!cin) {                         // перевірка, що введено числа
        cout << "Wrong input! Real numbers expected." << endl;
        clear_input();
        return;
    }
    // перевірка діапазону 0 <= D < 360 для кожного кута
    if (d1 < 0 || d1 >= 360 || d2 < 0 || d2 >= 360 || d3 < 0 || d3 >= 360 ||
        d4 < 0 || d4 >= 360 || d5 < 0 || d5 >= 360) {
        cout << "Wrong data! Angles must be in [0; 360)." << endl;
        return;
    }
    // п'ять викликів функції без використання циклу
    cout << d1 << " deg = " << DegToRad(d1) << " rad" << endl;
    cout << d2 << " deg = " << DegToRad(d2) << " rad" << endl;
    cout << d3 << " deg = " << DegToRad(d3) << " rad" << endl;
    cout << d4 << " deg = " << DegToRad(d4) << " rad" << endl;
    cout << d5 << " deg = " << DegToRad(d5) << " rad" << endl;
}

// ---------------------- Завдання 1: Proc9 -----------------------
void AddLeftDigit(int pD, int &pK) {
    // множник - 10 у степені (кількість цифр pK); без циклів
    if (pK < 10)                        // одна цифра
        pK = pD * 10 + pK;
    else if (pK < 100)                  // дві цифри
        pK = pD * 100 + pK;
    else if (pK < 1000)                 // три цифри
        pK = pD * 1000 + pK;
    else                                // після першого додавання K може
        pK = pD * 10000 + pK;           // стати чотиризначним
}

void task_proc9() {
    int K, D1, D2;                      // число та дві цифри
    cout << "************* Proc 9 *************" << endl;
    cout << "K (0 < K < 1000): ";
    cin >> K;
    cout << "Digits D1 D2 (1..9): ";
    cin >> D1 >> D2;
    if (!cin) {                         // перевірка, що введено цілі числа
        cout << "Wrong input! Integers expected." << endl;
        clear_input();
        return;
    }
    if (K <= 0 || K >= 1000 || D1 < 1 || D1 > 9 || D2 < 1 || D2 > 9) {
        cout << "Wrong data! Need 0 < K < 1000 and 1 <= D <= 9." << endl;
        return;
    }
    AddLeftDigit(D1, K);                // перший виклик: додаємо D1
    cout << "After adding D1: K = " << K << endl;
    AddLeftDigit(D2, K);                // другий виклик: додаємо D2
    cout << "After adding D2: K = " << K << endl;
}

// -------------------- Завдання 2: Integer22 ---------------------
void task_int22() {
    int N;                              // секунди з початку доби
    if (in_N(N))                        // некоректні дані
        cout << "Wrong data! N must be an integer in [0; 86400)." << endl;
    else
        out_res(sec_from_hour(N));      // підрахунок і виведення
}

bool in_N(int &pN) {
    cout << "************* Integer 22 *************" << endl;
    cout << "N (seconds since midnight): ";
    cin >> pN;
    if (!cin) {                         // помилка консольного введення
        clear_input();
        return true;
    }
    // у добі 24 * 3600 = 86400 секунд, тому 0 <= N < 86400
    return pN < 0 || pN >= 86400;
}

int sec_from_hour(int pN) {
    return pN % 3600;                   // в одній годині 3600 секунд
}

void out_res(int pr) {
    cout << "Seconds since the start of the last hour: " << pr << endl;
}

// Лабораторна робота №5. Реалізація циклічних алгоритмів мовою С++
// Виконав: Гоцуляк Петро, група 319, варіант 9
// Завдання 1: фігура 25; Завдання 2: ряд 5; Завдання 3: збіжність 4;
// Завдання 4: меню і функції введення з перевіркою
#include <iostream>
#include <cmath>
#include <limits>
#include <iomanip>
using namespace std;

// ===================== ОГОЛОШЕННЯ ФУНКЦІЙ =====================

// Очищення потоку введення після помилки
void clear_input();

// Введення цілого числа з консолі. Запит повторюється, доки користувач
// не введе ціле число з діапазону [pMin; pMax]. Повертає коректне значення.
int read_int(const char *pMsg, int pMin, int pMax);

// Введення дійсного числа з консолі. Запит повторюється, доки користувач
// не введе число з інтервалу (pMin; pMax). Повертає коректне значення.
double read_double(const char *pMsg, double pMin, double pMax);

// Завдання 1. Дано n точок (xi, yi). Визначити кількість точок, що
// потрапляють у фігуру варіанту 25 (помаранчева область): чверть круга
// радіуса r у III чверті + трикутник у IV чверті між віссю OX і
// діагоналлю y = -x, розташований поза колом (a - сторона квадрата).
void task_figure25();

// Завдання 2. Ряд 5: P = добуток (sin^i x + 1/sqrt(x)), i = 0..n,
// 0 < x < 10.
// Варіант непарний, тому виводиться значення кожного четвертого елемента.
void task_series5();

// Завдання 3. Збіжність 4: сума n^3 / 2^(n+1), n = 1, 2, ...
// Цикл триває, доки e <= |un| <= g.
void task_conv4();

// ============================ MAIN ============================
int main() {
    int menu;  // номер обраного пункту меню
    do {
        cout << endl << "========== MENU ==========" << endl;
        cout << "1 - Figure 25 (points in area)" << endl;
        cout << "2 - Series 5 (product)" << endl;
        cout << "3 - Convergence 4" << endl;
        cout << "0 - Exit" << endl;
        cout << "Task number: ";
        cin >> menu;
        if (!cin) {                    // введено не ціле число
            clear_input();
            menu = -1;                 // свідомо неіснуючий пункт меню
        }
        switch (menu) {
            case 1: task_figure25(); break;   // Завдання 1
            case 2: task_series5(); break;    // Завдання 2
            case 3: task_conv4(); break;      // Завдання 3
            case 0: cout << "Exit." << endl; break;
            default:                          // помилковий вибір
                cout << "Wrong task! (Only 0, 1, 2, 3)" << endl;
        }
    } while (menu != 0);               // повтор, доки не обрано вихід
    return 0;
}

// ===================== ВИЗНАЧЕННЯ ФУНКЦІЙ =====================

void clear_input() {
    cin.clear();                                       // скидання помилки
    cin.ignore(numeric_limits<streamsize>::max(), '\n');  // пропуск рядка
}

int read_int(const char *pMsg, int pMin, int pMax) {
    int v;                              // введене значення
    while (true) {                      // повтор, доки не буде коректно
        cout << pMsg;
        cin >> v;
        if (!cin) {                     // введено не число
            clear_input();
            cout << "Wrong input! Integer expected." << endl;
        } else if (v < pMin || v > pMax) {   // число поза діапазоном
            cout << "Wrong data! Need " << pMin << " <= value <= "
                 << pMax << "." << endl;
        } else
            return v;                   // коректне значення - вихід
    }
}

double read_double(const char *pMsg, double pMin, double pMax) {
    double v;                           // введене значення
    while (true) {                      // повтор, доки не буде коректно
        cout << pMsg;
        cin >> v;
        if (!cin) {                     // введено не число
            clear_input();
            cout << "Wrong input! Number expected." << endl;
        } else if (v <= pMin || v >= pMax) { // число поза інтервалом
            cout << "Wrong data! Need " << pMin << " < value < "
                 << pMax << "." << endl;
        } else
            return v;                   // коректне значення - вихід
    }
}

// ---------------------- Завдання 1 ----------------------
void task_figure25() {
    double a, r;                        // сторона квадрата і радіус кола
    double x, y;                        // координати поточної точки
    int n;                              // кількість точок
    int count = 0;                      // кількість точок у фігурі
    cout << "********* Figure 25 *********" << endl;
    a = read_double("Square side a (0 < a < 100): ", 0, 100);
    // коло лежить усередині квадрата: 0 < r < a/2
    r = read_double("Circle radius r (0 < r < a/2): ", 0, a / 2);
    n = read_int("Number of points n (1..20): ", 1, 20);
    // цикл з параметром: по одній ітерації на кожну точку
    for (int i = 1; i <= n; i++) {
        cout << "Point " << i << ":" << endl;
        x = read_double("  x (|x| < 100): ", -100, 100);
        y = read_double("  y (|y| < 100): ", -100, 100);
        double d2 = x * x + y * y;      // квадрат відстані до центру кола
        // частина 1: чверть круга у III чверті
        bool inCircleQ3 = x <= 0 && y <= 0 && d2 <= r * r;
        // частина 2: трикутник у IV чверті (0 >= y >= -x, x <= a/2)
        // поза колом
        bool inTriangleQ4 = y <= 0 && y >= -x && x <= a / 2 && d2 >= r * r;
        if (inCircleQ3 || inTriangleQ4) {
            count++;                    // точка у фігурі
            cout << "  -> inside" << endl;
        } else
            cout << "  -> outside" << endl;
    }
    cout << "Points inside the orange area: " << count
         << " of " << n << endl;
}

// ---------------------- Завдання 2 ----------------------
void task_series5() {
    double x;                           // аргумент
    int n;                              // верхня межа індексу
    double p = 1;                       // добуток (початкове значення 1)
    double sinPow = 1;                  // sin^i x, для i = 0 дорівнює 1
    cout << "********* Series 5 *********" << endl;
    x = read_double("x (0 < x < 10): ", 0, 10);
    n = read_int("n (1..50): ", 1, 50);
    double add = 1 / sqrt(x);           // 1/sqrt(x) не залежить від i
    // цикл з параметром по i = 0..n
    for (int i = 0; i <= n; i++) {
        double elem = sinPow + add;     // i-й елемент: sin^i x + 1/sqrt(x)
        p *= elem;                      // накопичення добутку
        // номер елемента k = i + 1; виводимо кожен четвертий (4, 8, ...)
        if ((i + 1) % 4 == 0)
            cout << "Element " << i + 1 << " (i = " << i << "): "
                 << elem << endl;
        sinPow *= sin(x);               // sin^(i+1) x для наступного кроку
    }
    cout << "Product P = " << p << endl;
}

// ---------------------- Завдання 3 ----------------------
void task_conv4() {
    const double e = 1E-6;              // мале число: ряд збігається
    const double g = 1E+5;              // велике число: ряд розбігається
    double u, sum = 0;                  // поточний елемент і сума
    int n = 1;                          // номер елемента
    cout << "********* Convergence 4 *********" << endl;
    cout << "Series: sum of n^3 / 2^(n+1), e = " << e
         << ", g = " << g << endl;
    cout << fixed << setprecision(15);  // 15 знаків після точки
    u = pow(n, 3) / pow(2, n + 1);      // перший елемент
    // цикл з передумовою: поки елемент не став ні малим, ні великим
    while (fabs(u) >= e && fabs(u) <= g) {
        sum += u;                       // накопичення суми
        cout << "n = " << setw(2) << n << "  u = " << u
             << "  sum = " << sum << endl;
        n++;
        u = pow(n, 3) / pow(2, n + 1);  // наступний елемент
    }
    if (fabs(u) < e)
        cout << "|u| < e: the series CONVERGES, sum = " << sum << endl;
    else
        cout << "|u| > g: the series DIVERGES" << endl;
    cout.unsetf(ios::fixed);            // повернення звичайного формату
    cout << setprecision(6);
}

#include <iostream>
#include <string>
#include <limits>
using namespace std;

const int N = 50;          // максимальний розмір вихідного масиву
const int N_MAX = 2 * N;   // місткість масиву для Array107 (після потроєння)

// Очищення потоку введення після помилки
void clear_input() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Введення цілого числа в межах [min_v; max_v]
int input_int_range(const string& prompt, int min_v, int max_v) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value < min_v || value > max_v) {
            clear_input();
            cout << "Error! Enter an integer from " << min_v
                 << " to " << max_v << "!" << endl;
        } else {
            return value;
        }
    }
}

// Введення дійсного числа
double input_double(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            clear_input();
            cout << "Error! Enter a number!" << endl;
        } else {
            return value;
        }
    }
}

// Введення елементів масиву (розмір n уже відомий)
void input_array(double in_arr[], const int in_n, const string& name) {
    for (int i = 0; i < in_n; i++) {
        in_arr[i] = input_double(name + "[" + to_string(i + 1) + "] = ");
    }
}

// Виведення масиву
void output_array(const double out_arr[], const int out_n,
                  const string& name) {
    cout << name << ": ";
    for (int i = 0; i < out_n; i++) {
        cout << out_arr[i] << " ";
    }
    cout << endl;
}

// Обмін вмістом двох масивів однакового розміру (без допоміжного масиву)
void swap_arrays(double a[], double b[], const int n) {
    for (int i = 0; i < n; i++) {
        double temp = a[i];   // одна змінна, а не масив
        a[i] = b[i];
        b[i] = temp;
    }
}

// Потроєння елементів з непарними номерами (1, 3, ...)
// Обробка йде з кінця, щоб не затерти ще не оброблені елементи.
// Повертає новий розмір масиву.
int triple_odd_numbers(double arr[], const int n) {
    int new_n = n + 2 * ((n + 1) / 2);   // кількість непарних номерів = (n+1)/2
    int j = new_n - 1;                    // позиція запису з кінця
    for (int i = n - 1; i >= 0; i--) {
        // індекс i парний -> номер i+1 непарний -> 3 копії, інакше 1
        int copies = 1 + 2 * ((i + 1) % 2);   // без умовного оператора
        for (int c = 0; c < copies; c++) {
            arr[j] = arr[i];
            j--;
        }
    }
    return new_n;
}

// Завдання 1 (Array51).
// Дано масиви A і B однакового розміру N. Поміняти місцями
// їх вміст і вивести спочатку елементи перетвореного масиву A,
// а потім - елементи перетвореного масиву B.
void task_array51() {
    double a[N], b[N];   // масиви A і B
    int n;               // фактичний розмір
    n = input_int_range("Size N (2..50): ", 2, N);
    input_array(a, n, "A");
    input_array(b, n, "B");
    cout << "Source arrays:" << endl;
    output_array(a, n, "A");
    output_array(b, n, "B");
    swap_arrays(a, b, n);
    cout << "After swap:" << endl;
    output_array(a, n, "A");
    output_array(b, n, "B");
}

// Завдання 2 (Array107).
// Дано масив розміру N. Потроїти в ньому входження всіх
// елементів з непарними номерами (1, 3, ...).
// Умовний оператор в циклі не використовувати.
void task_array107() {
    double arr[N_MAX];   // запас місця під потроєння
    int n;               // фактичний розмір
    n = input_int_range("Size N (2..50): ", 2, N);
    input_array(arr, n, "A");
    output_array(arr, n, "Source array");
    n = triple_odd_numbers(arr, n);
    output_array(arr, n, "Result array");
    cout << "New size: " << n << endl;
}

int main() {
    int choice;
    do {
        cout << endl << "===== MENU =====" << endl;
        cout << "1 - Array51 (swap arrays A and B)" << endl;
        cout << "2 - Array107 (triple odd-numbered elements)" << endl;
        cout << "0 - Exit" << endl;
        choice = input_int_range("Your choice: ", 0, 2);
        switch (choice) {
            case 1:
                task_array51();
                break;
            case 2:
                task_array107();
                break;
            case 0:
                cout << "Goodbye!" << endl;
                break;
        }
    } while (choice != 0);
    return 0;
}

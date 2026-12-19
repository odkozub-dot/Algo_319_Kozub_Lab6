#include <iostream>
#include <cmath>
#include <limits>
#include <string>

using namespace std;

const int MAX_N = 50;          // Максимальний початковий розмір масиву
const int MAX_SIZE = MAX_N + 2; // Запас під вставку двох нульових елементів (Array103)

// Безпечне введення цілого числа в заданому діапазоні [minVal; maxVal]
int input_int_range(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value < minVal || value > maxVal) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Помилка! Введіть ціле число в межах [" << minVal << "; " << maxVal << "]." << endl;
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

// Безпечне введення дійсного числа
double input_double(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || !isfinite(value)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Помилка! Введіть коректне дійсне число." << endl;
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

// Введення масиву дійсних чисел з параметрами
void input_array(double arr[], int& n, int maxAllowed = MAX_N) {
    n = input_int_range("Введіть розмір масиву N (2..50): ", 2, maxAllowed);
    for (int i = 0; i < n; ++i) {
        arr[i] = input_double("Елемент A[" + to_string(i + 1) + "]: ");
    }
}

// Виведення масиву в один рядок у порядку зростання індексів
void output_array(const double arr[], int n, const string& label = "Масив: ") {
    cout << label;
    for (int i = 0; i < n; ++i) {
        cout << arr[i] << (i + 1 < n ? " " : "");
    }
    cout << endl;
}

// Обробка для Array40: пошук елемента, найбільш близького до R
double find_closest_to_r(const double arr[], int n, double R, int& closestIndex) {
    closestIndex = 0;
    double minDiff = fabs(arr[0] - R);

    for (int i = 1; i < n; ++i) {
        double diff = fabs(arr[i] - R);
        if (diff < minDiff) {
            minDiff = diff;
            closestIndex = i;
        }
    }
    return arr[closestIndex];
}

// Допоміжний зсув вправо на 1 елемент, починаючи з індексу pos (без допоміжного масиву)
void insert_zero_at(double arr[], int& n, int pos) {
    for (int i = n; i > pos; --i) {
        arr[i] = arr[i - 1];
    }
    arr[pos] = 0.0;
    ++n;
}

// Перетворення для Array103: вставка 0 перед мінімальним і після максимального елемента
void insert_zeros_around_minmax(double arr[], int& n) {
    int minIdx = 0;
    int maxIdx = 0;

    // Знаходимо індекси першого мінімального та першого максимального елементів
    for (int i = 1; i < n; ++i) {
        if (arr[i] < arr[minIdx]) {
            minIdx = i;
        }
        if (arr[i] > arr[maxIdx]) {
            maxIdx = i;
        }
    }

    if (minIdx == maxIdx) {
        // Усі елементи однакові: вставляємо 0 після елемента, потім 0 перед ним
        insert_zero_at(arr, n, maxIdx + 1);
        insert_zero_at(arr, n, minIdx);
        return;
    }

    // Позиція вставки перед мінімумом — minIdx
    // Позиція вставки після максимуму — maxIdx + 1
    int posBeforeMin = minIdx;
    int posAfterMax = maxIdx + 1;

    // Вставляємо спочатку за більшим індексом, щоб не зіпсувати менший індекс
    if (posBeforeMin > posAfterMax) {
        insert_zero_at(arr, n, posBeforeMin);
        insert_zero_at(arr, n, posAfterMax);
    } else {
        insert_zero_at(arr, n, posAfterMax);
        insert_zero_at(arr, n, posBeforeMin);
    }
}

// Завдання 1 (Array40) — функція без параметрів
void task_array_40() {
    cout << "\n--- Завдання 1 (Array40) ---" << endl;
    double arr[MAX_SIZE];
    int n = 0;

    input_array(arr, n, MAX_N);
    double R = input_double("Введіть число R: ");

    output_array(arr, n, "Вхідний масив: ");

    int closestIdx = 0;
    double closestVal = find_closest_to_r(arr, n, R, closestIdx);

    cout << "Найближчий до R елемент: " << closestVal
         << " (порядковий номер: " << (closestIdx + 1)
         << ", |A[k] - R| = " << fabs(closestVal - R) << ")" << endl;
}

// Завдання 2 (Array103) — функція без параметрів
void task_array_103() {
    cout << "\n--- Завдання 2 (Array103) ---" << endl;
    double arr[MAX_SIZE];
    int n = 0;

    input_array(arr, n, MAX_N);
    output_array(arr, n, "Заданий масив: ");

    insert_zeros_around_minmax(arr, n);

    output_array(arr, n, "Змінений масив: ");
}

int main() {
    setlocale(LC_ALL, "");

    while (true) {
        cout << "\nМеню вибору завдань:\n"
             << "1 - Завдання 1 (Array40: найближчий до R елемент)\n"
             << "2 - Завдання 2 (Array103: вставка 0 перед min та після max)\n"
             << "0 - Вихід\n";

        int choice = input_int_range("Ваш вибір: ", 0, 2);

        switch (choice) {
            case 1:
                task_array_40();
                break;
            case 2:
                task_array_103();
                break;
            case 0:
                cout << "Роботу завершено." << endl;
                return 0;
        }
    }
}
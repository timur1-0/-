#include <iostream>
#include <iomanip>
#include <random>
#include <chrono>
#include <cmath>
#include <limits>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

using namespace std;

const int N = 100;
const int RUNS = 1000;
const int SWAP_RUNS = 100000;
using Array = int[N];
using Clock = chrono::steady_clock;

void copyArray(const Array& source, Array& copy) {
    for (int i = 0; i < N; i++) {
        copy[i] = source[i];
    }
}

void printArray(const Array& a) {
    for (int i = 0; i < N; i++) {
        cout << a[i] << ' ';
    }
    cout << '\n';
}

// 1) заполнение массива
void fillRandom(Array& a) {
    mt19937 gen(random_device{}());
    uniform_int_distribution<int> number(-99, 99);
    for (int i = 0; i < N; i++) {
        a[i] = number(gen);
    }
}

bool readInt(int& x) {
    if (cin >> x) return true;
    if (!cin.eof()) {
        cout << "Введите целое число.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return false;
}

void fillManual(Array& a) {
    Array input;
    cout << "Введите " << N << " целых чисел: ";
    for (int i = 0; i < N; i++) {
        if (!readInt(input[i])) return;
    }
    copyArray(input, a);
    printArray(a);
}

void swapValues(int& x, int& y) {
    int temp = x;
    x = y;
    y = temp;
}

// 2) сортировки и замеры
void bubbleSort(Array& a) {
    for (int i = 0; i < N - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < N - 1 - i; j++) {
            if (a[j] > a[j + 1]) {
                swapValues(a[j], a[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void insertionSort(Array& a) {
    for (int i = 1; i < N; i++) {
        int value = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > value) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = value;
    }
}

void selectionSort(Array& a) {
    for (int i = 0; i < N - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < N; j++) {
            if (a[j] < a[minIndex]) minIndex = j;
        }
        if (minIndex != i) swapValues(a[i], a[minIndex]);
    }
}

void gnomeSort(Array& a) {
    int i = 0;
    while (i < N) {
        if (i == 0 || a[i] >= a[i - 1]) {
            i++;
        } else {
            swapValues(a[i], a[i - 1]);
            i--;
        }
    }
}

int partition(Array& a, int left, int right) {
    int pivot = a[right];
    int pos = left;
    for (int i = left; i < right; i++) {
        if (a[i] < pivot) {
            swapValues(a[i], a[pos]);
            pos++;
        }
    }
    swapValues(a[pos], a[right]);
    return pos;
}

void quickSort(Array& a, int left, int right) {
    if (left >= right) return;
    int pos = partition(a, left, right);
    quickSort(a, left, pos - 1);
    quickSort(a, pos + 1, right);
}

void makeSorted(const Array& a, Array& sorted) {
    copyArray(a, sorted);
    quickSort(sorted, 0, N - 1);
}

double timeUs(Clock::time_point start, int runs) {
    auto ns = chrono::duration_cast<chrono::nanoseconds>(
        Clock::now() - start
    ).count();
    return ns / 1000.0 / runs;
}

void compareSorts(const Array& a) {
    const char* names[] = {
        "Пузырьковая", "Вставками", "Выбором", "Гномья", "Быстрая"
    };
    Array copy;
    for (int method = 0; method < 5; method++) {
        double total = 0;
        for (int run = 0; run < RUNS; run++) {
            copyArray(a, copy);
            auto start = Clock::now();
            switch (method) {
                case 0: bubbleSort(copy); break;
                case 1: insertionSort(copy); break;
                case 2: selectionSort(copy); break;
                case 3: gnomeSort(copy); break;
                case 4: quickSort(copy, 0, N - 1); break;
            }
            total += timeUs(start, 1);
        }
        cout << names[method] << ": " << total / RUNS << " мкс\n";
    }
    cout << "Отсортированный массив:\n";
    printArray(copy);
}

void findMinMax(const Array& a, int& minValue, int& maxValue) {
    minValue = a[0];
    maxValue = a[0];
    for (int i = 1; i < N; i++) {
        if (a[i] < minValue) minValue = a[i];
        if (a[i] > maxValue) maxValue = a[i];
    }
}

// 3) минимум и максимум
void compareMinMax(const Array& a) {
    Array sorted;
    makeSorted(a, sorted);
    int minValue, maxValue, sortedMin, sortedMax;
    auto start = Clock::now();
    for (int run = 0; run < RUNS; run++) {
        findMinMax(a, minValue, maxValue);
    }
    double originalTime = timeUs(start, RUNS);

    start = Clock::now();
    for (int run = 0; run < RUNS; run++) {
        sortedMin = sorted[0];
        sortedMax = sorted[N - 1];
    }
    double sortedTime = timeUs(start, RUNS);
    cout << "Исходный массив: минимум = " << minValue << ", максимум = " << maxValue
         << ", время = " << originalTime << " мкс\n";
    cout << "Отсортированный массив: минимум = " << sortedMin << ", максимум = " << sortedMax
         << ", время = " << sortedTime << " мкс\n";
}

int findBorder(const Array& sorted, int x, bool strict) {
    int left = 0;
    int right = N;
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (sorted[mid] < x || (strict && sorted[mid] == x)) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    return left;
}

int findAll(const Array& a, int x, Array& indices) {
    int count = 0;
    for (int i = 0; i < N; i++) {
        if (a[i] == x) {
            indices[count] = i;
            count++;
        }
    }
    return count;
}

// 4) среднее и совпадения
void findRoundedAverage(const Array& a) {
    int minValue, maxValue;
    findMinMax(a, minValue, maxValue);
    int x = static_cast<int>(round((static_cast<double>(minValue) + maxValue) / 2.0));

    Array sorted, indices;
    makeSorted(a, sorted);
    int count = 0;
    auto start = Clock::now();
    for (int run = 0; run < RUNS; run++) {
        count = findAll(a, x, indices);
    }
    double originalTime = timeUs(start, RUNS);

    int first = 0, end = 0;
    start = Clock::now();
    for (int run = 0; run < RUNS; run++) {
        first = findBorder(sorted, x, false);
        end = findBorder(sorted, x, true);
    }
    double sortedTime = timeUs(start, RUNS);
    cout << "Округлённое среднее: " << x << '\n';
    cout << "Исходный массив: совпадений = " << count << ", время = " << originalTime
         << " мкс, индексы: ";
    for (int i = 0; i < count; i++) cout << indices[i] << ' ';
    cout << '\n';
    cout << "Отсортированный массив: совпадений = " << end - first << ", время = " << sortedTime
         << " мкс, индексы: ";
    for (int i = first; i < end; i++) cout << i << ' ';
    cout << '\n';
}

// 5) элементы меньше a
// 6) элементы больше b
void compareCounts(const Array& a) {
    int x, y;
    cout << "Введите числа a и b: ";
    if (!readInt(x) || !readInt(y)) return;
    Array sorted;
    makeSorted(a, sorted);
    int less = 0, greater = 0;
    auto start = Clock::now();
    for (int run = 0; run < RUNS; run++) {
        less = findBorder(sorted, x, false);
        greater = N - findBorder(sorted, y, true);
    }
    double binaryTime = timeUs(start, RUNS);

    int linearLess = 0, linearGreater = 0;
    start = Clock::now();
    for (int run = 0; run < RUNS; run++) {
        linearLess = 0;
        linearGreater = 0;
        for (int i = 0; i < N; i++) {
            if (sorted[i] < x) linearLess++;
            if (sorted[i] > y) linearGreater++;
        }
    }
    double linearTime = timeUs(start, RUNS);
    cout << "Бинарный подсчёт: меньше a = " << less << ", больше b = " << greater
         << ", время = " << binaryTime << " мкс\n";
    cout << "Линейный подсчёт: меньше a = " << linearLess << ", больше b = " << linearGreater
         << ", время = " << linearTime << " мкс\n";
}

// 7) линейный и бинарный поиск
int linearSearch(const Array& a, int x) {
    for (int i = 0; i < N; i++) {
        if (a[i] == x) return i;
    }
    return -1;
}

int binarySearch(const Array& sorted, int x) {
    int i = findBorder(sorted, x, false);
    if (i < N && sorted[i] == x) return i;
    return -1;
}

void compareSearches(const Array& a) {
    int x;
    cout << "Введите число для поиска: ";
    if (!readInt(x)) return;
    Array sorted;
    makeSorted(a, sorted);
    int linearIndex = -1, binaryIndex = -1;
    auto start = Clock::now();
    for (int run = 0; run < RUNS; run++) {
        linearIndex = linearSearch(sorted, x);
    }
    double linearTime = timeUs(start, RUNS);

    start = Clock::now();
    for (int run = 0; run < RUNS; run++) {
        binaryIndex = binarySearch(sorted, x);
    }
    double binaryTime = timeUs(start, RUNS);
    cout << "Линейный поиск: индекс = " << linearIndex << ", время = " << linearTime << " мкс\n";
    cout << "Бинарный поиск: индекс = " << binaryIndex << ", время = " << binaryTime << " мкс\n";
    if (binaryIndex == -1) cout << "Число не найдено.\n";
}

// 8) обмен элементов
void swapElements(Array& a) {
    int i, j;
    cout << "Введите два индекса от 0 до " << N - 1 << ": ";
    if (!readInt(i) || !readInt(j)) return;
    if (i < 0 || i >= N || j < 0 || j >= N) {
        cout << "Индекс вне границ массива.\n";
        return;
    }
    Array copy;
    copyArray(a, copy);
    auto start = Clock::now();
    for (int run = 0; run < SWAP_RUNS; run++) {
        swapValues(copy[i], copy[j]);
    }
    double us = timeUs(start, SWAP_RUNS);
    swapValues(a[i], a[j]);
    cout << "Время одного обмена: " << us << " мкс\n";
    printArray(a);
}

// 26) проверка порядка
void checkOrder(const Array& a) {
    for (int i = 1; i < N; i++) {
        if (a[i] < a[i - 1]) {
            cout << "Порядок впервые нарушается на индексе " << i << '\n';
            return;
        }
    }
    cout << "Массив отсортирован.\n";
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    Array a;
    fillRandom(a);
    cout << fixed << setprecision(3);
    while (true) {
        cout << "\n1. Заполнить массив случайными числами\n"
             << "2. Ввести массив вручную\n"
             << "3. Сравнить пять сортировок\n"
             << "4. Найти минимум и максимум\n"
             << "5. Найти среднее минимума и максимума и вывести совпадения\n"
             << "6. Посчитать элементы меньше a и больше b\n"
             << "7. Сравнить линейный и бинарный поиск\n"
             << "8. Поменять два элемента местами\n"
             << "9. Проверить порядок (индивидуальное задание)\n"
             << "10. Показать массив\n0. Выход\nВыберите пункт: ";
        int choice;
        if (!readInt(choice)) {
            if (cin.eof()) break;
            continue;
        }
        if (choice == 0) break;
        switch (choice) {
            case 1: fillRandom(a); printArray(a); break;
            case 2: fillManual(a); break;
            case 3: compareSorts(a); break;
            case 4: compareMinMax(a); break;
            case 5: findRoundedAverage(a); break;
            case 6: compareCounts(a); break;
            case 7: compareSearches(a); break;
            case 8: swapElements(a); break;
            case 9: checkOrder(a); break;
            case 10: printArray(a); break;
            default: cout << "Выберите номер из меню.\n";
        }
    }
    return 0;
}

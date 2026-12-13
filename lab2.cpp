#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <cmath>
#include <utility>

using namespace std;

void printArray(const vector<int>& arr) {
    for (int num : arr) {
        cout << num << " ";
    }
    cout << endl;
}

void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    bool swapped;

    for (int i = 0; i < n - 1; ++i) {
        swapped = false;

        for (int j = 0; j < n - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }

        if (!swapped)
            break;
    }
}

void insertionSort(vector<int>& arr) {
    int n = arr.size();

    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }

        arr[j + 1] = key;
    }
}

void selectionSort(vector<int>& arr) {
    int n = arr.size();

    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }

        if (minIndex != i) {
            swap(arr[i], arr[minIndex]);
        }
    }
}

void shakerSort(vector<int>& arr) {
    int left = 0;
    int right = arr.size() - 1;
    int lastSwap;

    while (left < right) {
        lastSwap = left;

        for (int i = left; i < right; ++i) {
            if (arr[i] > arr[i + 1]) {
                swap(arr[i], arr[i + 1]);
                lastSwap = i;
            }
        }

        right = lastSwap;
        lastSwap = right;

        for (int i = right; i > left; --i) {
            if (arr[i] < arr[i - 1]) {
                swap(arr[i], arr[i - 1]);
                lastSwap = i;
            }
        }

        left = lastSwap;
    }
}

int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }

    swap(arr[i + 1], arr[high]);
    return (i + 1);
}

void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void runSort(const vector<int>& arr, int method) {
    vector<int> copy = arr;
    auto t1 = chrono::steady_clock::now();

    switch (method) {
        case 1:
            bubbleSort(copy);
            break;
        case 2:
            insertionSort(copy);
            break;
        case 3:
            selectionSort(copy);
            break;
        case 4:
            shakerSort(copy);
            break;
        case 5:
            quickSort(copy, 0, static_cast<int>(copy.size()) - 1);
            break;
    }

    auto t2 = chrono::steady_clock::now();
    auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();

    switch (method) {
        case 1:
            cout << "Bubble sort: ";
            break;
        case 2:
            cout << "Insertion sort: ";
            break;
        case 3:
            cout << "Selection sort: ";
            break;
        case 4:
            cout << "Shaker sort: ";
            break;
        case 5:
            cout << "Quick sort: ";
            break;
    }

    cout << us << " us\n";
    printArray(copy);
}

vector<int> sortedCopy(const vector<int>& arr) {
    vector<int> sorted = arr;
    quickSort(sorted, 0, static_cast<int>(sorted.size()) - 1);
    return sorted;
}

void findMinMax(const vector<int>& arr, int& minValue, int& maxValue) {
    int n = arr.size();
    minValue = arr[0];
    maxValue = arr[0];

    for (int i = 1; i < n; i++) {
        if (arr[i] < minValue) {
            minValue = arr[i];
        }
        if (arr[i] > maxValue) {
            maxValue = arr[i];
        }
    }
}

void compareMinMax(const vector<int>& arr) {
    vector<int> sorted = sortedCopy(arr);
    int minValue, maxValue;

    auto t1 = chrono::steady_clock::now();
    findMinMax(arr, minValue, maxValue);
    auto t2 = chrono::steady_clock::now();
    auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();

    cout << "Неотсортированный массив: минимум = " << minValue
         << ", максимум = " << maxValue << endl;
    cout << "Время поиска: " << us << " us\n";

    t1 = chrono::steady_clock::now();
    minValue = sorted[0];
    maxValue = sorted.back();
    t2 = chrono::steady_clock::now();
    us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();

    cout << "Отсортированный массив: минимум = " << minValue
         << ", максимум = " << maxValue << endl;
    cout << "Время поиска: " << us << " us\n";
}

void findAverageElements(const vector<int>& arr) {
    int n = arr.size();
    int minValue, maxValue;
    findMinMax(arr, minValue, maxValue);
    int average = round((static_cast<double>(minValue) + maxValue) / 2.0);
    vector<int> indices(n);
    int count = 0;

    auto t1 = chrono::steady_clock::now();
    for (int i = 0; i < n; i++) {
        if (arr[i] == average) {
            indices[count] = i;
            count++;
        }
    }
    auto t2 = chrono::steady_clock::now();
    auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();

    cout << "Округлённое среднее минимума и максимума: " << average << endl;
    cout << "Индексы: ";
    for (int i = 0; i < count; i++) {
        cout << indices[i] << " ";
    }
    if (count == 0) {
        cout << "совпадений нет";
    }
    cout << "\nКоличество: " << count << endl;
    cout << "Время поиска: " << us << " us\n";
}

void countLess(const vector<int>& arr) {
    int n = arr.size();
    int a;
    cout << "Введите a: ";
    if (!(cin >> a)) {
        return;
    }

    vector<int> sorted = sortedCopy(arr);
    int count = 0;

    for (int i = 0; i < n; i++) {
        if (sorted[i] >= a) {
            break;
        }
        count++;
    }

    cout << "Количество элементов меньше " << a << ": " << count << endl;
}

void countGreater(const vector<int>& arr) {
    int n = arr.size();
    int b;
    cout << "Введите b: ";
    if (!(cin >> b)) {
        return;
    }

    vector<int> sorted = sortedCopy(arr);
    int count = 0;

    for (int i = n - 1; i >= 0; i--) {
        if (sorted[i] <= b) {
            break;
        }
        count++;
    }

    cout << "Количество элементов больше " << b << ": " << count << endl;
}

int linearSearch(const vector<int>& arr, int value) {
    int n = arr.size();
    for (int i = 0; i < n; i++) {
        if (arr[i] == value) {
            return i;
        }
    }
    return -1;
}

int binarySearch(const std::vector<int>& arr, int target) {
    int left = 0;
    int right = arr.size() - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (arr[mid] == target) {
            return mid;
        }
        else if (arr[mid] > target) {
            right = mid - 1;
        }
        else {
            left = mid + 1;
        }
    }

    return -1;
}

void compareSearches(const vector<int>& arr) {
    int value;
    cout << "Введите число для поиска: ";
    if (!(cin >> value)) {
        return;
    }

    vector<int> sorted = sortedCopy(arr);

    auto t1 = chrono::steady_clock::now();
    int linearIndex = linearSearch(sorted, value);
    auto t2 = chrono::steady_clock::now();
    auto linearUs = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();

    t1 = chrono::steady_clock::now();
    int binaryIndex = binarySearch(sorted, value);
    t2 = chrono::steady_clock::now();
    auto binaryUs = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();

    cout << "Линейный поиск: "
         << (linearIndex != -1 ? "число найдено" : "число не найдено") << endl;
    cout << "Linear search: " << linearUs << " us\n";
    cout << "Бинарный поиск: "
         << (binaryIndex != -1 ? "число найдено" : "число не найдено") << endl;
    cout << "Binary search: " << binaryUs << " us\n";
}

void swapElements(vector<int>& arr) {
    int n = arr.size();
    int i, j;
    cout << "Введите два индекса от 0 до 99: ";
    if (!(cin >> i >> j)) {
        return;
    }

    if (i < 0 || i >= n || j < 0 || j >= n) {
        cout << "Неверные индексы\n";
        return;
    }

    auto t1 = chrono::steady_clock::now();
    swap(arr[i], arr[j]);
    auto t2 = chrono::steady_clock::now();
    auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();

    cout << "Время обмена: " << us << " us\n";
    printArray(arr);
}

void additionalTask(vector<int>& arr) {
    int value;
    cout << "На сколько увеличить чётные элементы: ";
    if (!(cin >> value)) {
        return;
    }

    for (int& num : arr) {
        if (num % 2 == 0) {
            num += value;
        } else {
            num /= 2;
        }
    }

    int count = 0;
    for (int num : arr) {
        if (num % 3 != 0 && num % 5 != 0 && num % 7 != 0 && num % 9 != 0) {
            count++;
        }
    }

    printArray(arr);
    cout << "Количество элементов, не делящихся ни на 3, ни на 5, ни на 7, ни на 9: "
         << count << endl;
}

int main() {
    const int N = 100;
    vector<int> arr(N);
    bool filled = false;
    mt19937 gen(random_device{}());
    uniform_int_distribution<> d(-99, 99);

    while (true) {
        cout << "\n1. Заполнить массив вручную\n";
        cout << "2. Заполнить массив случайными числами\n";
        cout << "3. Пузырьковая сортировка\n";
        cout << "4. Сортировка вставками\n";
        cout << "5. Сортировка выбором\n";
        cout << "6. Шейкерная сортировка\n";
        cout << "7. Быстрая сортировка\n";
        cout << "8. Все пять сортировок\n";
        cout << "9. Минимум и максимум\n";
        cout << "10. Среднее минимума и максимума и поиск совпадений\n";
        cout << "11. Количество элементов меньше a\n";
        cout << "12. Количество элементов больше b\n";
        cout << "13. Бинарный и линейный поиск\n";
        cout << "14. Поменять местами элементы\n";
        cout << "15. Дополнительное задание\n";
        cout << "0. Выход\n";
        cout << "Выберите пункт: ";

        int choice;
        if (!(cin >> choice)) {
            return 0;
        }

        if (choice == 0) {
            break;
        }

        if (choice < 1 || choice > 15) {
            cout << "Такого пункта нет\n";
            continue;
        }

        if (choice > 2 && !filled) {
            cout << "Сначала заполните массив\n";
            continue;
        }

        switch (choice) {
            case 1:
                cout << "Введите 100 целых чисел: ";
                for (int i = 0; i < N; i++) {
                    if (!(cin >> arr[i])) {
                        return 0;
                    }
                }
                filled = true;
                printArray(arr);
                break;
            case 2:
                for (int i = 0; i < N; i++) {
                    arr[i] = d(gen);
                }
                filled = true;
                printArray(arr);
                break;
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
                runSort(arr, choice - 2);
                break;
            case 8:
                for (int method = 1; method <= 5; method++) {
                    runSort(arr, method);
                }
                break;
            case 9:
                compareMinMax(arr);
                break;
            case 10:
                findAverageElements(arr);
                break;
            case 11:
                countLess(arr);
                break;
            case 12:
                countGreater(arr);
                break;
            case 13:
                compareSearches(arr);
                break;
            case 14:
                swapElements(arr);
                break;
            case 15:
                additionalTask(arr);
                break;
        }
    }

    return 0;
}

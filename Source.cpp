#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include "Timsort.h"

using namespace std;

int main() {
    setlocale(LC_ALL, "Rus");
    srand(time(nullptr));

    int size, minVal, maxVal;

    cout << "¬ведите размер массива: ";
    cin >> size;
    cout << "¬ведите минимальное значение: ";
    cin >> minVal;
    cout << "¬ведите максимальное значение: ";
    cin >> maxVal;

    vector<int> arr(size);
    for (int i = 0; i < size; i++) {
        arr[i] = minVal + rand() % (maxVal - minVal + 1);
    }

    cout << "\n»сходный массив:\n";
    for (int val : arr) cout << val << " ";
    cout << endl;

    timsort(arr);

    cout << "\nќтсортированный массив:\n";
    for (int val : arr) cout << val << " ";
    cout << endl;

    return 0;
}
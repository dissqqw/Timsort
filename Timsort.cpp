#include "Timsort.h"
#include <stack>
#include <algorithm>  // для swap, min

using namespace std;

// функция для сортировки вставки
void insertionSort(vector<int>& arr, int left, int right) {
    for (int i = left + 1; i <= right; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= left && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// функция для поиска run и его сортировки
void findAndSortRun(vector<int>& arr, int& current, int N, int minrun) {
    int runStart = current;
    int runEnd = current + 1;

    while (runEnd < N && arr[runEnd] >= arr[runEnd - 1]) {
        runEnd++;
    }

    if (runEnd > runStart + 1 && arr[runEnd - 1] < arr[runStart]) {
        for (int i = runStart, j = runEnd - 1; i < j; i++, j--) {
            swap(arr[i], arr[j]);
        }
    }

    if (runEnd - runStart < minrun) {
        runEnd += minrun - (runEnd - runStart);
        runEnd = min(runEnd, N);
    }

    insertionSort(arr, runStart, runEnd - 1);
    current = runEnd;
}

// функция для слияния двух отсортированных подмассивов
void merge(vector<int>& arr, int left1, int right1, int left2, int right2) {
    vector<int> temp(right2 - left1 + 1);
    int i = left1, j = left2, k = 0;

    if (right1 - left1 + 1 >= 7 && right2 - left2 + 1 >= 7) {
        while (i <= right1 && j <= right2) {
            if (right1 - i > 4 || right2 - j > 4) {
                if (right1 - i > right2 - j) {
                    int last = left1;
                    int step = 1;
                    while (last + step <= right1 && arr[last + step] <= arr[j]) {
                        last += step;
                        step <<= 1;
                    }
                    // бинарный поиск 
                    while (left1 <= last) {
                        int mid = left1 + (last - left1) / 2;
                        if (arr[mid] == arr[j]) {
                            i = mid;
                            break;
                        }
                        else if (arr[mid] < arr[j]) {
                            left1 = mid + 1;
                        }
                        else {
                            last = mid - 1;
                        }
                    }
                }
                else {
                    int last = left2;
                    int step = 1;
                    while (last + step <= right2 && arr[last + step] <= arr[i]) {
                        last += step;
                        step <<= 1;
                    }
                    while (left2 <= last) {
                        int mid = left2 + (last - left2) / 2;
                        if (arr[mid] == arr[i]) {
                            j = mid;
                            break;
                        }
                        else if (arr[mid] < arr[i]) {
                            left2 = mid + 1;
                        }
                        else {
                            last = mid - 1;
                        }
                    }
                }
            }
            else {
                if (arr[i] <= arr[j]) {
                    temp[k++] = arr[i++];
                }
                else {
                    temp[k++] = arr[j++];
                }
            }
        }
    }
    else {
        while (i <= right1 && j <= right2) {
            if (arr[i] <= arr[j]) {
                temp[k++] = arr[i++];
            }
            else {
                temp[k++] = arr[j++];
            }
        }
    }

    while (i <= right1) {
        temp[k++] = arr[i++];
    }

    while (j <= right2) {
        temp[k++] = arr[j++];
    }

    for (int i = 0; i < (int)temp.size(); i++) {
        arr[left1 + i] = temp[i];
    }
}

//функция для слияния отсортированных подмассивов
void mergeSortedSubarrays(vector<int>& arr, int N) {
    stack<pair<int, int>> subarrays;

    int current = 0;

    while (current < N) {
        int runStart = current;
        int runEnd = current + 1;

        while (runEnd < N && arr[runEnd] >= arr[runEnd - 1]) {
            runEnd++;
        }

        subarrays.push(make_pair(runStart, runEnd - runStart));

        while (subarrays.size() >= 3) {
            int X = subarrays.top().second;
            subarrays.pop();
            int Y = subarrays.top().second;
            subarrays.pop();
            int Z = subarrays.top().second;

            if (X > Y + Z && Y > Z) {
                if (X < Z) {

                    merge(arr, subarrays.top().first, subarrays.top().first + X - 1, subarrays.top().first + X, subarrays.top().first + X + Y - 1);
                    subarrays.pop();
                    subarrays.push(make_pair(subarrays.top().first, X + Y));
                }
                else {

                    merge(arr, subarrays.top().first + Z, subarrays.top().first + Z + Y - 1, subarrays.top().first, subarrays.top().first + Z - 1);
                    subarrays.pop();
                    subarrays.push(make_pair(subarrays.top().first, Z + Y));
                }
            }
            else {
                break;
            }
        }

        current = runEnd;
    }

    while (subarrays.size() >= 2) {
        int Y = subarrays.top().second;
        subarrays.pop();
        int X = subarrays.top().second;
        subarrays.pop();
        merge(arr, subarrays.top().first, subarrays.top().first + X - 1, subarrays.top().first + X, subarrays.top().first + X + Y - 1);
        subarrays.push(make_pair(subarrays.top().first, X + Y));
    }
}

// функция для вычисления minrun
int getMinRun(int N) {
    int r = 0;
    while (N >= 64) {
        r |= N & 1;
        N >>= 1;
    }
    return N + r;
}

// реализация
void timsort(vector<int>& arr) {
    int N = arr.size();
    int minrun = getMinRun(N);

    int current = 0;
    while (current < N) {
        findAndSortRun(arr, current, N, minrun);
    }
    mergeSortedSubarrays(arr, N);
}
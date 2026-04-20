#pragma once
#include <vector>

using namespace std;

void insertionSort(vector<int>& arr, int left, int right);
void findAndSortRun(vector<int>& arr, int& current, int N, int minrun);
void merge(vector<int>& arr, int left1, int right1, int left2, int right2);
void mergeSortedSubarrays(vector<int>& arr, int N);
int getMinRun(int N);
void timsort(vector<int>& arr);


#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include <utility>

using namespace std;


struct SortStats {
    long long comparisons = 0;
    long long swaps = 0;      
};


SortStats bubbleSort(vector<int> arr) {
    SortStats stats;
    int n = arr.size();
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; ++j) {
            stats.comparisons++;
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                stats.swaps++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
    return stats;
}

SortStats selectionSort(vector<int> arr) {
    SortStats stats;
    int n = arr.size();
    for (int i = 0; i < n - 1; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < n; ++j) {
            stats.comparisons++;
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            swap(arr[i], arr[minIdx]);
            stats.swaps++;
        }
    }
    return stats;
}

SortStats insertionSort(vector<int> arr) {
    SortStats stats;
    int n = arr.size();
    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0) {
            stats.comparisons++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                stats.swaps++; 
                --j;
            } else {
                break;
            }
        }
        arr[j + 1] = key;
    }
    return stats;
}
vector<int> generateRandomArray(int n) {
    vector<int> arr(n);
    mt19937 gen(42 + n); 
    uniform_int_distribution<int> dist(1, 100000);
    for (int i = 0; i < n; ++i) {
        arr[i] = dist(gen);
    }
    return arr;
}

int main() {
    vector<int> sizes = {100, 1000, 5000};

    cout << left << setw(8) << "N"
         << "| " << setw(22) << "Bubble (Сравн / Обм)"
         << "| " << setw(24) << "Selection (Сравн / Обм)"
         << "| " << setw(24) << "Insertion (Сравн / Обм)" << "\n";
    cout << string(84, '-') << "\n";

    for (int n : sizes) {
        vector<int> baseArr = generateRandomArray(n);

        SortStats bStats = bubbleSort(baseArr);
        SortStats sStats = selectionSort(baseArr);
        SortStats iStats = insertionSort(baseArr);

        string bStr = to_string(bStats.comparisons) + " / " + to_string(bStats.swaps);
        string sStr = to_string(sStats.comparisons) + " / " + to_string(sStats.swaps);
        string iStr = to_string(iStats.comparisons) + " / " + to_string(iStats.swaps);

        cout << left << setw(8) << n
             << "| " << setw(22) << bStr
             << "| " << setw(24) << sStr
             << "| " << setw(24) << iStr << "\n";
    }

    return 0;
}

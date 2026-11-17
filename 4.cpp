#include <iostream> 
#include <vector> 
#include <climits>
using namespace std;
int main() {
int M, N;
cout << "Введите количество строк (M) и столбцов (N): ";
cin >> M >> N;

if (M <= 0 || N <= 0 || M > 50 || N > 50) {
    cout << "Некорректный размер матрицы." << endl;
    return 1;
}

vector<vector<int>> matrix(M, vector<int>(N));
cout << "Введите элементы матрицы:" << endl;
for (int i = 0; i < M; ++i) {
    for (int j = 0; j < N; ++j) {
        cin >> matrix[i][j];
    }
}

// 1)
cout << "\n--- 1. Суммы строк и столбцов ---" << endl;
for (int i = 0; i < M; ++i) {
    int rowSum = 0;
    for (int j = 0; j < N; ++j) {
        rowSum += matrix[i][j];
    }
    cout << "Сумма строки " << i << ": " << rowSum << endl;
}

for (int j = 0; j < N; ++j) {
    int colSum = 0;
    for (int i = 0; i < M; ++i) {
        colSum += matrix[i][j];
    }
    cout << "Сумма столбца " << j << ": " << colSum << endl;
}

// 2)
cout << "\n--- 2. Строка с максимальной суммой ---" << endl;
int maxRowIndex = 0;
int maxRowSum = INT_MIN;
for (int i = 0; i < M; ++i) {
    int currentSum = 0;
    for (int j = 0; j < N; ++j) {
        currentSum += matrix[i][j];
    }
    if (currentSum > maxRowSum) {
        maxRowSum = currentSum;
        maxRowIndex = i;
    }
}
cout << "Номер строки с максимальной суммой (индексация с 0): " << maxRowIndex << " (Сумма: " << maxRowSum << ")" << endl;

// 3)
cout << "\n--- 3. Транспонированная матрица ---" << endl;
vector<vector<int>> transposed(N, vector<int>(M));
for (int i = 0; i < M; ++i) {
    for (int j = 0; j < N; ++j) {
        transposed[j][i] = matrix[i][j];
    }
}
for (int i = 0; i < N; ++i) {
    for (int j = 0; j < M; ++j) {
        cout << transposed[i][j] << "\t";
    }
    cout << endl;
}

// 4)
cout << "\n--- 4. Седловые точки ---" << endl;
bool foundSaddle = false;
for (int i = 0; i < M; ++i) {
    int minInRow = matrix[i][0];
    for (int j = 1; j < N; ++j) {
        if (matrix[i][j] < minInRow) {
            minInRow = matrix[i][j];
        }
    }

    for (int j = 0; j < N; ++j) {
        if (matrix[i][j] == minInRow) {
            bool isMaxInCol = true;
            for (int k = 0; k < M; ++k) {
                if (matrix[k][j] > minInRow) {
                    isMaxInCol = false;
                    break;
                }
            }
            if (isMaxInCol) {
                cout << "Седловая точка найдена в позиции (" << i << ", " << j << ") со значением: " << minInRow << endl;
                foundSaddle = true;
            }
        }
    }
}
if (!foundSaddle) {
    cout << "Седловая точка не существует." << endl;
}

return 0;
}
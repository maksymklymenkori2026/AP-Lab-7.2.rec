// Lab_Code_07_02_rec

#include <iostream>
#include <iomanip>
#include <time.h>

using namespace std;

void Create(int** A, const int k, const int n, const int Low, const int High, int i = 0, int j = 0);
void Print(int** A, const int k, const int n, int i = 0, int j = 0);
int MinInColumn(int** A, const int k, const int j, int i = 0);
int SearchMaxOfColumnMins(int** A, const int k, const int n, int j = 0);

int main() {
	srand((unsigned)time(NULL));

	const int Low = -20;
	const int High = 50;
	const int k = 6;   // кількість рядків
	const int n = 8;   // кількість стовпчиків

	int** A = new int* [k];
	for (int i = 0; i < k; i++)
		A[i] = new int[n];

	Create(A, k, n, Low, High);
	cout << "Matrix:" << endl;
	Print(A, k, n);

	int maxOfMins = SearchMaxOfColumnMins(A, k, n);
	cout << "Max of minimal elements in even columns = " << maxOfMins << endl;

	for (int i = 0; i < k; i++)
		delete[] A[i];
	delete[] A;
	return 0;
}

// рекурсивно заповнює матрицю випадковими числами з [Low; High]
// i, j – поточні індекси рядка і стовпчика
void Create(int** A, const int k, const int n, const int Low, const int High, int i, int j) {
	if (i >= k)
		return;
	if (j >= n) {
		Create(A, k, n, Low, High, i + 1, 0);
		return;
	}
	A[i][j] = Low + rand() % (High - Low + 1);
	Create(A, k, n, Low, High, i, j + 1);
}

// рекурсивно виводить матрицю у вигляді таблиці
// i, j – поточні індекси рядка і стовпчика
void Print(int** A, const int k, const int n, int i, int j) {
	if (i == 0 && j == 0)
		cout << endl;
	if (i >= k) {
		cout << endl;
		return;
	}
	if (j >= n) {
		cout << endl;
		Print(A, k, n, i + 1, 0);
		return;
	}
	cout << setw(4) << A[i][j];
	Print(A, k, n, i, j + 1);
}

// рекурсивно повертає найменший елемент стовпчика j; i – поточний рядок
int MinInColumn(int** A, const int k, const int j, int i) {
	if (i == k - 1)
		return A[i][j];
	int min = MinInColumn(A, k, j, i + 1);
	return A[i][j] < min ? A[i][j] : min;
}

// рекурсивно повертає найбільший з мінімальних елементів парних стовпчиків (індекси 0, 2, 4, ...)
// j – поточний парний стовпчик
int SearchMaxOfColumnMins(int** A, const int k, const int n, int j) {
	int min = MinInColumn(A, k, j);
	if (j + 2 >= n)
		return min;
	int max = SearchMaxOfColumnMins(A, k, n, j + 2);
	return min > max ? min : max;
}
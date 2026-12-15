#include <iostream>
using namespace std;

void swapColumns(int arr[][100], int rows, int col1, int col2) {
    for (int i = 0; i < rows; i++) {
        int temp = arr[i][col1];
        arr[i][col1] = arr[i][col2];
        arr[i][col2] = temp;
    }
}

void sortColumnsByRow(int arr[][100], int rows, int cols, int rowIndex, int order) {
    for (int i = 0; i < cols - 1; i++) {
        for (int j = 0; j < cols - 1 - i; j++) {
            bool shouldSwap;
            if (order == 1) {
                shouldSwap = arr[rowIndex][j] > arr[rowIndex][j + 1];
            } else {
                shouldSwap = arr[rowIndex][j] < arr[rowIndex][j + 1];
            }

            if (shouldSwap) {
                swapColumns(arr, rows, j, j + 1);
            }
        }
    }
}

void printMatrix(int arr[][100], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << arr[i][j] << " ";
        }
        cout << endl;
    }
}

int main() {
    int rows, cols;
    cout << "Enter number of rows: ";
    cin >> rows;
    cout << "Enter number of columns: ";
    cin >> cols;

    int arr[100][100];
    cout << "Enter the elements of the array:" << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cin >> arr[i][j];
        }
    }

    int rowIndex;
    cout << "Enter the row index to sort by: ";
    cin >> rowIndex;

    int order;
    cout << "Enter sorting order (1 for ascending, 2 for descending): ";
    cin >> order;

    sortColumnsByRow(arr, rows, cols, rowIndex, order);

    cout << "Sorted array:" << endl;
    printMatrix(arr, rows, cols);

    return 0;
}

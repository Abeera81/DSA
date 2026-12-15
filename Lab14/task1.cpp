#include <iostream>
using namespace std;

void heapifyDown(int arr[], int n, int i, bool isMinHeap) {
    int extreme = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n) {
        if (isMinHeap && arr[left] < arr[extreme]) extreme = left;
        if (!isMinHeap && arr[left] > arr[extreme]) extreme = left;
    }

    if (right < n) {
        if (isMinHeap && arr[right] < arr[extreme]) extreme = right;
        if (!isMinHeap && arr[right] > arr[extreme]) extreme = right;
    }

    if (extreme != i) {
        swap(arr[i], arr[extreme]);
        heapifyDown(arr, n, extreme, isMinHeap);
    }
}

void buildHeap(int arr[], int n, bool isMinHeap) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapifyDown(arr, n, i, isMinHeap);
    }
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    int arr[100];
    cout << "Enter " << n << " elements: ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    int choice;
    cout << "Choose heap type (1 for Min-Heap, 2 for Max-Heap): ";
    cin >> choice;

    bool isMinHeap = (choice == 1);

    buildHeap(arr, n, isMinHeap);

    cout << "Heap array: ";
    printArray(arr, n);

    return 0;
}

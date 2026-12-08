#include <iostream>
#include <string>
using namespace std;

struct Student {
    string name;
    int marks;
};

void display(Student s[], int n) {
    for (int i = 0; i < n; i++) {
        cout << s[i].name << " " << s[i].marks << endl;
    }
}

void copyList(Student from[], Student to[], int n) {
    for (int i = 0; i < n; i++) {
        to[i] = from[i];
    }
}

void bubbleSort(Student s[], int n, int &comparisons, int &swaps) {
    for (int i = 0; i < n - 1; i++) {                                   
        for (int j = 0; j < n - i - 1; j++) {
            comparisons++;
            if (s[j].marks < s[j + 1].marks) {
                Student temp = s[j];
                s[j] = s[j + 1];
                s[j + 1] = temp;
                swaps++;
            }
        }
    }
}

void selectionSort(Student s[], int n, int &comparisons, int &swaps) {
    for (int i = 0; i < n - 1; i++) {
        int max = i;
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (s[j].marks > s[max].marks) {
                max = j;
            }
        }
        if (max != i) {
            Student temp = s[i];
            s[i] = s[max];
            s[max] = temp;
            swaps++;
        }
    }
}

void insertionSort(Student s[], int n, int &comparisons, int &swaps) {
    for (int i = 1; i < n; i++) {
        Student key = s[i];
        int j = i - 1;
        while (j >= 0) {
            comparisons++;
            if (s[j].marks < key.marks) {
                s[j + 1] = s[j];
                swaps++;
                j--;
            } else {
                break;
            }
        }
        s[j + 1] = key;
    }
}

int main() {
    int n = 8;
    Student original[8] = {
        {"Ali", 72}, {"Sara", 90}, {"Ahmed", 65}, {"Hina", 85},
        {"Bilal", 58}, {"Zara", 90}, {"Omar", 77}, {"Maryam", 94}
    };

    cout << "Original list" << endl;
    display(original, n);

    Student a[8], b[8], c[8];
    copyList(original, a, n);
    copyList(original, b, n);
    copyList(original, c, n);

    int bubbleComp = 0, bubbleSwaps = 0;
    int selComp = 0, selSwaps = 0;
    int insComp = 0, insSwaps = 0;

    bubbleSort(a, n, bubbleComp, bubbleSwaps);
    selectionSort(b, n, selComp, selSwaps);
    insertionSort(c, n, insComp, insSwaps);

    cout << endl << "Bubble sort" << endl;
    display(a, n);
    cout << "Comparisons: " << bubbleComp << endl;
    cout << "Swaps: " << bubbleSwaps << endl;

    cout << endl << "Selection sort" << endl;
    display(b, n);
    cout << "Comparisons: " << selComp << endl;
    cout << "Swaps: " << selSwaps << endl;

    cout << endl << "Insertion sort" << endl;
    display(c, n);
    cout << "Comparisons: " << insComp << endl;
    cout << "Swaps: " << insSwaps << endl;

    cout << endl << "Conclusion" << endl;
    cout << "Selection sort needed the least swaps because it swaps only once per pass." << endl;
    cout << "Bubble and selection sort had the most comparisons because they always compare every pair in each pass." << endl;
    cout << "Insertion sort is preferred for small N because it is simple and does fewer comparisons on nearly sorted data." << endl;

    return 0;
}

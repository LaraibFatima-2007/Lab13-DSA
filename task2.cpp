/*
 * Author: Laraib Fatima
 * CMS ID: 542052
 * Course: CS-250: Data Structures and Algorithms
 * Task 2:Sorts student marks in descending order using Bubble, Selection, and Insertion Sort while comparing their swaps and comparisons.
 */

#include <iostream>
#include <string>
using namespace std;

struct Student {
    string name;
    int marks;
};
void copyArray(Student* source, Student* dest, int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = source[i];
    }
}
void displayStudents(Student* arr, int n) {
    cout << "Name\t\tMarks\n";
    cout << "------------------------\n";
    for (int i = 0; i < n; i++) {
        cout << arr[i].name << "\t\t" << arr[i].marks << "\n";
    }
}

// 1. Bubble Sort;Descending Order
void bubbleSort(Student* arr, int n, int& comparisons, int& swaps) {
    comparisons = 0;
    swaps = 0;
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            comparisons++;
            if (arr[j].marks < arr[j + 1].marks) {
                Student temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swaps++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

// 2. Selection Sort;Descending Order
void selectionSort(Student* arr, int n, int& comparisons, int& swaps) {
    comparisons = 0;
    swaps = 0;
    for (int i = 0; i < n - 1; i++) {
        int maxIdx = i;
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (arr[j].marks > arr[maxIdx].marks) {
                maxIdx = j;
            }
        }
        if (maxIdx != i) {
            Student temp = arr[i];
            arr[i] = arr[maxIdx];
            arr[maxIdx] = temp;
            swaps++;
        }
    }
}

// 3. Insertion Sort;Descending Order
void insertionSort(Student* arr, int n, int& comparisons, int& swaps) {
    comparisons = 0;
    swaps = 0;
    for (int i = 1; i < n; i++) {
        Student key = arr[i];
        int j = i - 1;

        while (j >= 0) {
            comparisons++;
            if (arr[j].marks < key.marks) {
                arr[j + 1] = arr[j];
                swaps++;
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;
    }
}

int main() {
    int N;
    cout << "Enter the number of students (N): ";
    cin >> N;
    if (N <= 0) {
        cout << "Number of students must be greater than 0." << endl;
        return 1;
    }
    Student* original = new Student[N];
    Student* bubbleArr = new Student[N];
    Student* selectionArr = new Student[N];
    Student* insertionArr = new Student[N];

    cout << "\nEnter details for " << N << " students:\n";
    for (int i = 0; i < N; i++) {
        cout << "Student " << i + 1 << " Name: ";
        cin >> original[i].name;
        cout << "Student " << i + 1 << " Marks: ";
        cin >> original[i].marks;
    }
    cout << "\n=== Unsorted List ===\n";
    displayStudents(original, N);
    copyArray(original, bubbleArr, N);
    copyArray(original, selectionArr, N);
    copyArray(original, insertionArr, N);
    int bComp, bSwaps;
    int sComp, sSwaps;
    int iComp, iSwaps;

    bubbleSort(bubbleArr, N, bComp, bSwaps);
    selectionSort(selectionArr, N, sComp, sSwaps);
    insertionSort(insertionArr, N, iComp, iSwaps);

    cout << "\n=== 1. Bubble Sort Result ===\n";
    displayStudents(bubbleArr, N);
    cout << "Total Comparisons: " << bComp << "\n";
    cout << "Total Swaps: " << bSwaps << "\n";

    cout << "\n=== 2. Selection Sort Result ===\n";
    displayStudents(selectionArr, N);
    cout << "Total Comparisons: " << sComp << "\n";
    cout << "Total Swaps: " << sSwaps << "\n";

    cout << "\n=== 3. Insertion Sort ===\n";
    displayStudents(insertionArr, N);
    cout << "Total Comparisons: " << iComp << "\n";
    cout << "Total Swaps: " << iSwaps << "\n";

    cout << "\n===Conclusion ===\n";
    // 1. Least Swaps
    if (sSwaps <= bSwaps && sSwaps <= iSwaps) {
        cout << "1. Least Swaps: Selection Sort (" << sSwaps << " swaps)\n";
        cout << "   Reason: Selection Sort finds the maximum element first and swaps only once per pass (at most N - 1 swaps).\n";
    } else if (iSwaps <= bSwaps && iSwaps <= sSwaps) {
        cout << "1. Least Swaps: Insertion Sort (" << iSwaps << " shifts)\n";
        cout << "   Reason: The input data was already partially sorted, so very few elements needed to be shifted.\n";
    } else {
        cout << "1. Least Swaps: Bubble Sort (" << bSwaps << " swaps)\n";
        cout << "   Reason: The list required minimal adjacent exchanges on this input.\n";
    }

    // 2. Largest Number of Comparisons
    if (sComp >= bComp && sComp >= iComp) {
        cout << "2. Largest Number of Comparisons: Selection Sort (" << sComp << " comparisons)\n";
        cout << "   Reason: Selection Sort has no early exit and always checks all remaining pairs in O(N^2).\n";
    } else if (bComp >= sComp && bComp >= iComp) {
        cout << "2. Largest Number of Comparisons: Bubble Sort (" << bComp << " comparisons)\n";
        cout << "   Reason: Bubble Sort checked adjacent pairs across all passes.\n";
    } else {
        cout << "2. Largest Number of Comparisons: Insertion Sort (" << iComp << " comparisons)\n";
        cout << "   Reason: The input was mostly in reverse order, forcing inner comparisons on every pass.\n";
    }

    // 3. Preferred Algorithm for Small N
    cout << "3. Preferred Algorithm for Small N: Insertion Sort\n";
    cout << "   Reason: It has minimal overhead, adapts well to partially sorted data (O(N) best case), and avoids unnecessary swaps.\n";

    delete[] original;
    delete[] bubbleArr;
    delete[] selectionArr;
    delete[] insertionArr;

    return 0;
}
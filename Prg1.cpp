#include <iostream>
using namespace std;

// Input function
void input(int n, int a[]) {
    cout << "Enter the values: ";
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
}

// Insertion Sort
void insertsort(int n, int a[]) {
    for (int i = 1; i < n; i++) {
        int current = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > current) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = current;
    }
}

// Bubble Sort
void bubblesort(int n, int a[]) {
    for (int i = 0; i < n - 1; i++) {
        bool swp = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
                swp = true;
            }
        }
        if (!swp) break; // Already sorted
    }
}

// Selection Sort
void selectionsort(int n, int a[]) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            if (a[j] < a[min])
                min = j;
        }
        swap(a[min], a[i]);
    }
}

// Partition function for Quick Sort
int partition(int a[], int low, int high) {
    int pivot = a[high]; 
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (a[j] < pivot) {
            i++;
            swap(a[i], a[j]);
        }
    }
    swap(a[i + 1], a[high]);
    return i + 1;
}

// Quick Sort
void quicksort(int a[], int low, int high) {
    if (low < high) {
        int pi = partition(a, low, high);
        quicksort(a, low, pi - 1);
        quicksort(a, pi + 1, high);
    }
}

// Merge two halves
void merge(int a[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    int L[n1], R[n2];
    for (int i = 0; i < n1; i++) L[i] = a[l + i];
    for (int j = 0; j < n2; j++) R[j] = a[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) a[k++] = L[i++];
        else a[k++] = R[j++];
    }
    while (i < n1) a[k++] = L[i++];
    while (j < n2) a[k++] = R[j++];
}

// Merge Sort
void mergesort(int a[], int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        mergesort(a, l, m);
        mergesort(a, m + 1, r);
        merge(a, l, m, r);
    }
}

// Binary Search (iterative)
int binarysearch(int a[], int n, int user) {
    int s = 0, e = n - 1;
    while (s <= e) {
        int mid = s + (e - s) / 2;
        if (a[mid] == user) return mid;
        else if (a[mid] < user) s = mid + 1;
        else e = mid - 1;
    }
    return -1; // Not found
}

// Print array
void print(int n, int a[]) {
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << endl;
}

int main() {
    int n;
    cout << "Enter the number of elements: ";
    cin >> n;
    int a[n];
    input(n, a);

    int choice;
    cout << "\nChoose sorting method:\n";
    cout << "1. Insertion Sort\n2. Bubble Sort\n3. Selection Sort\n4. Quick Sort\n5. Merge Sort\n";
    cin >> choice;

    switch (choice) {
        case 1: insertsort(n, a); break;
        case 2: bubblesort(n, a); break;
        case 3: selectionsort(n, a); break;
        case 4: quicksort(a, 0, n - 1); break;
        case 5: mergesort(a, 0, n - 1); break;
        default: cout << "Invalid choice!\n"; return 0;
    }

    cout << "Sorted Array: ";
    print(n, a);

    int key;
    cout << "Enter element to search: ";
    cin >> key;
    int ans = binarysearch(a, n, key);

    if (ans != -1)
        cout << "Element found at index " << ans << endl;
    else
        cout << "Element not found.\n";

    return 0;
}

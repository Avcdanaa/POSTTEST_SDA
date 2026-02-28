#include <iostream>
using namespace std;

void reverseArray(int* arr, int n) {
    int* start = arr;           
    int* end = arr + n - 1;    


    while (start < end) {
        int temp = *start;
        *start = *end;
        *end = temp;

        start++;
        end--;
    }
}

void printArrayWithAddress(int* arr, int n) {
    int* ptr = arr; 

    for (int i = 0; i < n; i++) {
        cout << "Elemen ke-" << i << " | Nilai: " << *ptr 
            << " | Alamat: " << ptr << endl;
        ptr++; 
    }
}

int main() {
    int primes[7] = {2, 3, 5, 7, 11, 13, 17};
    int n = 7;

    cout << "=== Array Sebelum Dibalik ===" << endl;
    printArrayWithAddress(primes, n);

    reverseArray(primes, n);

    cout << "\n=== Array Sesudah Dibalik ===" << endl;
    printArrayWithAddress(primes, n);

    return 0;
}
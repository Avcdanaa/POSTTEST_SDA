#include <iostream>
using namespace std;

void swapValues(int* a, int* b) {
    int temp = *a; 
    *a = *b;        
    *b = temp;      
}

int main() {
    int num1, num2;

    cout << "=== Program Swap Menggunakan Pointer ===" << endl;
    cout << "Masukkan nilai pertama  : ";
    cin >> num1;
    cout << "Masukkan nilai kedua    : ";
    cin >> num2;

    cout << "\n--- SEBELUM Ditukar ---" << endl;
    cout << "num1 = " << num1 << " | Alamat: " << &num1 << endl;
    cout << "num2 = " << num2 << " | Alamat: " << &num2 << endl;

    swapValues(&num1, &num2);

    cout << "\n--- SESUDAH Ditukar ---" << endl;
    cout << "num1 = " << num1 << " | Alamat: " << &num1 << endl;
    cout << "num2 = " << num2 << " | Alamat: " << &num2 << endl;

    return 0;
}
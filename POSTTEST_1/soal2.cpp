#include <iostream>
#include <string>
#include <limits>
using namespace std;

struct Mahasiswa {
    string nama;
    string nim;
    float ipk;
};

int CariIPKTertinggi(const Mahasiswa data[], int n) {
    if (n <= 0) return -1;
    
    float maxIPK = data[0].ipk;
    int maxIndex = 0;
    
    for (int i = 1; i < n; ++i) {
        if (data[i].ipk > maxIPK) {
            maxIPK = data[i].ipk;
            maxIndex = i;
        }
    }
    return maxIndex;
}

void TampilkanSemuaMahasiswa(const Mahasiswa data[], int n) {
    cout << "\n========================================" << endl;
    cout << "         DAFTAR SEMUA MAHASISWA         " << endl;
    cout << "========================================" << endl;
    cout << "No.\pNama\p\p\pNIM\p\pIPK" << endl;
    cout << "----------------------------------------" << endl;
    
    for (int i = 0; i < n; ++i) {
        cout << i + 1 << "\p" << data[i].nama << "\p\p" 
            << data[i].nim << "\p" << data[i].ipk << endl;
    }
    cout << "========================================" << endl;
}

int main() {
    const int JUMLAH_MAHASISWA = 5;
    Mahasiswa mhs[JUMLAH_MAHASISWA];
    
    cout << "========================================" << endl;
    cout << "      INPUT DATA MAHASISWA (5 ORANG)    " << endl;
    cout << "========================================" << endl;
    
    for (int i = 0; i < JUMLAH_MAHASISWA; ++i) {
        cout << "\n--- Mahasiswa ke-" << i + 1 << " ---" << endl;
        
        cout << "Nama  : ";
        getline(cin, mhs[i].nama);
        
        cout << "NIM   : ";
        cin >> mhs[i].nim;
        
        cout << "IPK   : ";
        cin >> mhs[i].ipk;
        
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    
    TampilkanSemuaMahasiswa(mhs, JUMLAH_MAHASISWA);
    
    cout << "\n========================================" << endl;
    cout << "       MAHASISWA DENGAN IPK TERTINGGI   " << endl;
    cout << "========================================" << endl;
    
    int indeksTertinggi = CariIPKTertinggi(mhs, JUMLAH_MAHASISWA);
    
    if (indeksTertinggi != -1) {
        cout << "Nama  : " << mhs[indeksTertinggi].nama << endl;
        cout << "NIM   : " << mhs[indeksTertinggi].nim << endl;
        cout << "IPK   : " << mhs[indeksTertinggi].ipk << endl;
        cout << "Indeks: " << indeksTertinggi << " (dimulai dari 0)" << endl;
    } else {
        cout << "Data mahasiswa kosong!" << endl;
    }
    cout << "========================================" << endl;
    
    return 0;
}
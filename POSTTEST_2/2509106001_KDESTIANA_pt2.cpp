#include <iostream>
#include <string>
#include <iomanip>
#include <algorithm>

using namespace std;

struct LayananHewan {
    int id;
    string namaHewan;
    string jenisHewan;
    string jenisLayanan;
    double hargaLayanan;
    string statusKesehatan;
    string namaPemilik;
};

const int MAX_DATA = 100;
LayananHewan dataLayanan[MAX_DATA];
int countData = 0;

void swapData(LayananHewan *a, LayananHewan *b) {
    LayananHewan temp = *a;
    *a = *b;
    *b = temp;
}

void tampilSemuaDenganPointer(LayananHewan* arr, int jumlah) {
    if (jumlah == 0) {
        cout << "\n[!] Belum ada data layanan hewan." << endl;
        return;
    }

    cout << "\n============================================================================" << endl;
    cout << "           DAFTAR LAYANAN HEWAN - MANAJEMEN DATA PERAWATAN                  " << endl;
    cout << "============================================================================" << endl;
    
    cout << left 
         << setw(6) << "ID" 
         << setw(15) << "NAMA HEWAN" 
         << setw(12) << "JENIS" 
         << setw(15) << "LAYANAN" 
         << setw(15) << "HARGA" 
         << setw(15) << "STATUS" 
         << setw(15) << "PEMILIK" << endl;
    
    cout << string(103, '=') << endl;

    for (int i = 0; i < jumlah; i++) {
        cout << left 
             << setw(6) << (arr + i)->id 
             << setw(15) << (arr + i)->namaHewan 
             << setw(12) << (arr + i)->jenisHewan 
             << setw(15) << (arr + i)->jenisLayanan 
             << "Rp " << setw(8) << (arr + i)->hargaLayanan 
             << setw(15) << (arr + i)->statusKesehatan 
             << setw(15) << (arr + i)->namaPemilik << endl;
    }
    cout << string(103, '=') << endl;
    cout << "Total Layanan: " << jumlah << " hewan" << endl;
}

void tambahDataDenganReferensi(LayananHewan* arr, int& count) {
    if (count >= MAX_DATA) {
        cout << "\n[!] Data penuh! Maksimal " << MAX_DATA << " data." << endl;
        return;
    }

    LayananHewan *ptr = &arr[count];

    cout << "\n========================================================================" << endl;
    cout << "        TAMBAH LAYANAN HEWAN BARU - MANAJEMEN DATA                      " << endl;
    cout << "========================================================================" << endl;
    
    cout << "ID Layanan (Angka): ";
    cin >> ptr->id;
    cin.ignore();
    
    cout << "Nama Hewan Peliharaan: ";
    getline(cin, ptr->namaHewan);
    
    cout << "Jenis Hewan (Kucing/Anjing/Kelinci/dll): ";
    getline(cin, ptr->jenisHewan);
    
    cout << "Jenis Layanan (Grooming/Vaksin/Perawatan/Medical): ";
    getline(cin, ptr->jenisLayanan);
    
    cout << "Harga Layanan (Rp): ";
    cin >> ptr->hargaLayanan;
    cin.ignore();
    
    cout << "Status Kesehatan Hewan (Sehat/Sakit): ";
    getline(cin, ptr->statusKesehatan);
    
    cout << "Nama Pemilik: ";
    getline(cin, ptr->namaPemilik);

    count++;
    cout << "\n[+] Data layanan hewan berhasil ditambahkan!" << endl;
}

void bubbleSortNama(LayananHewan* arr, int jumlah) {
    if (jumlah < 2) {
        cout << "\n[!] Data kurang untuk sorting." << endl;
        return;
    }

    bool swapped;
    for (int i = 0; i < jumlah - 1; i++) {
        swapped = false;
        for (int j = 0; j < jumlah - i - 1; j++) {
            if ((arr + j)->namaHewan > (arr + j + 1)->namaHewan) {
                swapData((arr + j), (arr + j + 1));
                swapped = true;
            }
        }
        if (!swapped) break;
    }
    cout << "\n[+] Data diurutkan berdasarkan Nama Hewan (A-Z)!" << endl;
}

void selectionSortHarga(LayananHewan* arr, int jumlah) {
    if (jumlah < 2) {
        cout << "\n[!] Data kurang untuk sorting." << endl;
        return;
    }

    for (int i = 0; i < jumlah - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < jumlah; j++) {
            if ((arr + j)->hargaLayanan < (arr + minIdx)->hargaLayanan) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            swapData((arr + i), (arr + minIdx));
        }
    }
    cout << "\n[+] Data diurutkan berdasarkan Harga Layanan (Termurah)!" << endl;
}

void sortByID(LayananHewan* arr, int jumlah) {
    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - i - 1; j++) {
            if ((arr + j)->id > (arr + j + 1)->id) {
                swapData((arr + j), (arr + j + 1));
            }
        }
    }
}

void linearSearchNama(LayananHewan* arr, int jumlah) {
    if (jumlah == 0) {
        cout << "\n[!] Data kosong." << endl;
        return;
    }

    string target;
    cout << "\n========================================================================" << endl;
    cout << "        LINEAR SEARCH - CARI NAMA HEWAN                                 " << endl;
    cout << "========================================================================" << endl;
    cout << "Masukkan Nama Hewan yang dicari: ";
    cin.ignore();
    getline(cin, target);

    bool found = false;
    cout << "\n--- Hasil Pencarian ---" << endl;
    
    for (int i = 0; i < jumlah; i++) {
        if ((arr + i)->namaHewan.find(target) != string::npos) {
            cout << "Ditemukan pada index [" << i << "]" << endl;
            cout << "  ID: " << (arr + i)->id 
                 << " | Hewan: " << (arr + i)->namaHewan 
                 << " | Layanan: " << (arr + i)->jenisLayanan << endl;
            cout << "  Pemilik: " << (arr + i)->namaPemilik 
                 << " | Status: " << (arr + i)->statusKesehatan << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "[-] Hewan tidak ditemukan dalam data layanan." << endl;
    }
}

void fibonacciSearchID(LayananHewan* arr, int jumlah) {
    if (jumlah == 0) {
        cout << "\n[!] Data kosong." << endl;
        return;
    }

    sortByID(arr, jumlah);
    cout << "\n[i] Data diurutkan berdasarkan ID untuk Fibonacci Search..." << endl;

    int target;
    cout << "\n========================================================================" << endl;
    cout << "        FIBONACCI SEARCH - CARI ID LAYANAN                              " << endl;
    cout << "========================================================================" << endl;
    cout << "Masukkan ID Layanan Hewan: ";
    cin >> target;

    int n = jumlah;
    int fibM2 = 0;
    int fibM1 = 1;
    int fibM = fibM2 + fibM1;

    while (fibM < n) {
        fibM2 = fibM1;
        fibM1 = fibM;
        fibM = fibM2 + fibM1;
    }

    int offset = -1;
    int iterasi = 1;
    bool found = false;

    cout << "\n--- Proses Fibonacci Search ---" << endl;
    cout << string(80, '-') << endl;

    while (fibM > 1) {
        int i = min(offset + fibM2, n - 1);

        cout << "Iterasi " << iterasi << ":" << endl;
        cout << "  Fib(M) = " << fibM << ", Fib(M-1) = " << fibM1 << ", Fib(M-2) = " << fibM2 << endl;
        cout << "  Offset = " << offset << ", Index yang dicek (i) = " << i << endl;
        cout << "  Nilai arr[" << i << "] = " << (arr + i)->id << ", Target = " << target << endl;

        if ((arr + i)->id < target) {
            cout << "  -> " << (arr + i)->id << " < " << target << ", buang KIRI, geser KANAN" << endl;
            fibM = fibM1;
            fibM1 = fibM2;
            fibM2 = fibM - fibM1;
            offset = i;
        }
        else if ((arr + i)->id > target) {
            cout << "  -> " << (arr + i)->id << " > " << target << ", buang KANAN, geser KIRI" << endl;
            fibM = fibM2;
            fibM1 = fibM1 - fibM2;
            fibM2 = fibM - fibM1;
        }
        else {
            cout << "  -> DITEMUKAN pada index " << i << endl;
            found = true;
            cout << string(80, '-') << endl;
            cout << "\n[+] HASIL PENCARIAN:" << endl;
            cout << "  ID: " << (arr + i)->id 
                 << " | Hewan: " << (arr + i)->namaHewan 
                 << " | Jenis: " << (arr + i)->jenisHewan << endl;
            cout << "  Layanan: " << (arr + i)->jenisLayanan 
                 << " | Harga: Rp " << (arr + i)->hargaLayanan << endl;
            cout << "  Pemilik: " << (arr + i)->namaPemilik << endl;
            return;
        }
        cout << string(80, '-') << endl;
        iterasi++;
    }

    if (fibM1 == 1 && (offset + 1) < n && (arr + offset + 1)->id == target) {
        cout << "\n[+] DITEMUKAN pada index " << (offset + 1) << endl;
        return;
    }

    cout << "\n[-] ID Layanan tidak ditemukan." << endl;
}

void tampilSemua() {
    tampilSemuaDenganPointer(dataLayanan, countData);
}

void menu() {
    int pilihan;
    do {
        cout << "\n============================================================================" << endl;
        cout << "   MANAJEMEN DATA LAYANAN KEPERLUAN & PERAWATAN HEWAN PELIHARAAN            " << endl;
        cout << "============================================================================" << endl;
        cout << " 1. Tambah Data Layanan Hewan Baru                                          " << endl;
        cout << " 2. Tampil Semua Data (Menggunakan Pointer)                                 " << endl;
        cout << " 3. Bubble Sort - Urut Nama Hewan (A-Z)                                     " << endl;
        cout << " 4. Selection Sort - Urut Harga Layanan (Termurah)                          " << endl;
        cout << " 5. Linear Search - Cari Nama Hewan                                         " << endl;
        cout << " 6. Fibonacci Search - Cari ID Layanan                                      " << endl;
        cout << " 0. Keluar                                                                  " << endl;
        cout << "============================================================================" << endl;
        cout << "  Pilih Menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                tambahDataDenganReferensi(dataLayanan, countData);
                break;
            case 2:
                tampilSemua();
                break;
            case 3:
                bubbleSortNama(dataLayanan, countData);
                tampilSemua();
                break;
            case 4:
                selectionSortHarga(dataLayanan, countData);
                tampilSemua();
                break;
            case 5:
                linearSearchNama(dataLayanan, countData);
                break;
            case 6:
                fibonacciSearchID(dataLayanan, countData);
                break;
            case 0: 
                cout << "\n  Terima kasih telah menggunakan sistem manajemen data!" << endl; 
                cout << "  Semoga hewan peliharaan Anda selalu sehat!" << endl;
                break;
            default: 
                cout << "\n  [!] Pilihan tidak valid!" << endl; 
        }
    } while (pilihan != 0);
}

int main() {
    cout << "\n  ========================================================================" << endl;
    cout << "          SELAMAT DATANG DI SISTEM MANAJEMEN DATA HEWAN PELIHARAAN        " << endl;
    cout << "          Layanan Keperluan & Perawatan Hewan Peliharaan                  " << endl;
    cout << "  ========================================================================" << endl;
    cout << "\n  Silakan tambah data hewan terlebih dahulu!" << endl;

    menu();
    return 0;
}
#include <iostream>
#include <string>
#include <iomanip>
#include <algorithm>
#include <limits>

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

struct DataPasien {
    int idHewan;
    string namaHewan;
    string namaPemilik;
    string tindakanMedis;
};

const int MAX_DATA = 100;
LayananHewan dataLayanan[MAX_DATA];
int countData = 0;

const int MAX_QUEUE = 50;
DataPasien antrian[MAX_QUEUE];
int qFront = -1, qRear = -1;

const int MAX_STACK = 50;
DataPasien riwayat[MAX_STACK];
int stackTop = -1;

void clearBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int safeReadInt(const string& prompt) {
    int val;
    cout << prompt;
    while (!(cin >> val)) {
        cout << "[!] Input harus berupa angka. Silakan ulangi: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    clearBuffer();
    return val;
}

double safeReadDouble(const string& prompt) {
    double val;
    cout << prompt;
    while (!(cin >> val)) {
        cout << "[!] Input harus berupa angka. Silakan ulangi: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    clearBuffer();
    return val;
}

string safeReadString(const string& prompt) {
    string val;
    cout << prompt;
    getline(cin, val);
    while (val.empty()) {
        cout << "[!] Input tidak boleh kosong. Masukkan lagi: ";
        getline(cin, val);
    }
    return val;
}

void swapData(LayananHewan* a, LayananHewan* b) {
    LayananHewan temp = *a;
    *a = *b;
    *b = temp;
}

void tampilData(LayananHewan* arr, int jumlah) {
    if (jumlah == 0) {
        cout << "\n[!] Data layanan hewan masih kosong.\n";
        return;
    }
    cout << "\n============================================================================" << endl;
    cout << "           PAWCARE PETSHOP - DAFTAR LAYANAN PERAWATAN HEWAN                 " << endl;
    cout << "============================================================================" << endl;
    cout << left << setw(6) << "ID" << setw(16) << "NAMA HEWAN" << setw(12) << "JENIS"
         << setw(16) << "LAYANAN" << setw(14) << "HARGA" << setw(14) << "STATUS"
         << setw(15) << "PEMILIK" << endl;
    cout << string(103, '=') << endl;
    for (int i = 0; i < jumlah; i++) {
        LayananHewan* ptr = arr + i;
        cout << left << setw(6) << ptr->id << setw(16) << ptr->namaHewan << setw(12) << ptr->jenisHewan
             << setw(16) << ptr->jenisLayanan << "Rp " << setw(10) << fixed << setprecision(0) << ptr->hargaLayanan
             << setw(14) << ptr->statusKesehatan << setw(15) << ptr->namaPemilik << endl;
    }
    cout << string(103, '=') << endl;
    cout << "Total Data: " << jumlah << " layanan\n";
}

void tambahData() {
    if (countData >= MAX_DATA) {
        cout << "\n[!] Kapasitas data penuh (" << MAX_DATA << ").\n";
        return;
    }
    cout << "\n========================================================================" << endl;
    cout << "        TAMBAH DATA HEWAN BARU - PAWCARE PETSHOP                        " << endl;
    cout << "========================================================================" << endl;
    int newId;
    while (true) {
        newId = safeReadInt("ID Layanan (Angka Unik): ");
        bool dup = false;
        for (int i = 0; i < countData; i++) {
            if ((dataLayanan + i)->id == newId) {
                dup = true;
                break;
            }
        }
        if (dup) {
            cout << "[!] ID " << newId << " sudah terdaftar. Gunakan ID lain.\n";
        } else {
            break;
        }
    }
    LayananHewan* ptr = dataLayanan + countData;
    ptr->id = newId;
    ptr->namaHewan      = safeReadString("Nama Hewan: ");
    ptr->jenisHewan     = safeReadString("Jenis Hewan: ");
    ptr->jenisLayanan   = safeReadString("Jenis Layanan: ");
    ptr->hargaLayanan   = safeReadDouble("Harga (Rp): ");
    ptr->statusKesehatan= safeReadString("Status (Sehat/Sakit): ");
    ptr->namaPemilik    = safeReadString("Nama Pemilik: ");
    countData++;
    cout << "\n[+] Data berhasil ditambahkan!\n";
}

void linearSearchNama() {
    if (countData == 0) {
        cout << "\n[!] Data kosong.\n";
        return;
    }
    string target = safeReadString("Masukkan Nama Hewan yang dicari: ");
    bool found = false;
    cout << "\n--- Hasil Linear Search [O(n)] ---\n";
    for (int i = 0; i < countData; i++) {
        LayananHewan* ptr = dataLayanan + i;
        if (ptr->namaHewan.find(target) != string::npos) {
            cout << "Ditemukan pada index [" << i << "] | ID: " << ptr->id
                 << " | Hewan: " << ptr->namaHewan
                 << " | Pemilik: " << ptr->namaPemilik << endl;
            found = true;
        }
    }
    if (!found) cout << "[-] Hewan tidak ditemukan.\n";
}

void fibonacciSearchID() {
    if (countData == 0) {
        cout << "\n[!] Data kosong.\n";
        return;
    }
    LayananHewan tempArr[MAX_DATA];
    for (int i = 0; i < countData; i++) {
        tempArr[i] = *(dataLayanan + i);
    }
    sort(tempArr, tempArr + countData, [](const LayananHewan &a, const LayananHewan &b) {
        return a.id < b.id;
    });
    int target = safeReadInt("Masukkan ID Layanan yang dicari: ");
    int n = countData;
    int fib2 = 0, fib1 = 1, fib = fib2 + fib1;
    while (fib < n) {
        fib2 = fib1;
        fib1 = fib;
        fib = fib2 + fib1;
    }
    int offset = -1;
    bool found = false;
    cout << "\n--- Proses Fibonacci Search [O(log n)] ---\n";
    while (fib > 1) {
        int i = min(offset + fib2, n - 1);
        LayananHewan* ptr = tempArr + i;
        if (ptr->id < target) {
            fib = fib1;
            fib1 = fib2;
            fib2 = fib - fib1;
            offset = i;
        } else if (ptr->id > target) {
            fib = fib2;
            fib1 = fib1 - fib2;
            fib2 = fib - fib1;
        } else {
            found = true;
            cout << "  -> DITEMUKAN di index " << i << "\n";
            break;
        }
    }
    if (!found && fib1 == 1 && offset + 1 < n && (tempArr + offset + 1)->id == target) {
        found = true;
        cout << "  -> DITEMUKAN pada sisa pengecekan!\n";
    }
    if (found) {
        for (int i = 0; i < n; i++) {
            if ((tempArr + i)->id == target) {
                LayananHewan* ptr = tempArr + i;
                cout << "\n[+] HASIL PENCARIAN:" << endl;
                cout << "  ID: " << ptr->id << " | Hewan: " << ptr->namaHewan << endl;
                cout << "  Layanan: " << ptr->jenisLayanan << " | Harga: Rp " << ptr->hargaLayanan << endl;
                cout << "  Pemilik: " << ptr->namaPemilik << " | Status: " << ptr->statusKesehatan << endl;
                break;
            }
        }
    } else {
        cout << "\n[-] ID Layanan tidak ditemukan.\n";
    }
}

void bubbleSortNama() {
    if (countData < 2) return;
    for (int i = 0; i < countData - 1; i++) {
        for (int j = 0; j < countData - i - 1; j++) {
            if ((dataLayanan + j)->namaHewan > (dataLayanan + j + 1)->namaHewan) {
                swapData((dataLayanan + j), (dataLayanan + j + 1));
            }
        }
    }
    cout << "\n[+] Data diurutkan berdasarkan Nama Hewan (A-Z)!\n";
    tampilData(dataLayanan, countData);
}

void selectionSortHarga() {
    if (countData < 2) return;
    for (int i = 0; i < countData - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < countData; j++) {
            if ((dataLayanan + j)->hargaLayanan < (dataLayanan + minIdx)->hargaLayanan) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            swapData((dataLayanan + i), (dataLayanan + minIdx));
        }
    }
    cout << "\n[+] Data diurutkan berdasarkan Harga (Termurah)!\n";
    tampilData(dataLayanan, countData);
}

void enqueue(DataPasien* arr, int& front, int& rear, DataPasien data) {
    if (rear == MAX_QUEUE - 1) {
        cout << "[!] OVERFLOW: Antrian penuh (" << MAX_QUEUE << ").\n";
        return;
    }
    rear++;
    *(arr + rear) = data;
    if (front == -1) front = 0;
    cout << "[+] " << data.namaHewan << " berhasil masuk antrian.\n";
}

void dequeue(DataPasien* arr, int& front, int& rear, DataPasien& out) {
    if (front == -1 || front > rear) {
        cout << "[!] UNDERFLOW: Antrian kosong.\n";
        return;
    }
    out = *(arr + front);
    for (int i = front; i < rear; i++) {
        *(arr + i) = *(arr + i + 1);
    }
    rear--;
    if (front > rear) front = rear = -1;
    else front = 0;
    cout << "\nPANGGILAN DOKTER: " << out.namaHewan << " (ID: " << out.idHewan << ") silakan masuk!\n";
}

void tampilAntrian(DataPasien* arr, int front, int rear) {
    if (front == -1) {
        cout << "\n[!] Antrian kosong.\n";
        return;
    }
    cout << "\nDAFTAR ANTRIAN PEMERIKSAAN (Front -> Rear)\n";
    cout << string(60, '-') << endl;
    for (int i = front; i <= rear; i++) {
        DataPasien* ptr = arr + i;
        cout << "[" << (i - front + 1) << "] ID: " << ptr->idHewan
             << " | " << ptr->namaHewan << " | Pemilik: " << ptr->namaPemilik << endl;
    }
    cout << string(60, '-') << endl;
}

void peekQueue(DataPasien* arr, int front) {
    if (front == -1) {
        cout << "[!] Antrian kosong.\n";
        return;
    }
    DataPasien* ptr = arr + front;
    cout << "\nPEEK QUEUE: Pasien terdepan -> " << ptr->namaHewan << " (ID: " << ptr->idHewan << ")\n";
}

void pushRiwayat(DataPasien* arr, int& top, DataPasien data) {
    if (top == MAX_STACK - 1) {
        cout << "[!] OVERFLOW: Riwayat penuh (" << MAX_STACK << ").\n";
        return;
    }
    top++;
    *(arr + top) = data;
    cout << "[+] Riwayat tindakan \"" << data.tindakanMedis << "\" untuk " << data.namaHewan << " dicatat.\n";
}

void popRiwayat(DataPasien* arr, int& top, DataPasien& out) {
    if (top == -1) {
        cout << "[!] UNDERFLOW: Riwayat kosong.\n";
        return;
    }
    out = *(arr + top);
    top--;
    cout << "[-] Riwayat terakhir (\"" << out.tindakanMedis << "\" - " << out.namaHewan << ") dibatalkan.\n";
}

void tampilRiwayat(DataPasien* arr, int top) {
    if (top == -1) {
        cout << "\n[!] Riwayat kosong.\n";
        return;
    }
    cout << "\nRIWAYAT TINDAKAN MEDIS (Terbaru -> Terlama)\n";
    cout << string(70, '-') << endl;
    for (int i = top; i >= 0; i--) {
        DataPasien* ptr = arr + i;
        cout << "[#" << (top - i + 1) << "] ID: " << ptr->idHewan
             << " | " << ptr->namaHewan << " -> " << ptr->tindakanMedis << endl;
    }
    cout << string(70, '-') << endl;
}

void peekRiwayat(DataPasien* arr, int top) {
    if (top == -1) {
        cout << "[!] Riwayat kosong.\n";
        return;
    }
    DataPasien* ptr = arr + top;
    cout << "\nPEEK STACK: Tindakan terakhir -> \"" << ptr->tindakanMedis << "\" (" << ptr->namaHewan << ")\n";
}

void menu() {
    int pilihan;
    do {
        cout << "\n============================================================================" << endl;
        cout << "   PAWCARE PETSHOP & DOKTER HEWAN - SISTEM MANAJEMEN DATA                   " << endl;
        cout << "============================================================================" << endl;
        cout << "  [INPUT & TAMPIL DATA]" << endl;
        cout << "  [1] Tambah Data Hewan Baru                                                  " << endl;
        cout << "  [2] Tampil Semua Data (Pointer Traversal)                                   " << endl;
        cout << "  [PENCARIAN]" << endl;
        cout << "  [3] Linear Search - Cari Nama Hewan [O(n)]                                  " << endl;
        cout << "  [4] Fibonacci Search - Cari ID Layanan [O(log n)]                           " << endl;
        cout << "  [PENGURUTAN]" << endl;
        cout << "  [5] Bubble Sort - Urut Nama (A-Z) [O(n^2)]                                  " << endl;
        cout << "  [6] Selection Sort - Urut Harga (Termurah) [O(n^2)]                         " << endl;
        cout << "  [ANTRIAN PEMERIKSAAN (Queue)]" << endl;
        cout << "  [7] Daftar Antrian (Enqueue)                                                " << endl;
        cout << "  [8] Panggil Pasien (Dequeue)                                                " << endl;
        cout << "  [9] Tampil Semua Antrian                                                    " << endl;
        cout << "  [10] Peek: Pasien Terdepan                                                  " << endl;
        cout << "  [RIWAYAT TINDAKAN (Stack)]" << endl;
        cout << "  [11] Catat Tindakan Medis (Push)                                            " << endl;
        cout << "  [12] Batalkan Tindakan Terakhir (Pop)                                       " << endl;
        cout << "  [13] Tampil Semua Riwayat                                                   " << endl;
        cout << "  [14] Peek: Tindakan Terakhir                                                " << endl;
        cout << "  [0] Keluar                                                                  " << endl;
        cout << "============================================================================" << endl;
        cout << "  Pilih Menu: ";
        while (!(cin >> pilihan)) {
            cout << "[!] Masukkan angka (0-14): ";
            cin.clear();
            clearBuffer();
        }
        clearBuffer();

        switch (pilihan) {
            case 1: tambahData(); break;
            case 2: tampilData(dataLayanan, countData); break;
            case 3: linearSearchNama(); break;
            case 4: fibonacciSearchID(); break;
            case 5: bubbleSortNama(); break;
            case 6: selectionSortHarga(); break;
            case 7: {
                if (countData == 0) {
                    cout << "[!] Tambah data hewan dulu via Menu 1.\n";
                    break;
                }
                int id = safeReadInt("ID Hewan yang masuk antrian: ");
                bool found = false;
                DataPasien p;
                for (int i = 0; i < countData; i++) {
                    if ((dataLayanan + i)->id == id) {
                        p.idHewan = id;
                        p.namaHewan = (dataLayanan + i)->namaHewan;
                        p.namaPemilik = (dataLayanan + i)->namaPemilik;
                        p.tindakanMedis = "-";
                        found = true;
                        break;
                    }
                }
                if (found) enqueue(antrian, qFront, qRear, p);
                else cout << "[-] ID tidak ditemukan.\n";
                break;
            }
            case 8: {
                DataPasien out;
                dequeue(antrian, qFront, qRear, out);
                break;
            }
            case 9: tampilAntrian(antrian, qFront, qRear); break;
            case 10: peekQueue(antrian, qFront); break;
            case 11: {
                int id = safeReadInt("ID Hewan selesai diperiksa: ");
                bool found = false;
                DataPasien p;
                for (int i = 0; i < countData; i++) {
                    if ((dataLayanan + i)->id == id) {
                        p.idHewan = id;
                        p.namaHewan = (dataLayanan + i)->namaHewan;
                        p.namaPemilik = (dataLayanan + i)->namaPemilik;
                        p.tindakanMedis = safeReadString("Tindakan Medis: ");
                        found = true;
                        break;
                    }
                }
                if (found) pushRiwayat(riwayat, stackTop, p);
                else cout << "[-] ID tidak ditemukan.\n";
                break;
            }
            case 12: {
                DataPasien out;
                popRiwayat(riwayat, stackTop, out);
                break;
            }
            case 13: tampilRiwayat(riwayat, stackTop); break;
            case 14: peekRiwayat(riwayat, stackTop); break;
            case 0:
                cout << "\n  Terima kasih telah menggunakan Pawcare Petshop!\n";
                cout << "  Semoga hewan peliharaan Anda selalu sehat.\n";
                break;
            default:
                cout << "\n  [!] Pilihan tidak valid! Silakan pilih 0-14.\n";
        }
    } while (pilihan != 0);
}

int main() {
    cout << "\n  ========================================================================" << endl;
    cout << "          SELAMAT DATANG DI PAWCARE PETSHOP & DOKTER HEWAN                " << endl;
    cout << "          Layanan Keperluan & Perawatan Hewan Peliharaan                  " << endl;
    cout << "  ========================================================================" << endl;
    cout << "\n  Silakan tambah data hewan terlebih dahulu!" << endl;
    menu();
    return 0;
}
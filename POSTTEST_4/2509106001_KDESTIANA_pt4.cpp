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

struct NodePasien {
    int    idHewan;
    string namaHewan;
    string namaPemilik;
    string tindakanMedis;
    NodePasien* next;
};

struct Queue {
    NodePasien* front;
    NodePasien* rear;
    int size;
};

struct Stack {
    NodePasien* top;
    int size;
};

const int MAX_DATA = 100;
LayananHewan dataLayanan[MAX_DATA];
int countData = 0;

Queue antrianLL  = {nullptr, nullptr, 0};
Stack riwayatLL  = {nullptr, 0};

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

NodePasien* buatNode(int id, const string& nama, const string& pemilik, const string& tindakan) {
    NodePasien* node = new NodePasien;
    node->idHewan      = id;
    node->namaHewan    = nama;
    node->namaPemilik  = pemilik;
    node->tindakanMedis= tindakan;
    node->next         = nullptr;
    return node;
}


void swapNodeData(NodePasien* a, NodePasien* b) {
    int    tmpId   = a->idHewan;       a->idHewan      = b->idHewan;       b->idHewan      = tmpId;
    string tmpNama = a->namaHewan;     a->namaHewan    = b->namaHewan;     b->namaHewan    = tmpNama;
    string tmpPem  = a->namaPemilik;   a->namaPemilik  = b->namaPemilik;   b->namaPemilik  = tmpPem;
    string tmpTin  = a->tindakanMedis; a->tindakanMedis= b->tindakanMedis; b->tindakanMedis= tmpTin;
}

void swapLayanan(LayananHewan* a, LayananHewan* b) {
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
        cout << left << setw(6) << ptr->id
             << setw(16) << ptr->namaHewan
             << setw(12) << ptr->jenisHewan
             << setw(16) << ptr->jenisLayanan
             << "Rp " << setw(10) << fixed << setprecision(0) << ptr->hargaLayanan
             << setw(14) << ptr->statusKesehatan
             << setw(15) << ptr->namaPemilik << endl;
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
            if ((dataLayanan + i)->id == newId) { dup = true; break; }
        }
        if (dup) cout << "[!] ID " << newId << " sudah terdaftar. Gunakan ID lain.\n";
        else break;
    }
    LayananHewan* ptr    = dataLayanan + countData;
    ptr->id              = newId;
    ptr->namaHewan       = safeReadString("Nama Hewan: ");
    ptr->jenisHewan      = safeReadString("Jenis Hewan: ");
    ptr->jenisLayanan    = safeReadString("Jenis Layanan: ");
    ptr->hargaLayanan    = safeReadDouble("Harga (Rp): ");
    ptr->statusKesehatan = safeReadString("Status (Sehat/Sakit): ");
    ptr->namaPemilik     = safeReadString("Nama Pemilik: ");
    countData++;
    cout << "\n[+] Data berhasil ditambahkan!\n";
}

void linearSearchNama() {
    if (countData == 0) { cout << "\n[!] Data kosong.\n"; return; }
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
    if (countData == 0) { cout << "\n[!] Data kosong.\n"; return; }
    LayananHewan tempArr[MAX_DATA];
    for (int i = 0; i < countData; i++) tempArr[i] = *(dataLayanan + i);
    sort(tempArr, tempArr + countData, [](const LayananHewan& a, const LayananHewan& b) {
        return a.id < b.id;
    });
    int target = safeReadInt("Masukkan ID Layanan yang dicari: ");
    int n = countData;
    int fib2 = 0, fib1 = 1, fib = fib2 + fib1;
    while (fib < n) { fib2 = fib1; fib1 = fib; fib = fib2 + fib1; }
    int offset = -1; bool found = false;
    cout << "\n--- Proses Fibonacci Search [O(log n)] ---\n";
    while (fib > 1) {
        int i = min(offset + fib2, n - 1);
        LayananHewan* ptr = tempArr + i;
        if (ptr->id < target) { fib = fib1; fib1 = fib2; fib2 = fib - fib1; offset = i; }
        else if (ptr->id > target) { fib = fib2; fib1 = fib1 - fib2; fib2 = fib - fib1; }
        else { found = true; cout << "  -> DITEMUKAN di index " << i << "\n"; break; }
    }
    if (!found && fib1 == 1 && offset + 1 < n && (tempArr + offset + 1)->id == target) {
        found = true; cout << "  -> DITEMUKAN pada sisa pengecekan!\n";
    }
    if (found) {
        for (int i = 0; i < n; i++) {
            if ((tempArr + i)->id == target) {
                LayananHewan* ptr = tempArr + i;
                cout << "\n[+] HASIL PENCARIAN:\n"
                     << "  ID: " << ptr->id << " | Hewan: " << ptr->namaHewan << "\n"
                     << "  Layanan: " << ptr->jenisLayanan << " | Harga: Rp " << ptr->hargaLayanan << "\n"
                     << "  Pemilik: " << ptr->namaPemilik << " | Status: " << ptr->statusKesehatan << "\n";
                break;
            }
        }
    } else cout << "\n[-] ID Layanan tidak ditemukan.\n";
}

void bubbleSortNama() {
    if (countData < 2) return;
    for (int i = 0; i < countData - 1; i++)
        for (int j = 0; j < countData - i - 1; j++)
            if ((dataLayanan + j)->namaHewan > (dataLayanan + j + 1)->namaHewan)
                swapLayanan(dataLayanan + j, dataLayanan + j + 1);
    cout << "\n[+] Data diurutkan berdasarkan Nama Hewan (A-Z)!\n";
    tampilData(dataLayanan, countData);
}

void selectionSortHarga() {
    if (countData < 2) return;
    for (int i = 0; i < countData - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < countData; j++)
            if ((dataLayanan + j)->hargaLayanan < (dataLayanan + minIdx)->hargaLayanan)
                minIdx = j;
        if (minIdx != i) swapLayanan(dataLayanan + i, dataLayanan + minIdx);
    }
    cout << "\n[+] Data diurutkan berdasarkan Harga (Termurah)!\n";
    tampilData(dataLayanan, countData);
}

void enqueue(Queue* q, int id, const string& nama, const string& pemilik) {
    NodePasien* node = buatNode(id, nama, pemilik, "-");
    if (q->rear == nullptr) {
        q->front = q->rear = node;
    } else {
        q->rear->next = node;
        q->rear       = node;
    }
    q->size++;
    cout << "[+] " << nama << " berhasil masuk antrian (posisi ke-" << q->size << ").\n";
}

void dequeue(Queue* q) {
    if (q->front == nullptr) {
        cout << "[!] UNDERFLOW: Antrian kosong, tidak ada pasien yang dapat dipanggil.\n";
        return;
    }
    NodePasien* temp = q->front;
    cout << "\nPANGGILAN DOKTER: " << temp->namaHewan
         << " (ID: " << temp->idHewan
         << ", Pemilik: " << temp->namaPemilik << ") silakan masuk!\n";
    q->front = q->front->next;
    if (q->front == nullptr) q->rear = nullptr; // list menjadi kosong
    delete temp;
    q->size--;
}

void peekQueue(Queue* q) {
    if (q->front == nullptr) {
        cout << "[!] UNDERFLOW: Antrian kosong, tidak ada pasien untuk di-peek.\n";
        return;
    }
    NodePasien* ptr = q->front;
    cout << "\nPEEK QUEUE (Front): " << ptr->namaHewan
         << " | ID: " << ptr->idHewan
         << " | Pemilik: " << ptr->namaPemilik << "\n";
}

void tampilAntrian(Queue* q) {
    if (q->front == nullptr) {
        cout << "\n[!] Antrian kosong.\n";
        return;
    }
    cout << "\nDAFTAR ANTRIAN PEMERIKSAAN (Front -> Rear) | Total: " << q->size << " pasien\n";
    cout << string(65, '-') << endl;
    NodePasien* curr = q->front;
    int urut = 1;
    while (curr != nullptr) {
        cout << "[" << urut++ << "] ID: " << curr->idHewan
             << " | " << curr->namaHewan
             << " | Pemilik: " << curr->namaPemilik << endl;
        curr = curr->next;
    }
    cout << string(65, '-') << endl;
}

void push(Stack* s, int id, const string& nama, const string& pemilik, const string& tindakan) {
    NodePasien* node = buatNode(id, nama, pemilik, tindakan);
    node->next = s->top; 
    s->top     = node;   
    s->size++;
    cout << "[+] Tindakan \"" << tindakan << "\" untuk " << nama << " berhasil dicatat.\n";
}

void pop(Stack* s) {
    if (s->top == nullptr) {
        cout << "[!] UNDERFLOW: Riwayat kosong, tidak ada tindakan yang dapat dibatalkan.\n";
        return;
    }
    NodePasien* temp = s->top;
    cout << "[-] Tindakan \"" << temp->tindakanMedis
         << "\" untuk " << temp->namaHewan << " berhasil dibatalkan/dihapus.\n";
    s->top = s->top->next;
    delete temp;
    s->size--;
}

void peekStack(Stack* s) {
    if (s->top == nullptr) {
        cout << "[!] UNDERFLOW: Riwayat kosong, tidak ada tindakan untuk di-peek.\n";
        return;
    }
    NodePasien* ptr = s->top;
    cout << "\nPEEK STACK (Top): Tindakan terakhir -> \""
         << ptr->tindakanMedis << "\" | Hewan: " << ptr->namaHewan
         << " | ID: " << ptr->idHewan << "\n";
}

void tampilRiwayat(Stack* s) {
    if (s->top == nullptr) {
        cout << "\n[!] Riwayat kosong.\n";
        return;
    }
    cout << "\nRIWAYAT TINDAKAN MEDIS (Terbaru -> Terlama) | Total: " << s->size << " record\n";
    cout << string(70, '-') << endl;
    NodePasien* curr = s->top;
    int urut = 1;
    while (curr != nullptr) {
        cout << "[#" << urut++ << "] ID: " << curr->idHewan
             << " | " << curr->namaHewan
             << " -> " << curr->tindakanMedis << endl;
        curr = curr->next;
    }
    cout << string(70, '-') << endl;
}

LayananHewan* cariLayananById(LayananHewan* arr, int count, int id) {
    for (int i = 0; i < count; i++) {
        if ((arr + i)->id == id) return arr + i;
    }
    return nullptr;
}

void freeQueue(Queue* q) {
    while (q->front != nullptr) {
        NodePasien* temp = q->front;
        q->front = q->front->next;
        delete temp;
    }
    q->rear = nullptr;
    q->size = 0;
}

void freeStack(Stack* s) {
    while (s->top != nullptr) {
        NodePasien* temp = s->top;
        s->top = s->top->next;
        delete temp;
    }
    s->size = 0;
}

void menu() {
    int pilihan;
    do {
        cout << "\n============================================================================" << endl;
        cout << "   PAWCARE PETSHOP & DOKTER HEWAN - SISTEM MANAJEMEN DATA                   " << endl;
        cout << "============================================================================" << endl;
        cout << "  [1] Tambah Data Hewan Baru" << endl;
        cout << "  [2] Tampil Semua Data Layanan" << endl;
        cout << "  [PENCARIAN]" << endl;
        cout << "  [3] Linear Search  - Cari Nama Hewan " << endl;
        cout << "  [4] Fibonacci Search - Cari ID Layanan " << endl;
        cout << "  [PENGURUTAN]" << endl;
        cout << "  [5] Bubble Sort    - Urut Nama (A-Z)" << endl;
        cout << "  [6] Selection Sort - Urut Harga Termurah " << endl;
        cout << "  [7]  Daftar Antrian     (Enqueue)" << endl;
        cout << "  [8]  Panggil Pasien     (Dequeue)" << endl;
        cout << "  [9]  Tampil Semua Antrian" << endl;
        cout << "  [10] Peek: Pasien Terdepan" << endl;
        cout << "  [11] Catat Tindakan Medis (Push)" << endl;
        cout << "  [12] Batalkan Tindakan    (Pop)" << endl;
        cout << "  [13] Tampil Semua Riwayat" << endl;
        cout << "  [14] Peek: Tindakan Terakhir" << endl;
        cout << "  [0]  Keluar" << endl;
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
                LayananHewan* found = cariLayananById(dataLayanan, countData, id);
                if (found)
                    enqueue(&antrianLL, found->id, found->namaHewan, found->namaPemilik);
                else
                    cout << "[-] ID tidak ditemukan.\n";
                break;
            }
            case 8:  dequeue(&antrianLL); break;
            case 9:  tampilAntrian(&antrianLL); break;
            case 10: peekQueue(&antrianLL); break;
            case 11: {
                if (countData == 0) {
                    cout << "[!] Tambah data hewan dulu via Menu 1.\n";
                    break;
                }
                int id = safeReadInt("ID Hewan selesai diperiksa: ");
                LayananHewan* found = cariLayananById(dataLayanan, countData, id);
                if (found) {
                    string tindakan = safeReadString("Tindakan Medis: ");
                    push(&riwayatLL, found->id, found->namaHewan, found->namaPemilik, tindakan);
                } else {
                    cout << "[-] ID tidak ditemukan.\n";
                }
                break;
            }
            case 12: pop(&riwayatLL); break;
            case 13: tampilRiwayat(&riwayatLL); break;
            case 14: peekStack(&riwayatLL); break;
            case 0:
                freeQueue(&antrianLL);
                freeStack(&riwayatLL);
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
    cout << "         SELAMAT DATANG DI PAWCARE PETSHOP & DOKTER HEWAN                 " << endl;
    cout << "  ========================================================================" << endl;
    cout << "\n  Silakan tambah data hewan terlebih dahulu!\n";
    menu();
    return 0;
}

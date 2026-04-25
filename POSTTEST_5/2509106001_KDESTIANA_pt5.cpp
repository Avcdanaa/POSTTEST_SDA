#include <iostream>
#include <string>
using namespace std;

struct BarangNode {
    string namaBarang;
    int stok;
    BarangNode* next;

    BarangNode(string nama, int jumlah) {
        namaBarang = nama;
        stok = jumlah;
        next = nullptr;
    }
};

BarangNode* tambahBarang(BarangNode* head, string nama, int jumlah) {
    BarangNode* newNode = new BarangNode(nama, jumlah);
    if (head == nullptr) {
        newNode->next = newNode; 
        return newNode;
    }
    
    BarangNode* temp = head;
    while (temp->next != head) {
        temp = temp->next;
    }

    temp->next = newNode;
    newNode->next = head;
    return head;
}

void tampilkanStokSembako(BarangNode* head) {
    // BAGIAN YANG DIKERJAKAN 
    // 1. Base case: Jika head adalah nullptr, cetak "Gudang kosong." dan return.
    if (head == nullptr) {
        cout << "Gudang kosong." << endl;
        return;
    }
    // 2. Gunakan pointer sementara (temp) yang dimulai dari head
    BarangNode* temp = head;
    do {
        // 3. Lakukan perulangan do-while untuk mencetak namaBarang dan stok
        cout << "- " << temp->namaBarang << ": " << temp->stok << endl;
        // 4. Pindah ke node berikutnya 
        temp = temp->next;
    } while (temp != head); // 5. Berhenti saat sudah satu putaran penuh kembali ke head
}

int main() {
    BarangNode* head = nullptr;
    
    head = tambahBarang(head, "Beras", 50);
    head = tambahBarang(head, "Minyak Goreng", 30);
    head = tambahBarang(head, "Gula Pasir", 20);
    head = tambahBarang(head, "Tepung Terigu", 15);

    cout << "Daftar Stok Sembako:" << endl;
    tampilkanStokSembako(head); 
 
    return 0;
}
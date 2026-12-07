#ifndef HASHTABLE_H
#define HASHTABLE_H
#include <vector>
#include "Paket.h"
using namespace std;

const int TABLE_SIZE = 31; // bilangan prima supaya semua slot bisa dijangkau

class HashPaket {
private:
    struct Slot {
        bool terisi;
        Paket data;
    };
    vector<Slot> tabel;
    int jumlah;

    // Fungsi hash pertama 
    int hash1(int key) { return key % TABLE_SIZE; }

    // Fungsi hash kedua tidak pernah 0
    int hash2(int key) { return 7 - (key % 7); }

public:
    HashPaket() : tabel(TABLE_SIZE, Slot{false, Paket{}}), jumlah(0) {}

    bool insert(const Paket &p) {
        int index = hash1(p.id);
        int step = hash2(p.id);
        for (int i = 0; i < TABLE_SIZE; i++) {
            if (!tabel[index].terisi) {
                tabel[index] = {true, p};
                jumlah++;
                return true;
            }
            if (tabel[index].data.id == p.id) { // ID sudah ada -> perbarui
                tabel[index].data = p;
                return true;
            }
            index = (index + step) % TABLE_SIZE;
        }
        return false; // tabel penuh
    }

    // Mengembalikan pointer ke paket (nullptr jika tidak ada).
    Paket* cari(int id, int &percobaan) {
        int index = hash1(id);
        int step = hash2(id);
        percobaan = 0;
        for (int i = 0; i < TABLE_SIZE; i++) {
            percobaan++;
            if (!tabel[index].terisi) return nullptr;
            if (tabel[index].data.id == id) return &tabel[index].data;
            index = (index + step) % TABLE_SIZE;
        }
        return nullptr;
    }

    int ukuran() { return jumlah; }

    // Tampilkan isi tabel (untuk demonstrasi struktur hash)
    void tampilkanTabel() {
        cout << left << setw(8) << "Slot" << setw(8) << "ID" << "Nama Paket\n";
        garis('-', 60);
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << left << setw(8) << i;
            if (tabel[i].terisi)
                cout << setw(8) << tabel[i].data.id << tabel[i].data.nama << "\n";
            else
                cout << setw(8) << "-" << "(kosong)\n";
        }
    }
};

#endif
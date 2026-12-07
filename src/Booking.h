#ifndef BOOKING_H
#define BOOKING_H
#include <vector>
#include <list>
#include "Paket.h"
using namespace std;

//  Keranjang (itinerary) berbasis array 
class Keranjang {
private:
    vector<Paket> item;
public:
    bool sudahAda(int id) {
        for (const Paket &p : item) if (p.id == id) return true;
        return false;
    }
    bool tambah(const Paket &p) {
        if (sudahAda(p.id)) return false;
        item.push_back(p);
        return true;
    }
    // Hapus berdasarkan ID, geser elemen setelahnya ke kiri
    bool hapus(int id) {
        for (size_t i = 0; i < item.size(); i++) {
            if (item[i].id == id) {
                item.erase(item.begin() + i);
                return true;
            }
        }
        return false;
    }
    long long total() {
        long long t = 0;
        for (const Paket &p : item) t += p.harga;
        return t;
    }
    bool kosong() { return item.empty(); }
    const vector<Paket>& daftar() { return item; }
    void kosongkan() { item.clear(); }
};

//  Riwayat pemesanan berbasis Hash Table 
struct Booking {
    string idBooking;
    string namaPemesan;
    vector<Paket> item;
    long long total;
};

class RiwayatBooking {
private:
    static const int UKURAN = 13;
    vector<list<Booking>> bucket;   // separate chaining
    vector<string> urutan;          // menyimpan urutan pembuatan (untuk daftar semua)
    int counter;

    // Hash string untuk menyelesaikan tabrakan (collision) dengan polinomial sederhana
    int hashString(const string &s) {
        long long h = 0;
        for (char c : s) h = (h * 31 + c) % UKURAN;
        return (int)h;
    }
public:
    RiwayatBooking() : bucket(UKURAN), counter(0) {}

    // Membuat ID Booking otomatis: BK001, BK002, 
    string buatId() {
        counter++;
        string angka = to_string(counter);
        while (angka.size() < 3) angka = "0" + angka;
        return "BK" + angka;
    }

    void simpan(const Booking &b) {
        bucket[hashString(b.idBooking)].push_back(b);
        urutan.push_back(b.idBooking);
    }

    Booking* cari(const string &id) {
        string kunci = id;
        for (char &c : kunci) c = toupper((unsigned char)c);
        for (Booking &b : bucket[hashString(kunci)])
            if (b.idBooking == kunci) return &b;
        return nullptr;
    }

    const vector<string>& daftarId() { return urutan; }
};

void cetakBooking(const Booking &b) {
    garis('=');
    cout << "ID Booking  : " << b.idBooking << "\n";
    cout << "Pemesan     : " << b.namaPemesan << "\n";
    cetakTabel(b.item);
    cout << "TOTAL BAYAR : " << formatRupiah(b.total) << "\n";
    garis('=');
}

#endif
#ifndef PAKET_H
#define PAKET_H
#include <string>
#include <vector>
#include <iomanip>
#include <iostream>
#include "Util.h"
using namespace std;

struct Paket {
    int id;
    string nama;
    string kategori;
    long long harga;
};

// Data 20 paket wisata 
vector<Paket> muatDataPaket() {
    return {
        {201, "Trekking Air Terjun Sipiso-piso", "Alam", 150000},
        {202, "Camping Bukit Holbung", "Alam", 200000},
        {203, "Snorkeling Pulau Weh", "Alam", 350000},
        {204, "Sunrise Gunung Sibayak", "Alam", 175000},
        {205, "Wisata Danau Toba & Samosir", "Alam", 250000},
        {206, "Tur Kuliner Malam Merdeka Walk", "Kuliner", 120000},
        {207, "Wisata Kopi Tradisional Sidikalang", "Kuliner", 95000},
        {208, "Food Tour Durian & Seafood", "Kuliner", 180000},
        {209, "Kelas Masak Masakan Tradisional", "Kuliner", 220000},
        {210, "Jajanan Pasar Lama Heritage", "Kuliner", 85000},
        {211, "Tur Istana Maimun & Masjid Raya", "Sejarah", 75000},
        {212, "Kunjungan Museum Negeri", "Sejarah", 50000},
        {213, "Wisata Rumah Tjong A Fie", "Sejarah", 65000},
        {214, "Napak Tilas Desa Adat Huta Siallagan", "Sejarah", 110000},
        {215, "Eksplorasi Benteng & Gedung Tua", "Sejarah", 90000},
        {216, "Tiket Terusan Mikie Funland", "Hiburan", 135000},
        {217, "Wahana Air Waterpark", "Hiburan", 100000},
        {218, "Konser Musik & Festival Budaya", "Hiburan", 275000},
        {219, "Taman Hiburan Malam & Bianglala", "Hiburan", 80000},
        {220, "Wahana Outbound & Flying Fox", "Hiburan", 160000}
    };
}

void cetakHeaderTabel() {
    garis('-');
    cout << left << setw(6) << "ID" << setw(38) << "Nama Paket Wisata"
         << setw(10) << "Kategori" << right << setw(14) << "Harga Tiket" << "\n";
    garis('-');
}

void cetakBaris(const Paket &p) {
    cout << left << setw(6) << p.id << setw(38) << p.nama
         << setw(10) << p.kategori << right << setw(14) << formatRupiah(p.harga) << "\n";
}

void cetakTabel(const vector<Paket> &data) {
    cetakHeaderTabel();
    for (const Paket &p : data) cetakBaris(p);
    garis('-');
    cout << "Total: " << data.size() << " paket\n";
}

#endif
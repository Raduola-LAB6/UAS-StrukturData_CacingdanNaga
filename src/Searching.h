#ifndef SEARCHING_H
#define SEARCHING_H

#include <vector>
#include "Paket.h"
#include "Sorting.h"
using namespace std;

// Linear Search untuk cari semua paket yang namanya mengandung kata kunci
vector<Paket> linearSearchNama(const vector<Paket> &data, const string &kataKunci) {
    vector<Paket> hasil;
    string kunci = toLower(kataKunci);
    for (const Paket &p : data) {
        if (toLower(p.nama).find(kunci) != string::npos)
            hasil.push_back(p);
    }
    return hasil;
}

// Binary Search mencari indeks pertama dengan harga >= nilai (data harus terurut naik)
int batasBawah(const vector<Paket> &arr, long long nilai) {
    int kiri = 0, kanan = (int)arr.size();
    while (kiri < kanan) {
        int tengah = kiri + (kanan - kiri) / 2;
        if (arr[tengah].harga < nilai) kiri = tengah + 1;
        else kanan = tengah;
    }
    return kiri;
}

// Binary Search mencari indeks pertama dengan harga > nilai
int batasAtas(const vector<Paket> &arr, long long nilai) {
    int kiri = 0, kanan = (int)arr.size();
    while (kiri < kanan) {
        int tengah = kiri + (kanan - kiri) / 2;
        if (arr[tengah].harga <= nilai) kiri = tengah + 1;
        else kanan = tengah;
    }
    return kiri;
}

// Cari semua paket dengan hargaMin <= harga <= hargaMax
vector<Paket> binarySearchRentang(const vector<Paket> &data, long long hargaMin, long long hargaMax) {
    vector<Paket> terurut = data;
    mergeSort(terurut, 0, (int)terurut.size() - 1, hargaNaik); // syarat binary search
    int awal = batasBawah(terurut, hargaMin);
    int akhir = batasAtas(terurut, hargaMax);
    return vector<Paket>(terurut.begin() + awal, terurut.begin() + akhir);
}

#endif
#ifndef SORTING_H
#define SORTING_H
#include <vector>
#include "Paket.h"
using namespace std;

// Pembanding true jika a harus berada SEBELUM b
typedef bool (*Pembanding)(const Paket &a, const Paket &b);

// Gabungkan dua bagian yang sudah terurut
void gabung(vector<Paket> &arr, int kiri, int tengah, int kanan, Pembanding sebelum) {
    vector<Paket> L(arr.begin() + kiri, arr.begin() + tengah + 1);
    vector<Paket> R(arr.begin() + tengah + 1, arr.begin() + kanan + 1);
    size_t i = 0, j = 0;
    int k = kiri;
    while (i < L.size() && j < R.size()) {
        // jika R[j] harus sebelum L[i], ambil R; selain itu ambil L (menjaga stabilitas)
        if (sebelum(R[j], L[i])) arr[k++] = R[j++];
        else arr[k++] = L[i++];
    }
    while (i < L.size()) arr[k++] = L[i++];
    while (j < R.size()) arr[k++] = R[j++];
}

void mergeSort(vector<Paket> &arr, int kiri, int kanan, Pembanding sebelum) {
    if (kiri >= kanan) return;
    int tengah = kiri + (kanan - kiri) / 2;
    mergeSort(arr, kiri, tengah, sebelum);
    mergeSort(arr, tengah + 1, kanan, sebelum);
    gabung(arr, kiri, tengah, kanan, sebelum);
}

//  Aturan pengurutan 
bool kategoriLaluHargaNaik(const Paket &a, const Paket &b) {
    if (a.kategori != b.kategori) return a.kategori < b.kategori;
    return a.harga < b.harga;
}
bool kategoriLaluHargaTurun(const Paket &a, const Paket &b) {
    if (a.kategori != b.kategori) return a.kategori < b.kategori;
    return a.harga > b.harga;
}
bool hargaNaik(const Paket &a, const Paket &b)  { return a.harga < b.harga; }
bool hargaTurun(const Paket &a, const Paket &b) { return a.harga > b.harga; }

#endif
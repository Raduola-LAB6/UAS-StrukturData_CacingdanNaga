#include <iostream>
#include <vector>
#include "src/Util.h"
#include "src/Paket.h"
#include "src/HashTable.h"
#include "src/Sorting.h"
#include "src/Searching.h"
#include "src/Booking.h"
#include "src/Graph.h"
using namespace std;

const long long TARIF_PER_KM = 3500;

// Data global aplikasi
vector<Paket> daftarPaket;
HashPaket hashPaket;
Keranjang keranjang;
RiwayatBooking riwayat;
Graph peta(10);

//  Inisialisasi 
void inisialisasi() {
    daftarPaket = muatDataPaket();
    for (const Paket &p : daftarPaket) hashPaket.insert(p);

    // Graf dari gambar soal (jarak dalam km)
    peta.tambahEdge(0, 1, 5);
    peta.tambahEdge(0, 2, 3);
    peta.tambahEdge(0, 4, 7);
    peta.tambahEdge(1, 3, 4);
    peta.tambahEdge(1, 5, 6);
    peta.tambahEdge(2, 4, 2);
    peta.tambahEdge(2, 6, 9);
    peta.tambahEdge(3, 5, 3);
    peta.tambahEdge(3, 7, 8);
    peta.tambahEdge(4, 6, 5);
    peta.tambahEdge(4, 8, 6);
    peta.tambahEdge(5, 7, 4);
    peta.tambahEdge(5, 9, 7);
    peta.tambahEdge(6, 8, 3);
    peta.tambahEdge(7, 9, 2);
    peta.tambahEdge(8, 9, 5);
    peta.urutkanTetangga();
}

string namaTitik(int i) {
    return i == 0 ? "Titik 0 (Bandara/Terminal Pusat)" : "Titik " + to_string(i);
}

//  Sorting 
void menuSorting() {
    cout << "\n=== URUTKAN PAKET WISATA ===\n";
    cout << "1. Kategori (A-Z), lalu harga termurah ke termahal\n";
    cout << "2. Kategori (A-Z), lalu harga termahal ke termurah\n";
    cout << "3. Harga termurah ke termahal (semua kategori)\n";
    cout << "4. Harga termahal ke termurah (semua kategori)\n";
    long long pilih = bacaAngka("Pilih (1-4): ");

    Pembanding aturan = nullptr;
    string judul;
    switch (pilih) {
        case 1: aturan = kategoriLaluHargaNaik;  judul = "Kategori A-Z, harga termurah"; break;
        case 2: aturan = kategoriLaluHargaTurun; judul = "Kategori A-Z, harga termahal"; break;
        case 3: aturan = hargaNaik;              judul = "Harga termurah -> termahal"; break;
        case 4: aturan = hargaTurun;             judul = "Harga termahal -> termurah"; break;
        default: cout << "Pilihan tidak valid.\n"; return;
    }

    vector<Paket> salinan = daftarPaket; // data asli tidak diubah
    mergeSort(salinan, 0, (int)salinan.size() - 1, aturan);
    cout << "\nHasil pengurutan (Merge Sort): " << judul << "\n";
    cetakTabel(salinan);
}

//   Hash untuk mencari berdasarkan ID 
void menuCariId() {
    cout << "\n=== CARI PAKET BERDASARKAN ID (HASH TABLE) ===\n";
    int id = (int)bacaAngka("Masukkan ID Paket (mis. 201): ");
    int percobaan;
    Paket *p = hashPaket.cari(id, percobaan);
    if (p) {
        cout << "\nPaket ditemukan (" << percobaan << " slot diperiksa):\n";
        cetakHeaderTabel();
        cetakBaris(*p);
        garis('-');
    } else {
        cout << "\nPaket dengan ID " << id << " tidak ditemukan ("
             << percobaan << " slot diperiksa).\n";
    }
}

//  Searching 
void menuSearching() {
    cout << "\n=== CARI PAKET WISATA ===\n";
    cout << "1. Berdasarkan nama destinasi (Linear Search)\n";
    cout << "2. Berdasarkan kisaran harga  (Binary Search)\n";
    long long pilih = bacaAngka("Pilih (1-2): ");

    if (pilih == 1) {
        string kunci = bacaTeks("Kata kunci nama destinasi: ");
        if (kunci.empty()) { cout << "Kata kunci tidak boleh kosong.\n"; return; }
        vector<Paket> hasil = linearSearchNama(daftarPaket, kunci);
        if (hasil.empty()) cout << "Tidak ada paket yang cocok dengan \"" << kunci << "\".\n";
        else cetakTabel(hasil);
    } else if (pilih == 2) {
        long long hMin = bacaAngka("Harga minimum (Rp): ");
        long long hMax = bacaAngka("Harga maksimum (Rp): ");
        if (hMin > hMax) swap(hMin, hMax);
        vector<Paket> hasil = binarySearchRentang(daftarPaket, hMin, hMax);
        if (hasil.empty()) cout << "Tidak ada paket pada rentang tersebut.\n";
        else {
            cout << "Paket dengan harga " << formatRupiah(hMin) << " s/d " << formatRupiah(hMax) << ":\n";
            cetakTabel(hasil);
        }
    } else {
        cout << "Pilihan tidak valid.\n";
    }
}

//   Keranjang & Riwayat 
void tampilkanKeranjang() {
    if (keranjang.kosong()) { cout << "Itinerary masih kosong.\n"; return; }
    cetakTabel(keranjang.daftar());
    cout << "Total sementara: " << formatRupiah(keranjang.total()) << "\n";
}

void checkout() {
    if (keranjang.kosong()) { cout << "Itinerary kosong, tidak ada yang bisa dipesan.\n"; return; }
    tampilkanKeranjang();
    string nama = bacaTeks("\nNama pemesan: ");
    if (nama.empty()) { cout << "Nama pemesan wajib diisi. Checkout dibatalkan.\n"; return; }
    string konfirmasi = bacaTeks("Konfirmasi pemesanan? (y/n): ");
    if (toLower(konfirmasi) != "y") { cout << "Checkout dibatalkan.\n"; return; }

    Booking b;
    b.idBooking = riwayat.buatId();
    b.namaPemesan = nama;
    b.item = keranjang.daftar();
    b.total = keranjang.total();
    riwayat.simpan(b);
    keranjang.kosongkan();

    cout << "\nPemesanan berhasil! Simpan ID Booking Anda:\n";
    cetakBooking(b);
}

void menuKeranjang() {
    while (true) {
        cout << "\n=== ITINERARY & BOOKING ===\n";
        cout << "1. Tambah paket ke itinerary\n";
        cout << "2. Hapus paket dari itinerary\n";
        cout << "3. Lihat itinerary\n";
        cout << "4. Checkout (konfirmasi pemesanan)\n";
        cout << "5. Lihat riwayat berdasarkan ID Booking\n";
        cout << "6. Lihat semua ID Booking\n";
        cout << "0. Kembali\n";
        long long pilih = bacaAngka("Pilih: ");

        if (pilih == 0) return;
        else if (pilih == 1) {
            int id = (int)bacaAngka("ID Paket yang ditambahkan: ");
            int percobaan;
            Paket *p = hashPaket.cari(id, percobaan);
            if (!p) cout << "Paket tidak ditemukan.\n";
            else if (!keranjang.tambah(*p)) cout << "Paket sudah ada di itinerary.\n";
            else cout << "\"" << p->nama << "\" ditambahkan ke itinerary.\n";
        } else if (pilih == 2) {
            if (keranjang.kosong()) { cout << "Itinerary masih kosong.\n"; continue; }
            tampilkanKeranjang();
            int id = (int)bacaAngka("ID Paket yang dihapus: ");
            if (keranjang.hapus(id)) cout << "Paket " << id << " dihapus dari itinerary.\n";
            else cout << "Paket tersebut tidak ada di itinerary.\n";
        } else if (pilih == 3) {
            tampilkanKeranjang();
        } else if (pilih == 4) {
            checkout();
        } else if (pilih == 5) {
            string id = bacaTeks("ID Booking (mis. BK001): ");
            Booking *b = riwayat.cari(id);
            if (b) cetakBooking(*b);
            else cout << "ID Booking \"" << id << "\" tidak ditemukan.\n";
        } else if (pilih == 6) {
            if (riwayat.daftarId().empty()) cout << "Belum ada riwayat pemesanan.\n";
            else for (const string &id : riwayat.daftarId()) {
                Booking *b = riwayat.cari(id);
                cout << b->idBooking << " | " << b->namaPemesan << " | "
                     << b->item.size() << " paket | " << formatRupiah(b->total) << "\n";
            }
        } else cout << "Pilihan tidak valid.\n";
    }
}

//  5. BFS & DFS 
void menuTraversal() {
    cout << "\n=== REKOMENDASI URUTAN KUNJUNGAN (mulai dari " << namaTitik(0) << ") ===\n";
    cout << "(Tetangga dikunjungi mulai dari lokasi terdekat)\n\n";
    cout << "Daftar jalur antar titik:\n";
    peta.tampilkanAdjacency();
    cout << "\n--- BFS ---\n";
    peta.bfs(0);
    cout << "\n--- DFS ---\n";
    peta.dfs(0);
}

//  6. Shortest Path 
void menuShortestPath() {
    cout << "\n=== RUTE TERPENDEK & BIAYA TRANSPORTASI (Dijkstra) ===\n";
    cout << "Asal: " << namaTitik(0) << " | Tarif: " << formatRupiah(TARIF_PER_KM) << "/km\n";
    long long t = bacaAngka("Titik tujuan (0-9): ");
    if (t < 0 || t > 9) { cout << "Titik tujuan harus 0 sampai 9.\n"; return; }

    vector<int> dist, prev;
    peta.dijkstra(0, dist, prev);
    vector<int> jalur = peta.bangunJalur((int)t, prev);

    cout << "\nRute terpendek : ";
    for (size_t i = 0; i < jalur.size(); i++)
        cout << jalur[i] << (i + 1 < jalur.size() ? " -> " : "\n");
    cout << "Total jarak    : " << dist[t] << " km\n";
    cout << "Biaya transport: " << dist[t] << " km x " << formatRupiah(TARIF_PER_KM)
         << " = " << formatRupiah((long long)dist[t] * TARIF_PER_KM) << "\n";

    string semua = bacaTeks("\nTampilkan jarak ke semua titik? (y/n): ");
    if (toLower(semua) == "y") {
        garis('-', 50);
        cout << left << setw(10) << "Tujuan" << setw(12) << "Jarak (km)" << "Biaya\n";
        garis('-', 50);
        for (int i = 0; i < 10; i++)
            cout << left << setw(10) << i << setw(12) << dist[i]
                 << formatRupiah((long long)dist[i] * TARIF_PER_KM) << "\n";
    }
}

//  7. MST 
void menuMST() {
    cout << "\n=== JALUR SHUTTLE BUS WISATA (Minimum Spanning Tree - Kruskal) ===\n";
    int total;
    vector<EdgeMST> mst = peta.kruskal(total);
    cout << left << setw(8) << "No" << setw(16) << "Jalur" << "Jarak (km)\n";
    garis('-', 40);
    int no = 1;
    for (const EdgeMST &e : mst)
        cout << left << setw(8) << no++ << setw(16) << (to_string(e.u) + " - " + to_string(e.v)) << e.w << "\n";
    garis('-', 40);
    cout << "Jumlah jalur       : " << mst.size() << " (menghubungkan 10 titik)\n";
    cout << "Total jarak minimum: " << total << " km\n";
}

// Menu utama 
int main() {
    inisialisasi();
    while (true) {
        cout << "\n";
        garis('=');
        cout << "        NUSANTARA TOUR & TRAVEL - Sistem Pariwisata\n";
        garis('=');
        cout << " 1. Urutkan paket wisata (kategori & harga)\n";
        cout << " 2. Cari paket berdasarkan ID (Hash Table)\n";
        cout << " 3. Cari paket berdasarkan nama / harga (Searching)\n";
        cout << " 4. Itinerary & riwayat pemesanan\n";
        cout << " 5. Rekomendasi urutan kunjungan (BFS & DFS)\n";
        cout << " 6. Rute terpendek & biaya transportasi (Dijkstra)\n";
        cout << " 7. Jalur shuttle bus minimum (MST)\n";
        cout << " 8. Lihat semua paket wisata\n";
        cout << " 9. Lihat struktur Hash Table\n";
        cout << " 0. Keluar\n";
        garis('-');
        long long pilih = bacaAngka("Pilih menu: ");

        switch (pilih) {
            case 1: menuSorting(); break;
            case 2: menuCariId(); break;
            case 3: menuSearching(); break;
            case 4: menuKeranjang(); continue; // sudah punya loop sendiri
            case 5: menuTraversal(); break;
            case 6: menuShortestPath(); break;
            case 7: menuMST(); break;
            case 8: cetakTabel(daftarPaket); break;
            case 9: hashPaket.tampilkanTabel(); break;
            case 0: cout << "Terima kasih telah menggunakan Nusantara Tour & Travel!\n"; return 0;
            default: cout << "Pilihan tidak valid.\n";
        }
        tekanEnter();
    }
}

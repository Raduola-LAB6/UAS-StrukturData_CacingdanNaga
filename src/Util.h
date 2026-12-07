
#ifndef UTIL_H
#define UTIL_H
#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
using namespace std;

// mengubah menjadi rp
string formatRupiah(long long n) {
    string s = to_string(n);
    string hasil = "";
    int hitung = 0;
    for (int i = (int)s.size() - 1; i >= 0; i--) {
        hasil = s[i] + hasil;
        hitung++;
        if (hitung % 3 == 0 && i != 0) hasil = "." + hasil;
    }
    return "Rp " + hasil;
}

string toLower(string s) {
    for (char &c : s) c = tolower((unsigned char)c);
    return s;
}

string trim(const string &s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

// Baca satu baris teks
string bacaTeks(const string &prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return trim(s);
}

// Baca angka bulat dengan validasi (ulangi sampai valid)
long long bacaAngka(const string &prompt) {
    while (true) {
        string s = bacaTeks(prompt);
        if (!s.empty() && all_of(s.begin(), s.end(), ::isdigit) && s.size() < 15)
            return stoll(s);
        cout << "  [!] Input harus berupa angka (tanpa titik/koma). Coba lagi.\n";
    }
}

void garis(char c = '=', int n = 78) {
    cout << string(n, c) << "\n";
}

void tekanEnter() {
    cout << "\nTekan ENTER untuk kembali ke menu...";
    string s;
    getline(cin, s);
}

#endif
#ifndef SORTING_H
#define SORTING_H

#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <cstdlib>
#include <cctype>
#include "data.h"
using namespace std;

// ===== Fungsi bantu =====
inline string toLower(string s) {
    for (char &c : s) c = (char)tolower((unsigned char)c);
    return s;
}

inline string bacaString(const string &prompt) {
    string s;
    cout << prompt;
    if (!getline(cin, s)) { cout << "\nInput selesai.\n"; exit(0); }
    return s;
}

inline int bacaInt(const string &prompt, int minV, int maxV) {
    while (true) {
        string s = bacaString(prompt);
        try {
            size_t pos;
            int v = stoi(s, &pos);
            if (pos == s.size() && v >= minV && v <= maxV) return v;
        } catch (...) {}
        cout << "  Input tidak valid (isi angka " << minV << "-" << maxV << ").\n";
    }
}

inline int bacaIntOpsional(const string &prompt, int minV, int maxV, int tetap) {
    while (true) {
        string s = bacaString(prompt);
        if (s.empty()) return tetap;
        try {
            size_t pos;
            int v = stoi(s, &pos);
            if (pos == s.size() && v >= minV && v <= maxV) return v;
        } catch (...) {}
        cout << "  Input tidak valid (isi angka " << minV << "-" << maxV << ").\n";
    }
}

// "DD-MM-YYYY" -> YYYYMMDD
inline int kunciTanggal(const string &t) {
    if (t.size() != 10) return 0;
    try {
        return stoi(t.substr(6, 4)) * 10000 + stoi(t.substr(3, 2)) * 100 + stoi(t.substr(0, 2));
    } catch (...) { return 0; }
}

// Done (3) > In Progress (2) > Pending (1)
inline int kodeStatus(const string &s) {
    if (s == STATUS_DONE) return 3;
    if (s == STATUS_IN_PROGRESS) return 2;
    return 1;
}

// Salin linked list tugas ke vector (urutan asli tidak berubah)
inline vector<Tugas> tugasKeVector(const ListTugas &list) {
    vector<Tugas> hasil;
    for (NodeTugas *p = list.head; p != nullptr; p = p->next)
        hasil.push_back(p->data);
    return hasil;
}

// ===== Tampilan langkah =====
// saklar tampilan langkah (aman untuk C++11)
inline bool& modeLangkah() {
    static bool aktif = false;
    return aktif;
}

// cetak urutan ID saat ini, contoh: Putaran 1: [1] [3] [2]
inline void cetakUrutan(const vector<Tugas> &a, const string &ket) {
    if (!modeLangkah()) return;
    cout << "  " << ket << ": ";
    for (const Tugas &t : a) cout << "[" << t.id << "] ";
    cout << "\n";
}

// ===== Algoritma sorting =====
// dahulu(a, b) bernilai true jika a harus berada SEBELUM b
template <typename T, typename Cmp>
void bubbleSort(vector<T> &a, Cmp dahulu) {
    int n = (int)a.size();
    cetakUrutan(a, "Awal");
    for (int i = 0; i < n - 1; i++) {
        bool tukar = false;
        for (int j = 0; j < n - 1 - i; j++) {
            if (dahulu(a[j + 1], a[j])) {
                swap(a[j], a[j + 1]);
                tukar = true;
            }
        }
        cetakUrutan(a, "Putaran " + to_string(i + 1));
        if (!tukar) break;
    }
}

template <typename T, typename Cmp>
void selectionSort(vector<T> &a, Cmp dahulu) {
    int n = (int)a.size();
    cetakUrutan(a, "Awal");
    for (int i = 0; i < n - 1; i++) {
        int idx = i;
        for (int j = i + 1; j < n; j++)
            if (dahulu(a[j], a[idx])) idx = j;
        if (idx != i) swap(a[i], a[idx]);
        cetakUrutan(a, "Langkah " + to_string(i + 1));
    }
}

template <typename T, typename Cmp>
void insertionSort(vector<T> &a, Cmp dahulu) {
    int n = (int)a.size();
    cetakUrutan(a, "Awal");
    for (int i = 1; i < n; i++) {
        T kunci = a[i];
        int j = i - 1;
        while (j >= 0 && dahulu(kunci, a[j])) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = kunci;
        cetakUrutan(a, "Sisip data ke-" + to_string(i + 1));
    }
}

template <typename T, typename Cmp>
void mergeSortRek(vector<T> &a, vector<T> &tmp, int kiri, int kanan, Cmp dahulu) {
    if (kiri >= kanan) return;
    int tengah = (kiri + kanan) / 2;
    mergeSortRek(a, tmp, kiri, tengah, dahulu);
    mergeSortRek(a, tmp, tengah + 1, kanan, dahulu);
    int i = kiri, j = tengah + 1, k = kiri;
    while (i <= tengah && j <= kanan) {
        if (dahulu(a[j], a[i])) tmp[k++] = a[j++];
        else tmp[k++] = a[i++];
    }
    while (i <= tengah) tmp[k++] = a[i++];
    while (j <= kanan) tmp[k++] = a[j++];
    for (int x = kiri; x <= kanan; x++) a[x] = tmp[x];
    cetakUrutan(a, "Gabung posisi " + to_string(kiri + 1) + "-" + to_string(kanan + 1));
}

template <typename T, typename Cmp>
void mergeSort(vector<T> &a, Cmp dahulu) {
    if (a.size() < 2) return;
    cetakUrutan(a, "Awal");
    vector<T> tmp(a.size());
    mergeSortRek(a, tmp, 0, (int)a.size() - 1, dahulu);
}

// algo: 1 = Bubble, 2 = Selection, 3 = Insertion, 4 = Merge
template <typename T, typename Cmp>
void urutkan(vector<T> &a, int algo, Cmp dahulu) {
    if (algo == 1) bubbleSort(a, dahulu);
    else if (algo == 2) selectionSort(a, dahulu);
    else if (algo == 3) insertionSort(a, dahulu);
    else mergeSort(a, dahulu);
}

string namaAlgoritma(int algo);
void menuSorting(const ListTugas &daftarTugas);

#endif
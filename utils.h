#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <cctype>
#include "data.h"
using namespace std;

inline string toLower(string s) {
    for (char &c : s) c = (char)tolower((unsigned char)c);
    return s;
}

inline string bacaString(const string &prompt) {
    string s;
    cout << prompt;
    if (!getline(cin, s)) {
        cout << "\nInput selesai. Program keluar.\n";
        exit(0);
    }
    return s;
}

// Membaca angka bulat dalam rentang [minV, maxV]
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

// Sama seperti bacaInt, tapi Enter (kosong) = pakai nilai 'tetap'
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

inline bool bacaYaTidak(const string &prompt) {
    while (true) {
        string s = toLower(bacaString(prompt + " (y/n): "));
        if (s == "y" || s == "ya") return true;
        if (s == "n" || s == "tidak") return false;
        cout << "  Jawab y atau n.\n";
    }
}

inline bool semuaAngka(const string &s) {
    if (s.empty()) return false;
    for (char c : s)
        if (!isdigit((unsigned char)c)) return false;
    return true;
}

inline string bacaNIM(const string &prompt) {
    while (true) {
        string s = bacaString(prompt);
        if (semuaAngka(s)) return s;
        cout << "  NIM harus berupa angka saja.\n";
    }
}

// Merapikan teks: "  bUdi   santoso " -> "Budi Santoso"
inline string normalisasiTeks(const string &s) {
    string hasil;
    bool awalKata = true;
    for (char ch : s) {
        unsigned char c = (unsigned char)ch;
        if (isspace(c)) {
            if (!hasil.empty() && hasil.back() != ' ') hasil += ' ';
            awalKata = true;
        } else {
            hasil += (char)(awalKata ? toupper(c) : tolower(c));
            awalKata = false;
        }
    }
    if (!hasil.empty() && hasil.back() == ' ') hasil.pop_back();
    return hasil;
}

// ===== Fungsi bantu untuk Searching & Sorting (sesuai data.h) =====

// "DD-MM-YYYY" -> angka YYYYMMDD supaya bisa dibandingkan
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

// Salin linked list tugas ke vector (urutan asli di linked list tidak berubah)
inline vector<Tugas> tugasKeVector(const ListTugas &list) {
    vector<Tugas> hasil;
    for (NodeTugas *p = list.head; p != nullptr; p = p->next)
        hasil.push_back(p->data);
    return hasil;
}

#endif
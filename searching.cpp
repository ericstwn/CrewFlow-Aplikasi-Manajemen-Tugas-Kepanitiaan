#include "Searching.h"
#include "Sorting.h"
#include "Tugas.h"
#include "Anggota.h"
#include "utils.h"
#include <iostream>
using namespace std;

static bool mengandung(const string &teks, const string &kunci) {
    return toLower(teks).find(toLower(kunci)) != string::npos;
}

static void tampilTugas(const vector<Tugas> &v) {
    if (v.empty()) { cout << "Data tidak ditemukan.\n"; return; }
    tampilkanHeaderTugas();
    for (const Tugas &t : v) tampilkanBarisTugas(t);
    cout << v.size() << " data ditemukan.\n";
}

// ---------- Pencarian ----------
static void menuPencarian(const ListTugas &lt) {
    while (true) {
        cout << "\n--- PENCARIAN ---\n"
             << "1. Tugas berdasarkan ID (Binary Search)\n"
             << "2. Tugas berdasarkan nama (Linear Search)\n"
             << "3. Tugas berdasarkan penanggung jawab (Linear Search)\n"
             << "4. Anggota berdasarkan NIM\n"
             << "0. Kembali\n";
        int p = bacaInt("Pilih: ", 0, 4);
        if (p == 0) return;

        if (p == 4) {
            string nim = bacaString("NIM: ");
            string nama, divisi;
            if (cariAnggotaByNim(nim, nama, divisi))
                cout << "Ditemukan -> Nama: " << nama << " | Divisi: " << divisi << "\n";
            else
                cout << "Anggota dengan NIM " << nim << " tidak ditemukan.\n";
            continue;
        }

        vector<Tugas> vt = tugasKeVector(lt);
        if (p == 1) {
            int id = bacaInt("ID tugas: ", 1, 1000000);
            bubbleSort(vt, [](const Tugas &a, const Tugas &b) { return a.id < b.id; }); // syarat Binary Search
            int i = binarySearchId(vt, id);
            if (i < 0) cout << "Tugas dengan ID " << id << " tidak ditemukan.\n";
            else tampilTugas({vt[i]});
        } else {
            string kunci = bacaString(p == 2 ? "Nama tugas (boleh sebagian): "
                                             : "Penanggung jawab (boleh sebagian): ");
            vector<int> idx = linearSearch(vt, [&](const Tugas &t) {
                return mengandung(p == 2 ? t.nama : t.penanggungJawab, kunci);
            });
            vector<Tugas> hasil;
            for (int i : idx) hasil.push_back(vt[i]);
            tampilTugas(hasil);
        }
    }
}

// ---------- Filter ----------
static void menuFilter(const ListTugas &lt) {
    while (true) {
        cout << "\n--- FILTER TUGAS ---\n"
             << "1. Berdasarkan status\n"
             << "2. Berdasarkan prioritas\n"
             << "3. Berdasarkan divisi\n"
             << "4. Berdasarkan penanggung jawab\n"
             << "0. Kembali\n";
        int p = bacaInt("Pilih: ", 0, 4);
        if (p == 0) return;

        vector<Tugas> vt = tugasKeVector(lt);
        if (p == 1) {
            int k = bacaInt("Status (1=Pending 2=In Progress 3=Done): ", 1, 3);
            string st = (k == 1) ? STATUS_PENDING : (k == 2) ? STATUS_IN_PROGRESS : STATUS_DONE;
            tampilTugas(saring(vt, [&](const Tugas &t) { return t.status == st; }));
        } else if (p == 2) {
            int pr = bacaInt("Prioritas (1=Tinggi 2=Sedang 3=Rendah): ", 1, 3);
            tampilTugas(saring(vt, [&](const Tugas &t) { return t.prioritas == pr; }));
        } else if (p == 3) {
            string kunci = bacaString("Divisi: ");
            tampilTugas(saring(vt, [&](const Tugas &t) { return mengandung(t.divisi, kunci); }));
        } else {
            string kunci = bacaString("Penanggung jawab: ");
            tampilTugas(saring(vt, [&](const Tugas &t) { return mengandung(t.penanggungJawab, kunci); }));
        }
    }
}

void menuPencarianFilter(const ListTugas &daftarTugas) {
    while (true) {
        cout << "\n=== PENCARIAN & FILTER ===\n1. Pencarian\n2. Filter\n0. Kembali\n";
        int p = bacaInt("Pilih: ", 0, 2);
        if (p == 0) return;
        if (p == 1) menuPencarian(daftarTugas);
        else menuFilter(daftarTugas);
    }
}
#include "Sorting.h"
#include "Tugas.h"
#include <iostream>
using namespace std;

string namaAlgoritma(int algo) {
    if (algo == 1) return "Bubble Sort";
    if (algo == 2) return "Selection Sort";
    if (algo == 3) return "Insertion Sort";
    return "Merge Sort";
}

static void tampilTugas(const vector<Tugas> &v) {
    if (v.empty()) { cout << "Tidak ada data tugas.\n"; return; }
    tampilkanHeaderTugas();
    for (const Tugas &t : v) tampilkanBarisTugas(t);
    cout << v.size() << " data.\n";
}

void menuSorting(const ListTugas &daftarTugas) {
    while (true) {
        cout << "\n=== SORTING TUGAS ===\n"
             << "1. Prioritas (Tinggi -> Rendah)\n"
             << "2. Status (Done -> In Progress -> Pending)\n"
             << "3. Deadline (terbaru -> terlama)\n"
             << "4. Nama tugas (Z -> A)\n"
             << "5. Penanggung jawab (Z -> A)\n"
             << "6. Divisi (Z -> A)\n"
             << "7. ID (terbesar -> terkecil)\n"
             << "0. Kembali\n";
        int p = bacaInt("Pilih: ", 0, 7);
        if (p == 0) return;

        int algo = bacaIntOpsional("Algoritma (1=Bubble 2=Selection 3=Insertion 4=Merge) [Enter=Bubble]: ", 1, 4, 1);
        modeLangkah() = (bacaIntOpsional("Tampilkan langkah? (1=Ya, Enter=Tidak): ", 0, 1, 0) == 1);
        cout << "Diurutkan dengan " << namaAlgoritma(algo) << ":\n";

        vector<Tugas> v = tugasKeVector(daftarTugas);

        // Jika nilai pembanding sama, urutkan berdasarkan ID (ascending)
        // supaya hasil semua algoritma konsisten (termasuk Selection Sort).
        if (p == 1)
            urutkan(v, algo, [](const Tugas &a, const Tugas &b) {
                return a.prioritas != b.prioritas ? a.prioritas < b.prioritas : a.id < b.id; });
        else if (p == 2)
            urutkan(v, algo, [](const Tugas &a, const Tugas &b) {
                int x = kodeStatus(a.status), y = kodeStatus(b.status);
                return x != y ? x > y : a.id < b.id; });
        else if (p == 3)
            urutkan(v, algo, [](const Tugas &a, const Tugas &b) {
                int x = kunciTanggal(a.deadline), y = kunciTanggal(b.deadline);
                return x != y ? x > y : a.id < b.id; });
        else if (p == 4)
            urutkan(v, algo, [](const Tugas &a, const Tugas &b) {
                string x = toLower(a.nama), y = toLower(b.nama);
                return x != y ? x > y : a.id < b.id; });
        else if (p == 5)
            urutkan(v, algo, [](const Tugas &a, const Tugas &b) {
                string x = toLower(a.penanggungJawab), y = toLower(b.penanggungJawab);
                return x != y ? x > y : a.id < b.id; });
        else if (p == 6)
            urutkan(v, algo, [](const Tugas &a, const Tugas &b) {
                string x = toLower(a.divisi), y = toLower(b.divisi);
                return x != y ? x > y : a.id < b.id; });
        else
            urutkan(v, algo, [](const Tugas &a, const Tugas &b) { return a.id > b.id; });

        modeLangkah() = false;
        tampilTugas(v);
    }
}
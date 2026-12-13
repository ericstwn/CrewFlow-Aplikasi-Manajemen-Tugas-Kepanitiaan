// Program uji modul Searching & Sorting (Shafira)
#include <iostream>
#include "data.h"
#include "Tugas.h"
#include "Searching.h"
#include "Sorting.h"
#include "utils.h"
using namespace std;

static void isiTugasContoh(ListTugas &list) {
    // id, nama, penanggungJawab, divisi, deadline (DD-MM-YYYY), prioritas, deskripsi, status
    tambahTugas(list, {1, "Desain Poster",   "Budi Santoso", "Publikasi",  "20-12-2026", PRIORITAS_SEDANG, "Poster acara",   STATUS_IN_PROGRESS});
    tambahTugas(list, {2, "Sewa Sound",      "Citra Dewi",   "Perlengkapan", "15-12-2026", PRIORITAS_TINGGI, "Sound system",  STATUS_PENDING});
    tambahTugas(list, {3, "Susun Rundown",   "Andi Pratama", "Acara",      "18-12-2026", PRIORITAS_TINGGI, "Rundown acara",  STATUS_DONE});
    tambahTugas(list, {4, "Cari Sponsor",    "Dina Lestari", "Dana Usaha", "05-01-2027", PRIORITAS_RENDAH, "Proposal sponsor", STATUS_PENDING});
}

int main() {
    ListTugas daftarTugas;
    initListTugas(daftarTugas);
    isiTugasContoh(daftarTugas);

    while (true) {
        cout << "\n=== UJI SEARCHING & SORTING ===\n"
             << "1. Pencarian & Filter\n"
             << "2. Sorting\n"
             << "0. Keluar\n";
        int p = bacaInt("Pilih: ", 0, 2);
        if (p == 0) break;
        if (p == 1) menuPencarianFilter(daftarTugas);
        else menuSorting(daftarTugas);
    }

    hapusSemuaTugas(daftarTugas);
    return 0;
}
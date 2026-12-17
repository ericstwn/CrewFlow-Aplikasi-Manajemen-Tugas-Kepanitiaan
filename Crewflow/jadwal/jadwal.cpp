#include "jadwal.h"
#include "Anggota.h" 
#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;

static int idJadwalTerakhir = 0;

namespace {

bool bacaAngkaJadwal(const string& pesan, int& nilai) {
    cout << pesan;
    if (!(cin >> nilai)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input harus berupa angka.\n";
        return false;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return true;
}

bool bacaJenisJadwal(string& jenis) {
    int pilihan;
    cout << "Jenis kegiatan:\n";
    cout << "1. Rapat\n";
    cout << "2. Briefing\n";
    cout << "3. Gladi Bersih\n";
    cout << "4. Hari-H Acara\n";
    cout << "5. Lainnya\n";
    if (!bacaAngkaJadwal("Pilih jenis: ", pilihan)) return false;

    switch (pilihan) {
        case 1: jenis = "Rapat"; return true;
        case 2: jenis = "Briefing"; return true;
        case 3: jenis = "Gladi Bersih"; return true;
        case 4: jenis = "Hari-H Acara"; return true;
        case 5: jenis = "Lainnya"; return true;
        default: cout << "Pilihan jenis tidak valid.\n"; return false;
    }
}

bool bacaStatusJadwal(string& status) {
    int pilihan;
    cout << "Status jadwal:\n";
    cout << "1. Terjadwal\n";
    cout << "2. Berlangsung\n";
    cout << "3. Selesai\n";
    cout << "4. Dibatalkan\n";
    if (!bacaAngkaJadwal("Pilih status: ", pilihan)) return false;

    switch (pilihan) {
        case 1: status = "Terjadwal"; return true;
        case 2: status = "Berlangsung"; return true;
        case 3: status = "Selesai"; return true;
        case 4: status = "Dibatalkan"; return true;
        default: cout << "Pilihan status tidak valid.\n"; return false;
    }
}

void tambahJadwalMenu(ListJadwal& list) {
    Jadwal data{};
    string namaAnggota, namaDivisi;

    cout << "\n=== TAMBAH JADWAL KEGIATAN ===\n";
    if (!bacaJenisJadwal(data.jenis)) return;

    cout << "Nama kegiatan (contoh: Rapat Evaluasi Divisi): ";
    getline(cin, data.namaKegiatan);
    if (data.namaKegiatan.empty()) {
        cout << "Nama kegiatan tidak boleh kosong.\n";
        return;
    }

    cout << "NIM penanggung jawab: ";
    getline(cin, data.penanggungJawab);
    if (!cariAnggotaByNim(data.penanggungJawab, namaAnggota, namaDivisi)) {
        cout << "Anggota dengan NIM tersebut tidak ditemukan.\n";
        return;
    }
    data.divisi = namaDivisi;

    cout << "Tanggal (DD-MM-YYYY): ";
    getline(cin, data.tanggal);

    cout << "Waktu (HH:MM): ";
    getline(cin, data.waktu);

    cout << "Lokasi: ";
    getline(cin, data.lokasi);

    cout << "Keterangan: ";
    getline(cin, data.keterangan);

    data.id = buatIdJadwal();
    data.status = "Terjadwal";
    tambahJadwal(list, data);

    cout << "Jadwal berhasil ditambahkan.\nID jadwal: " << data.id << "\n";
    cout << "Penanggung jawab: " << namaAnggota << " | Divisi: " << namaDivisi << "\n";
}

void cariJadwalMenu(const ListJadwal& list) {
    if (isEmptyJadwal(list)) {
        cout << "Belum ada jadwal yang terdaftar.\n";
        return;
    }

    int id;
    if (!bacaAngkaJadwal("Masukkan ID jadwal: ", id)) return;
    NodeJadwal* node = cariJadwalById(list, id);
    if (node == nullptr) {
        cout << "Jadwal tidak ditemukan.\n";
        return;
    }

    cout << "\n=== DETAIL JADWAL ===\n";
    tampilkanDetailJadwal(node->data);
}

void editJadwalMenu(ListJadwal& list) {
    if (isEmptyJadwal(list)) {
        cout << "Belum ada jadwal yang terdaftar.\n";
        return;
    }

    cout << "\n=== DAFTAR JADWAL SAAT INI ===\n";
    tampilkanJadwal(list);

    int id;
    if (!bacaAngkaJadwal("\nMasukkan ID jadwal yang akan diubah: ", id)) return;
    NodeJadwal* node = cariJadwalById(list, id);
    if (node == nullptr) {
        cout << "Jadwal dengan ID " << id << " tidak ditemukan.\n";
        return;
    }

    int pilihanUbah;
    cout << "\n=== PILIHAN UBAH JADWAL ===\n";
    cout << "1. Ubah Status Saja\n";
    cout << "2. Ubah Detail Jadwal\n";
    cout << "0. Batal\n";
    if (!bacaAngkaJadwal("Pilih opsi: ", pilihanUbah)) return;

    Jadwal baru = node->data;

    if (pilihanUbah == 1) {
        if (!bacaStatusJadwal(baru.status)) return;
    } else if (pilihanUbah == 2) {
        string namaAnggota, namaDivisi;

        if (!bacaJenisJadwal(baru.jenis)) return;
        cout << "Nama kegiatan baru: ";
        getline(cin, baru.namaKegiatan);
        if (baru.namaKegiatan.empty()) {
            cout << "Nama kegiatan tidak boleh kosong. Perubahan dibatalkan.\n";
            return;
        }

        cout << "NIM penanggung jawab baru: ";
        getline(cin, baru.penanggungJawab);
        if (!cariAnggotaByNim(baru.penanggungJawab, namaAnggota, namaDivisi)) {
            cout << "Anggota dengan NIM tersebut tidak ditemukan. Perubahan dibatalkan.\n";
            return;
        }
        baru.divisi = namaDivisi;

        cout << "Tanggal baru (DD-MM-YYYY): ";
        getline(cin, baru.tanggal);
        cout << "Waktu baru (HH:MM): ";
        getline(cin, baru.waktu);
        cout << "Lokasi baru: ";
        getline(cin, baru.lokasi);
        cout << "Keterangan baru: ";
        getline(cin, baru.keterangan);
    } else if (pilihanUbah == 0) {
        cout << "Perubahan dibatalkan.\n";
        return;
    } else {
        cout << "Pilihan tidak valid.\n";
        return;
    }

    if (editJadwal(list, id, baru)) {
        cout << "Jadwal berhasil diperbarui.\n";
    } else {
        cout << "Gagal memperbarui jadwal.\n";
    }
}

void hapusJadwalMenu(ListJadwal& list) {
    if (isEmptyJadwal(list)) {
        cout << "Belum ada jadwal yang terdaftar.\n";
        return;
    }

    cout << "\n=== DAFTAR JADWAL SAAT INI ===\n";
    tampilkanJadwal(list);

    int id;
    if (!bacaAngkaJadwal("\nMasukkan ID jadwal yang akan dihapus: ", id)) return;
    NodeJadwal* node = cariJadwalById(list, id);
    if (node == nullptr) {
        cout << "Jadwal dengan ID " << id << " tidak ditemukan.\n";
        return;
    }

    char konfirmasi;
    cout << "Yakin ingin menghapus jadwal '" << node->data.namaKegiatan << "'? (y/n): ";
    cin >> konfirmasi;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (konfirmasi != 'y' && konfirmasi != 'Y') {
        cout << "Penghapusan dibatalkan.\n";
        return;
    }

    Jadwal dihapus{};
    if (hapusJadwal(list, id, dihapus)) {
        cout << "Jadwal '" << dihapus.namaKegiatan << "' berhasil dihapus.\n";
    }
}

} // namespace

void initListJadwal(ListJadwal& list) {
    list.head = nullptr;
    list.tail = nullptr;
    list.jumlah = 0;
}

bool isEmptyJadwal(const ListJadwal& list) {
    return list.head == nullptr;
}

int buatIdJadwal() {
    return ++idJadwalTerakhir;
}

void tambahJadwal(ListJadwal& list, const Jadwal& data) {
    NodeJadwal* baru = new NodeJadwal;
    baru->data = data;
    baru->prev = list.tail;
    baru->next = nullptr;

    if (list.tail) list.tail->next = baru;
    else list.head = baru;

    list.tail = baru;
    list.jumlah++;

    if (data.id > idJadwalTerakhir) idJadwalTerakhir = data.id;
}

NodeJadwal* cariJadwalById(const ListJadwal& list, int id) {
    for (NodeJadwal* cur = list.head; cur != nullptr; cur = cur->next) {
        if (cur->data.id == id) return cur;
    }
    return nullptr;
}

bool editJadwal(ListJadwal& list, int id, const Jadwal& dataBaru) {
    NodeJadwal* node = cariJadwalById(list, id);
    if (!node) return false;
    node->data = dataBaru;
    node->data.id = id;
    return true;
}

bool hapusJadwal(ListJadwal& list, int id, Jadwal& dataDihapus) {
    NodeJadwal* node = cariJadwalById(list, id);
    if (!node) return false;

    dataDihapus = node->data;

    if (node->prev) node->prev->next = node->next;
    else list.head = node->next;

    if (node->next) node->next->prev = node->prev;
    else list.tail = node->prev;

    delete node;
    list.jumlah--;
    return true;
}

void hapusSemuaJadwal(ListJadwal& list) {
    while (list.head) {
        NodeJadwal* hapus = list.head;
        list.head = list.head->next;
        delete hapus;
    }
    list.tail = nullptr;
    list.jumlah = 0;
}

void tampilkanHeaderJadwal() {
    cout << left << setw(4)  << "ID"
         << setw(14) << "Jenis"
         << setw(22) << "Nama Kegiatan"
         << setw(12) << "Tanggal"
         << setw(7)  << "Waktu"
         << setw(14) << "Lokasi"
         << setw(12) << "PJ (NIM)"
         << "Status" << "\n";
    cout << string(97, '-') << "\n";
}

void tampilkanBarisJadwal(const Jadwal& j) {
    cout << left << setw(4)  << j.id
         << setw(14) << j.jenis
         << setw(22) << j.namaKegiatan
         << setw(12) << j.tanggal
         << setw(7)  << j.waktu
         << setw(14) << j.lokasi
         << setw(12) << j.penanggungJawab
         << j.status << "\n";
}

void tampilkanJadwal(const ListJadwal& list) {
    if (isEmptyJadwal(list)) {
        cout << "  (Belum ada data jadwal kegiatan)\n";
        return;
    }
    tampilkanHeaderJadwal();
    for (NodeJadwal* cur = list.head; cur != nullptr; cur = cur->next) {
        tampilkanBarisJadwal(cur->data);
    }
    cout << "Total: " << list.jumlah << " jadwal\n";
}

void tampilkanDetailJadwal(const Jadwal& j) {
    cout << "ID               : " << j.id << "\n"
         << "Jenis Kegiatan   : " << j.jenis << "\n"
         << "Nama Kegiatan    : " << j.namaKegiatan << "\n"
         << "Tanggal          : " << j.tanggal << "\n"
         << "Waktu            : " << j.waktu << "\n"
         << "Lokasi           : " << j.lokasi << "\n"
         << "Penanggung Jawab : " << j.penanggungJawab << "\n"
         << "Divisi           : " << j.divisi << "\n"
         << "Status           : " << j.status << "\n"
         << "Keterangan       : " << j.keterangan << "\n";
}

void menuJadwal(ListJadwal& list) {
    int pilihan = -1;
    do {
        cout << "\n================================\n";
        cout << "    MANAJEMEN JADWAL KEGIATAN\n";
        cout << "================================\n";
        cout << "1. Tambah Jadwal\n";
        cout << "2. Tampilkan Semua Jadwal\n";
        cout << "3. Cari Jadwal berdasarkan ID\n";
        cout << "4. Ubah Jadwal / Status\n";
        cout << "5. Hapus Jadwal\n";
        cout << "0. Kembali ke Dashboard\n";

        if (!bacaAngkaJadwal("Pilih menu: ", pilihan)) continue;

        switch (pilihan) {
            case 1: tambahJadwalMenu(list); break;
            case 2: tampilkanJadwal(list); break;
            case 3: cariJadwalMenu(list); break;
            case 4: editJadwalMenu(list); break;
            case 5: hapusJadwalMenu(list); break;
            case 0: cout << "Kembali ke Dashboard.\n"; break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}
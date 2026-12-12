#include "Menu.h"
#include "Tugas.h"
#include "Queue.h"
#include "Anggota.h"
#include <iostream>
#include <limits>
#include <string>

using namespace std;

namespace {

bool bacaAngka(const string& pesan, int& nilai) {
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

bool bacaPrioritas(int& prioritas) {
    cout << "Prioritas tugas:\n";
    cout << "1. Tinggi\n2. Sedang\n3. Rendah\n";
    if (!bacaAngka("Pilih prioritas: ", prioritas)) return false;

    if (prioritas < PRIORITAS_TINGGI || prioritas > PRIORITAS_RENDAH) {
        cout << "Prioritas tidak valid.\n";
        return false;
    }
    return true;
}

bool bacaStatus(string& status) {
    int pilihan;
    cout << "Status tugas:\n";
    cout << "1. Pending\n2. In Progress\n3. Done\n";
    if (!bacaAngka("Pilih status: ", pilihan)) return false;

    switch (pilihan) {
        case 1: status = STATUS_PENDING; return true;
        case 2: status = STATUS_IN_PROGRESS; return true;
        case 3: status = STATUS_DONE; return true;
        default:
            cout << "Status tidak valid.\n";
            return false;
    }
}

void tambahTugasMenu(ListTugas& daftarTugas) {
    Tugas data{};
    string namaAnggota, namaDivisi;

    cout << "\n=== TAMBAH TUGAS ===\n";
    cout << "Nama tugas: ";
    getline(cin, data.nama);

    if (data.nama.empty()) {
        cout << "Nama tugas tidak boleh kosong.\n";
        return;
    }

    cout << "NIM penanggung jawab: ";
    getline(cin, data.penanggungJawab);

    if (!cariAnggotaByNim(data.penanggungJawab, namaAnggota, namaDivisi)) {
        cout << "Anggota dengan NIM tersebut tidak ditemukan.\n";
        return;
    }

    data.divisi = namaDivisi;

    cout << "Deadline (DD-MM-YYYY): ";
    getline(cin, data.deadline);

    if (!bacaPrioritas(data.prioritas)) return;

    cout << "Deskripsi: ";
    getline(cin, data.deskripsi);

    data.id = buatIdTugas();
    data.status = STATUS_PENDING;

    tambahTugas(daftarTugas, data);

    cout << "Tugas berhasil ditambahkan.\n";
    cout << "ID tugas: " << data.id << "\n";
    cout << "Penanggung jawab: " << namaAnggota
         << " | Divisi: " << namaDivisi << "\n";
}

void cariTugasMenu(const ListTugas& daftarTugas) {
    int id;
    if (!bacaAngka("Masukkan ID tugas: ", id)) return;

    NodeTugas* node = cariTugasById(daftarTugas, id);
    if (node == nullptr) {
        cout << "Tugas tidak ditemukan.\n";
        return;
    }

    cout << "\n=== DETAIL TUGAS ===\n";
    tampilkanDetailTugas(node->data);
}

void editTugasMenu(ListTugas& daftarTugas, Queue& antreanTugas) {
    int id;
    if (!bacaAngka("Masukkan ID tugas yang akan diubah: ", id)) return;

    NodeTugas* node = cariTugasById(daftarTugas, id);
    if (node == nullptr) {
        cout << "Tugas tidak ditemukan.\n";
        return;
    }

    Tugas baru = node->data;
    string namaAnggota, namaDivisi;

    cout << "Nama tugas baru: ";
    getline(cin, baru.nama);

    cout << "NIM penanggung jawab baru: ";
    getline(cin, baru.penanggungJawab);

    if (!cariAnggotaByNim(baru.penanggungJawab, namaAnggota, namaDivisi)) {
        cout << "Anggota dengan NIM tersebut tidak ditemukan. Perubahan dibatalkan.\n";
        return;
    }
    baru.divisi = namaDivisi;

    cout << "Deadline baru (DD-MM-YYYY): ";
    getline(cin, baru.deadline);

    if (!bacaPrioritas(baru.prioritas)) return;

    cout << "Deskripsi baru: ";
    getline(cin, baru.deskripsi);

    if (!bacaStatus(baru.status)) return;

    if (!editTugas(daftarTugas, id, baru)) {
        cout << "Gagal memperbarui tugas.\n";
        return;
    }

    if (baru.status == STATUS_DONE) {
        hapusDariQueue(antreanTugas, id);
    } else {
        perbaruiDiQueue(antreanTugas, baru);
    }

    cout << "Tugas berhasil diperbarui.\n";
}

void hapusTugasMenu(ListTugas& daftarTugas, Queue& antreanTugas) {
    int id;
    if (!bacaAngka("Masukkan ID tugas yang akan dihapus: ", id)) return;

    Tugas dataDihapus{};
    if (hapusTugas(daftarTugas, id, dataDihapus)) {
        hapusDariQueue(antreanTugas, id);
        cout << "Tugas '" << dataDihapus.nama
             << "' berhasil dihapus.\n";
    } else {
        cout << "Tugas tidak ditemukan.\n";
    }
}

} // namespace

void menuTugas(ListTugas& daftarTugas, Queue& antreanTugas) {
    int pilihan = -1;

    do {
        cout << "\n================================\n";
        cout << "         MANAJEMEN TUGAS\n";
        cout << "================================\n";
        cout << "1. Tambah Tugas\n";
        cout << "2. Tampilkan Semua Tugas (Maju)\n";
        cout << "3. Tampilkan Semua Tugas (Mundur)\n";
        cout << "4. Cari Tugas berdasarkan ID\n";
        cout << "5. Ubah Tugas\n";
        cout << "6. Hapus Tugas\n";
        cout << "0. Kembali ke Dashboard\n";

        if (!bacaAngka("Pilih menu: ", pilihan)) continue;

        switch (pilihan) {
            case 1: tambahTugasMenu(daftarTugas); break;
            case 2: tampilkanTugas(daftarTugas); break;
            case 3: tampilkanTugasMundur(daftarTugas); break;
            case 4: cariTugasMenu(daftarTugas); break;
            case 5: editTugasMenu(daftarTugas, antreanTugas); break;
            case 6: hapusTugasMenu(daftarTugas, antreanTugas); break;
            case 0: cout << "Kembali ke Dashboard.\n"; break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}

void menuAntrean(ListTugas& daftarTugas, Queue& antreanTugas) {
    int pilihan = -1;

    do {
        cout << "\n================================\n";
        cout << "          ANTREAN TUGAS\n";
        cout << "================================\n";
        cout << "1. Masukkan Tugas ke Antrean\n";
        cout << "2. Tampilkan Antrean\n";
        cout << "3. Lihat Tugas Terdepan (Peek)\n";
        cout << "4. Proses Antrean Berikutnya (Dequeue)\n";
        cout << "5. Kosongkan Antrean\n";
        cout << "0. Kembali ke Dashboard\n";

        if (!bacaAngka("Pilih menu: ", pilihan)) continue;

        if (pilihan == 1) {
            int id;
            if (!bacaAngka("Masukkan ID tugas: ", id)) continue;

            NodeTugas* node = cariTugasById(daftarTugas, id);
            if (node == nullptr) {
                cout << "Tugas tidak ditemukan di daftar tugas.\n";
            } else if (node->data.status != STATUS_PENDING) {
                cout << "Hanya tugas berstatus Pending yang dapat masuk antrean.\n";
            } else if (enqueue(antreanTugas, node->data)) {
                cout << "Tugas berhasil dimasukkan ke antrean.\n";
            } else {
                cout << "Tugas tersebut sudah ada di antrean.\n";
            }
        }
        else if (pilihan == 2) {
            tampilkanQueue(antreanTugas);
        }
        else if (pilihan == 3) {
            Tugas hasil{};
            if (peekQueue(antreanTugas, hasil)) {
                cout << "Tugas paling depan:\n";
                tampilkanDetailTugas(hasil);
            } else {
                cout << "Antrean masih kosong.\n";
            }
        }
        else if (pilihan == 4) {
            Tugas hasil{};
            if (dequeue(antreanTugas, hasil)) {
                NodeTugas* node = cariTugasById(daftarTugas, hasil.id);
                if (node != nullptr) {
                    Tugas diperbarui = node->data;
                    diperbarui.status = STATUS_IN_PROGRESS;
                    editTugas(daftarTugas, hasil.id, diperbarui);
                    hasil.status = STATUS_IN_PROGRESS;
                }
                cout << "Tugas berikutnya berhasil diproses:\n";
                tampilkanDetailTugas(hasil);
                cout << "Status pada daftar tugas sekarang: In Progress.\n";
            } else {
                cout << "Antrean masih kosong.\n";
            }
        }
        else if (pilihan == 5) {
            kosongkanQueue(antreanTugas);
            cout << "Antrean berhasil dikosongkan. Data tugas utama tidak dihapus.\n";
        }
        else if (pilihan == 0) {
            cout << "Kembali ke Dashboard.\n";
        }
        else {
            cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}

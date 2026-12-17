#include <iostream>
#include <fstream>
#include <limits>
#include <string>
#include "data.h"
#include "Anggota.h"
#include "Tugas.h"
#include "Queue.h"
#include "Searching.h"
#include "Sorting.h"
#include "stack.h"
#include "jadwal/jadwal.h"
using namespace std;

static NodeAkun* headAkun = nullptr;
static NodeAkun* tailAkun = nullptr;

static ListTugas daftarTugas{};
static Queue antreanTugas{};
static Stack riwayat{};
static ListJadwal daftarJadwal{};
static const string FILE_AKUN = "data/akun.txt";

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

// ================= AKUN =================
void tambahAkunMemori(const string& username, const string& password) {
    NodeAkun* baru = new NodeAkun;
    baru->data.username = username;
    baru->data.password = password;
    baru->next = nullptr;

    if (headAkun == nullptr) {
        headAkun = tailAkun = baru;
    } else {
        tailAkun->next = baru;
        tailAkun = baru;
    }
}

bool simpanAkun(const string& username, const string& password) {
    ofstream file(FILE_AKUN, ios::app);
    if (!file.is_open()) {
        cout << "File " << FILE_AKUN << " gagal dibuka!\n";
        return false;
    }
    file << username << "|" << password << endl;
    bool berhasil = file.good();
    file.close();
    return berhasil;
}

void bacaDataAkun() {
    ifstream file(FILE_AKUN);
    if (!file.is_open()) {
        cout << "File " << FILE_AKUN << " tidak ditemukan!\n";
        return;
    }

    string username, password;
    int jumlahAkun = 0;

    while (getline(file, username, '|') && getline(file, password)) {
        tambahAkunMemori(username, password);
        jumlahAkun++;
    }
    file.close();
    cout << "Berhasil memuat " << jumlahAkun << " akun.\n";
}

bool usernameTerdaftar(const string& username) {
    for (NodeAkun* cur = headAkun; cur != nullptr; cur = cur->next)
        if (cur->data.username == username) return true;
    return false;
}

bool validasiLogin(const string& username, const string& password) {
    for (NodeAkun* cur = headAkun; cur != nullptr; cur = cur->next)
        if (cur->data.username == username && cur->data.password == password)
            return true;
    return false;
}

void hapusSemuaAkun() {
    NodeAkun* cur = headAkun;
    while (cur != nullptr) {
        NodeAkun* hapus = cur;
        cur = cur->next;
        delete hapus;
    }
    headAkun = nullptr;
    tailAkun = nullptr;
}

void menuDaftar() {
    string username, password;

    cout << "\n========== DAFTAR AKUN ==========\n";
    cout << "Buat username: ";
    getline(cin, username);

    if (username.empty() || username.find('|') != string::npos) {
        cout << "Username tidak boleh kosong atau mengandung karakter '|'.\n";
        return;
    }
    if (usernameTerdaftar(username)) {
        cout << "Username sudah digunakan.\n";
        return;
    }

    cout << "Buat password: ";
    getline(cin, password);

    if (password.empty() || password.find('|') != string::npos) {
        cout << "Password tidak boleh kosong atau mengandung karakter '|'.\n";
        return;
    }

    if (simpanAkun(username, password)) {
        tambahAkunMemori(username, password);
        cout << "Akun berhasil dibuat. Silakan Login.\n";
    } else {
        cout << "Gagal menyimpan akun. Periksa folder data dan file akun.txt.\n";
    }
}

// ================= MENU TUGAS =================
bool bacaPrioritas(int& prioritas) {
    cout << "Prioritas tugas:\n1. Tinggi\n2. Sedang\n3. Rendah\n";
    if (!bacaAngka("Pilih prioritas: ", prioritas)) return false;
    if (prioritas < PRIORITAS_TINGGI || prioritas > PRIORITAS_RENDAH) {
        cout << "Prioritas tidak valid.\n";
        return false;
    }
    return true;
}

bool bacaStatus(string& status) {
    int pilihan;
    cout << "Status tugas:\n1. Pending\n2. In Progress\n3. Done\n";
    if (!bacaAngka("Pilih status: ", pilihan)) return false;
    switch (pilihan) {
        case 1: status = STATUS_PENDING; return true;
        case 2: status = STATUS_IN_PROGRESS; return true;
        case 3: status = STATUS_DONE; return true;
        default: cout << "Status tidak valid.\n"; return false;
    }
}

void tambahTugasMenu(ListTugas& daftar) {
    Tugas data{};
    string namaAnggota, namaDivisi;

    cout << "\n=== TAMBAH TUGAS ===\nNama tugas: ";
    getline(cin, data.nama);
    if (data.nama.empty()) { cout << "Nama tugas tidak boleh kosong.\n"; return; }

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
    tambahTugas(daftar, data);
    catatTambah(riwayat, data);
    cout << "Tugas berhasil ditambahkan.\nID tugas: " << data.id << "\n";
    cout << "Penanggung jawab: " << namaAnggota << " | Divisi: " << namaDivisi << "\n";
}

void cariTugasMenu(const ListTugas& daftar) {
    int id;
    if (!bacaAngka("Masukkan ID tugas: ", id)) return;
    NodeTugas* node = cariTugasById(daftar, id);
    if (node == nullptr) { cout << "Tugas tidak ditemukan.\n"; return; }
    cout << "\n=== DETAIL TUGAS ===\n";
    tampilkanDetailTugas(node->data);
}

void editTugasMenu(ListTugas& daftar, Queue& antrean) {
    if (isEmptyTugas(daftar)) {
        cout << "Belum ada tugas yang terdaftar.\n";
        return;
    }

    // 1. Tampilkan semua tugas yang ada terlebih dahulu
    cout << "\n=== DAFTAR TUGAS SAAT INI ===\n";
    tampilkanTugas(daftar);

    // 2. Minta ID tugas yang akan diubah
    int id;
    if (!bacaAngka("\nMasukkan ID tugas yang akan diubah: ", id)) return;
    NodeTugas* node = cariTugasById(daftar, id);
    if (node == nullptr) {
        cout << "Tugas dengan ID " << id << " tidak ditemukan.\n";
        return;
    }

    // 3. Tampilkan detail tugas yang dipilih agar user yakin
    cout << "\n--- Tugas yang dipilih ---\n";
    tampilkanDetailTugas(node->data);

    // 4. Pilihan: ubah status saja atau ubah detail tugas
    int pilihanUbah;
    cout << "\n=== PILIHAN UBAH TUGAS ===\n";
    cout << "1. Ubah Status Saja\n";
    cout << "2. Ubah Detail Tugas\n";
    cout << "0. Batal\n";
    if (!bacaAngka("Pilih opsi: ", pilihanUbah)) return;

    Tugas lama = node->data;
    Tugas baru = node->data;

    if (pilihanUbah == 1) {
        if (!bacaStatus(baru.status)) return;
    } else if (pilihanUbah == 2) {
        string namaAnggota, namaDivisi;

        cout << "Nama tugas baru: ";
        getline(cin, baru.nama);
        if (baru.nama.empty()) {
            cout << "Nama tugas tidak boleh kosong. Perubahan dibatalkan.\n";
            return;
        }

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
    } else if (pilihanUbah == 0) {
        cout << "Perubahan dibatalkan.\n";
        return;
    } else {
        cout << "Pilihan tidak valid.\n";
        return;
    }

    if (!editTugas(daftar, id, baru)) {
        cout << "Gagal memperbarui tugas.\n";
        return;
    }

    catatEdit(riwayat, lama, baru);
    if (baru.status == STATUS_DONE) hapusDariQueue(antrean, id);
    else perbaruiDiQueue(antrean, baru);

    cout << "Tugas berhasil diperbarui.\n";
}

void hapusTugasMenu(ListTugas& daftar, Queue& antrean) {
    int id;
    if (!bacaAngka("Masukkan ID tugas yang akan dihapus: ", id)) return;
    Tugas dataDihapus{};
    if (hapusTugas(daftar, id, dataDihapus)) {
        hapusDariQueue(antrean, id);
        catatHapus(riwayat, dataDihapus);
        cout << "Tugas '" << dataDihapus.nama << "' berhasil dihapus.\n";
    } else {
        cout << "Tugas tidak ditemukan.\n";
    }
}

void menuTugas(ListTugas& daftar, Queue& antrean) {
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
        cout << "7. Sorting Tugas\n";
        cout << "0. Kembali ke Dashboard\n";

        if (!bacaAngka("Pilih menu: ", pilihan)) continue;

        switch (pilihan) {
            case 1: tambahTugasMenu(daftar); break;
            case 2: tampilkanTugas(daftar); break;
            case 3: tampilkanTugasMundur(daftar); break;
            case 4: cariTugasMenu(daftar); break;
            case 5: editTugasMenu(daftar, antrean); break;
            case 6: hapusTugasMenu(daftar, antrean); break;
            case 7: menuSorting(daftar); break;
            case 0: cout << "Kembali ke Dashboard.\n"; break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}

// ================= MENU ANTREAN =================
void menuAntrean(ListTugas& daftar, Queue& antrean) {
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
            NodeTugas* node = cariTugasById(daftar, id);
            if (node == nullptr) {
                cout << "Tugas tidak ditemukan di daftar tugas.\n";
            } else if (node->data.status != STATUS_PENDING) {
                cout << "Hanya tugas berstatus Pending yang dapat masuk antrean.\n";
            } else if (enqueue(antrean, node->data)) {
                cout << "Tugas berhasil dimasukkan ke antrean.\n";
            } else {
                cout << "Tugas tersebut sudah ada di antrean.\n";
            }
        } else if (pilihan == 2) {
            tampilkanQueue(antrean);
        } else if (pilihan == 3) {
            Tugas hasil{};
            if (peekQueue(antrean, hasil)) {
                cout << "Tugas paling depan:\n";
                tampilkanDetailTugas(hasil);
            } else {
                cout << "Antrean masih kosong.\n";
            }
        } else if (pilihan == 4) {
            Tugas hasil{};
            if (dequeue(antrean, hasil)) {
                NodeTugas* node = cariTugasById(daftar, hasil.id);
                if (node != nullptr) {
                    Tugas diperbarui = node->data;
                    diperbarui.status = STATUS_IN_PROGRESS;
                    Tugas lama = node->data;
                    editTugas(daftar, hasil.id, diperbarui);
                    catatEdit(riwayat, lama, diperbarui);
                    hasil.status = STATUS_IN_PROGRESS;
                }
                cout << "Tugas berikutnya berhasil diproses:\n";
                tampilkanDetailTugas(hasil);
                cout << "Status pada daftar tugas sekarang: In Progress.\n";
            } else {
                cout << "Antrean masih kosong.\n";
            }
        } else if (pilihan == 5) {
            kosongkanQueue(antrean);
            cout << "Antrean berhasil dikosongkan. Data tugas utama tidak dihapus.\n";
        } else if (pilihan == 0) {
            cout << "Kembali ke Dashboard.\n";
        } else {
            cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}
void undoTerakhir(ListTugas& daftar, Queue& antrean) {
    Aksi aksi{};

    // Edit/hapus hanya bisa di-undo jika penanggung jawab lamanya masih ada
    if (peek(riwayat, aksi) && aksi.jenis != AKSI_TAMBAH) {
        string nama, divisi;
        if (!cariAnggotaByNim(aksi.sebelum.penanggungJawab, nama, divisi)) {
            cout << "Undo dibatalkan: anggota dengan NIM " << aksi.sebelum.penanggungJawab
                 << " sudah tidak ada.\n";
            return;
        }
    }

    if (!undoAksi(riwayat, aksi)) return;

    if (aksi.jenis == AKSI_TAMBAH) {
        Tugas dibuang{};
        hapusTugas(daftar, aksi.sesudah.id, dibuang);
        hapusDariQueue(antrean, aksi.sesudah.id);
        return;
    }

    Tugas pulih = aksi.sebelum;
    string nama;
    cariAnggotaByNim(pulih.penanggungJawab, nama, pulih.divisi); // divisi terbaru

    if (aksi.jenis == AKSI_HAPUS) {
        tambahTugas(daftar, pulih);
    } else {
        editTugas(daftar, pulih.id, pulih);
        if (pulih.status == STATUS_PENDING) perbaruiDiQueue(antrean, pulih);
        else hapusDariQueue(antrean, pulih.id);
    }
}

void menuRiwayat(ListTugas& daftar, Queue& antrean) {
    int pilihan = -1;
    do {
        cout << "\n================================\n";
        cout << "         RIWAYAT KERJA\n";
        cout << "================================\n";
        cout << "1. Lihat Riwayat\n";
        cout << "2. Lihat Recycle Bin\n";
        cout << "3. Undo Aksi Terakhir\n";
        cout << "0. Kembali ke Dashboard\n";

        if (!bacaAngka("Pilih menu: ", pilihan)) continue;

        switch (pilihan) {
            case 1: tampilkanRiwayat(riwayat); break;
            case 2: tampilkanRecycleBin(riwayat); break;
            case 3: undoTerakhir(daftar, antrean); break;
            case 0: cout << "Kembali ke Dashboard.\n"; break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}

// ================= MENU NOTIFIKASI =================
void menuNotifikasi(const ListTugas& daftar) {
    cout << "\n================================\n";
    cout << "        NOTIFIKASI TUGAS\n";
    cout << "================================\n";

    if (isEmptyTugas(daftar)) {
        cout << "Belum ada tugas yang terdaftar.\n";
        return;
    }

    int jumlahTinggi = 0;
    int jumlahPending = 0;
    int jumlahProgress = 0;

    // 1. Peringatan Tugas Prioritas Tinggi (belum Done)
    cout << "\n[!] PRIORITAS TINGGI (Belum Selesai):\n";
    for (NodeTugas* cur = daftar.head; cur != nullptr; cur = cur->next) {
        if (cur->data.prioritas == PRIORITAS_TINGGI && cur->data.status != STATUS_DONE) {
            cout << " - [ID " << cur->data.id << "] " << cur->data.nama
                 << " | Deadline: " << cur->data.deadline
                 << " | Status: " << cur->data.status << "\n";
            jumlahTinggi++;
        }
    }
    if (jumlahTinggi == 0) cout << " (Tidak ada)\n";

    // 2. Pengingat Tugas Pending
    cout << "\n[~] TUGAS PENDING (Belum Dikerjakan):\n";
    for (NodeTugas* cur = daftar.head; cur != nullptr; cur = cur->next) {
        if (cur->data.status == STATUS_PENDING) {
            cout << " - [ID " << cur->data.id << "] " << cur->data.nama
                 << " | PJ: " << cur->data.penanggungJawab
                 << " | Deadline: " << cur->data.deadline << "\n";
            jumlahPending++;
        }
    }
    if (jumlahPending == 0) cout << " (Tidak ada)\n";

    // 3. Tugas Sedang Berjalan
    cout << "\n[*] SEDANG DIKERJAKAN (In Progress):\n";
    for (NodeTugas* cur = daftar.head; cur != nullptr; cur = cur->next) {
        if (cur->data.status == STATUS_IN_PROGRESS) {
            cout << " - [ID " << cur->data.id << "] " << cur->data.nama
                 << " | PJ: " << cur->data.penanggungJawab
                 << " | Deadline: " << cur->data.deadline << "\n";
            jumlahProgress++;
        }
    }
    if (jumlahProgress == 0) cout << " (Tidak ada)\n";

    cout << "\nRingkasan: " << jumlahTinggi << " prioritas tinggi, "
         << jumlahPending << " pending, " << jumlahProgress << " in progress.\n";
}

// ================= DASHBOARD =================
int dashboard(const string& username) {
    int pilihan = -1;

    do {
        cout << "\n================================\n";
        cout << "             CREWFLOW\n";
        cout << "================================\n";
        cout << "Selamat datang, " << username << "!\n";
        cout << "1. Manajemen Anggota\n";
        cout << "2. Manajemen Tugas\n";
        cout << "3. Manajemen Jadwal\n";
        cout << "4. Antrean Tugas\n";
        cout << "5. Searching\n";
        cout << "6. Riwayat Kerja\n";
        cout << "7. Notifikasi Tugas\n";
        cout << "8. Logout\n";
        cout << "9. Exit\n";
        cout << "================================\n";

        if (!bacaAngka("Pilih menu: ", pilihan)) continue;

        switch (pilihan) {
            case 1: menuAnggota(daftarTugas); break;
            case 2: menuTugas(daftarTugas, antreanTugas); break;
            case 3: menuJadwal(daftarJadwal); break;
            case 4: menuAntrean(daftarTugas, antreanTugas); break;
            case 5: menuPencarianFilter(daftarTugas); break;
            case 6: menuRiwayat(daftarTugas, antreanTugas); break;
            case 7: menuNotifikasi(daftarTugas); break;
            case 8: cout << "Berhasil Logout.\n"; return 1;
            case 9: cout << "Terima kasih sudah menggunakan CrewFlow.\n"; return 0;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (true);
}

} // namespace

int main() {
    int pilihan = -1;
    bool programBerjalan = true;

    initListTugas(daftarTugas);
    initQueue(antreanTugas);
    createStack(riwayat);
    bacaDataAkun();

    while (programBerjalan) {
        cout << "\n================================\n";
        cout << "             CREWFLOW\n";
        cout << "================================\n";
        cout << "1. Login\n";
        cout << "2. Daftar\n";
        cout << "3. Exit\n";
        cout << "================================\n";

        if (!bacaAngka("Pilih menu: ", pilihan)) continue;

        if (pilihan == 1) {
            if (headAkun == nullptr) {
                cout << "Belum ada akun. Silakan daftar terlebih dahulu.\n";
                continue;
            }

            string username, password;
            cout << "Username: ";
            getline(cin, username);
            cout << "Password: ";
            getline(cin, password);

            if (validasiLogin(username, password)) {
                cout << "Login berhasil. Selamat datang, " << username << "!\n";
                int hasilDashboard = dashboard(username);
                if (hasilDashboard == 0) programBerjalan = false;
            } else {
                cout << "Username atau password salah.\n";
            }
        }
        else if (pilihan == 2) {
            menuDaftar();
        }
        else if (pilihan == 3) {
            cout << "Terima kasih sudah menggunakan CrewFlow.\n";
            programBerjalan = false;
        }
        else {
            cout << "Pilihan tidak valid.\n";
        }
    }
    kosongkanStack(riwayat);
    kosongkanQueue(antreanTugas);
    hapusSemuaTugas(daftarTugas);
    hapusSemuaDivisi();
    hapusSemuaAkun();

    return 0;
}
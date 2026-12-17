#include "Anggota.h"
#include <iostream>
#include <limits>

using namespace std;

static Divisi* headDivisi = nullptr;
static Divisi* tailDivisi = nullptr;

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

Divisi* cariDivisi(const string& namaDivisi) {
    for (Divisi* cur = headDivisi; cur != nullptr; cur = cur->next) {
        if (cur->namaDivisi == namaDivisi) return cur;
    }
    return nullptr;
}

bool nimDipakaiTugas(const ListTugas& daftarTugas, const string& nim) {
    for (NodeTugas* cur = daftarTugas.head; cur != nullptr; cur = cur->next) {
        if (cur->data.penanggungJawab == nim) return true;
    }
    return false;
}

void tambahDivisi() {
    string nama;
    cout << "\n=== TAMBAH DIVISI ===\n";
    cout << "Nama divisi: ";
    getline(cin, nama);

    if (nama.empty()) {
        cout << "Nama divisi tidak boleh kosong.\n";
        return;
    }

    if (cariDivisi(nama) != nullptr) {
        cout << "Divisi tersebut sudah terdaftar.\n";
        return;
    }

    Divisi* baru = new Divisi;
    baru->namaDivisi = nama;
    baru->firstAnggota = nullptr;
    baru->next = nullptr;

    if (headDivisi == nullptr) {
        headDivisi = tailDivisi = baru;
    } else {
        tailDivisi->next = baru;
        tailDivisi = baru;
    }

    cout << "Divisi berhasil ditambahkan.\n";
}

void tampilkanDivisi() {
    cout << "\n=== DAFTAR DIVISI DAN ANGGOTA ===\n";

    if (headDivisi == nullptr) {
        cout << "Belum ada divisi. Tambahkan divisi terlebih dahulu.\n";
        return;
    }

    for (Divisi* div = headDivisi; div != nullptr; div = div->next) {
        cout << "\nDivisi: " << div->namaDivisi << "\n";

        if (div->firstAnggota == nullptr) {
            cout << "  (Belum ada anggota)\n";
            continue;
        }

        int nomor = 1;
        for (Anggota* anggota = div->firstAnggota;
             anggota != nullptr;
             anggota = anggota->next) {
            cout << "  " << nomor++ << ". NIM: " << anggota->nim
                 << " | Nama: " << anggota->nama << "\n";
        }
    }
}

void tambahAnggota() {
    cout << "\n=== TAMBAH ANGGOTA ===\n";

    if (headDivisi == nullptr) {
        cout << "Belum ada divisi. Tambahkan divisi terlebih dahulu.\n";
        return;
    }

    string nim, nama, namaDivisi;
    cout << "NIM: ";
    getline(cin, nim);
    cout << "Nama: ";
    getline(cin, nama);
    cout << "Divisi tujuan: ";
    getline(cin, namaDivisi);

    if (nim.empty() || nama.empty() || namaDivisi.empty()) {
        cout << "NIM, nama, dan divisi wajib diisi.\n";
        return;
    }

    string namaLama, divisiLama;
    if (cariAnggotaByNim(nim, namaLama, divisiLama)) {
        cout << "NIM sudah digunakan oleh anggota " << namaLama
             << " di divisi " << divisiLama << ".\n";
        return;
    }

    Divisi* divisi = cariDivisi(namaDivisi);
    if (divisi == nullptr) {
        cout << "Divisi tidak ditemukan. Buat divisi terlebih dahulu.\n";
        return;
    }

    Anggota* baru = new Anggota;
    baru->nim = nim;
    baru->nama = nama;
    baru->next = nullptr;

    if (divisi->firstAnggota == nullptr) {
        divisi->firstAnggota = baru;
    } else {
        Anggota* bantu = divisi->firstAnggota;
        while (bantu->next != nullptr) bantu = bantu->next;
        bantu->next = baru;
    }

    cout << "Anggota berhasil ditambahkan ke divisi "
         << divisi->namaDivisi << ".\n";
}

void cariAnggota() {
    string nim, nama, namaDivisi;
    cout << "\n=== CARI ANGGOTA ===\n";
    cout << "Masukkan NIM: ";
    getline(cin, nim);

    if (cariAnggotaByNim(nim, nama, namaDivisi)) {
        cout << "Anggota ditemukan.\n";
        cout << "NIM   : " << nim << "\n";
        cout << "Nama  : " << nama << "\n";
        cout << "Divisi: " << namaDivisi << "\n";
    } else {
        cout << "Anggota tidak ditemukan.\n";
    }
}

void ubahNamaAnggota() {
    string nim;
    cout << "\n=== UBAH NAMA ANGGOTA ===\n";
    cout << "Masukkan NIM anggota: ";
    getline(cin, nim);

    for (Divisi* div = headDivisi; div != nullptr; div = div->next) {
        for (Anggota* anggota = div->firstAnggota;
             anggota != nullptr;
             anggota = anggota->next) {
            if (anggota->nim == nim) {
                cout << "Nama saat ini: " << anggota->nama << "\n";
                cout << "Nama baru: ";
                string namaBaru;
                getline(cin, namaBaru);

                if (namaBaru.empty()) {
                    cout << "Nama baru tidak boleh kosong.\n";
                    return;
                }

                anggota->nama = namaBaru;
                cout << "Nama anggota berhasil diperbarui.\n";
                return;
            }
        }
    }

    cout << "Anggota tidak ditemukan.\n";
}

void pindahAnggota() {
    string nim, tujuan;
    cout << "\n=== PINDAH DIVISI ANGGOTA ===\n";
    cout << "NIM anggota: ";
    getline(cin, nim);
    cout << "Nama divisi tujuan: ";
    getline(cin, tujuan);

    Divisi* divisiTujuan = cariDivisi(tujuan);
    if (divisiTujuan == nullptr) {
        cout << "Divisi tujuan tidak ditemukan.\n";
        return;
    }

    Divisi* divisiAsal = nullptr;
    Anggota* anggota = nullptr;
    Anggota* sebelum = nullptr;

    for (Divisi* div = headDivisi; div != nullptr; div = div->next) {
        Anggota* prev = nullptr;
        for (Anggota* cur = div->firstAnggota; cur != nullptr; cur = cur->next) {
            if (cur->nim == nim) {
                divisiAsal = div;
                anggota = cur;
                sebelum = prev;
                break;
            }
            prev = cur;
        }
        if (anggota != nullptr) break;
    }

    if (anggota == nullptr) {
        cout << "Anggota tidak ditemukan.\n";
        return;
    }

    if (divisiAsal == divisiTujuan) {
        cout << "Anggota sudah berada di divisi tersebut.\n";
        return;
    }

    if (sebelum == nullptr) divisiAsal->firstAnggota = anggota->next;
    else sebelum->next = anggota->next;

    anggota->next = nullptr;
    if (divisiTujuan->firstAnggota == nullptr) {
        divisiTujuan->firstAnggota = anggota;
    } else {
        Anggota* akhir = divisiTujuan->firstAnggota;
        while (akhir->next != nullptr) akhir = akhir->next;
        akhir->next = anggota;
    }

    cout << "Anggota berhasil dipindahkan dari " << divisiAsal->namaDivisi
         << " ke " << divisiTujuan->namaDivisi << ".\n";
}

void hapusAnggota(const ListTugas& daftarTugas) {
    string nim;
    cout << "\n=== HAPUS ANGGOTA ===\n";
    cout << "NIM anggota: ";
    getline(cin, nim);

    if (nimDipakaiTugas(daftarTugas, nim)) {
        cout << "Anggota masih menjadi penanggung jawab tugas.\n";
        cout << "Alihkan penanggung jawab tugas terlebih dahulu.\n";
        return;
    }

    for (Divisi* div = headDivisi; div != nullptr; div = div->next) {
        Anggota* prev = nullptr;
        Anggota* cur = div->firstAnggota;

        while (cur != nullptr && cur->nim != nim) {
            prev = cur;
            cur = cur->next;
        }

        if (cur != nullptr) {
            if (prev == nullptr) div->firstAnggota = cur->next;
            else prev->next = cur->next;

            delete cur;
            cout << "Anggota berhasil dihapus dari divisi "
                 << div->namaDivisi << ".\n";
            return;
        }
    }

    cout << "Anggota tidak ditemukan.\n";
}

void hapusDivisiKosong() {
    string nama;
    cout << "\n=== HAPUS DIVISI KOSONG ===\n";
    cout << "Nama divisi: ";
    getline(cin, nama);

    Divisi* prev = nullptr;
    Divisi* cur = headDivisi;

    while (cur != nullptr && cur->namaDivisi != nama) {
        prev = cur;
        cur = cur->next;
    }

    if (cur == nullptr) {
        cout << "Divisi tidak ditemukan.\n";
        return;
    }

    if (cur->firstAnggota != nullptr) {
        cout << "Divisi belum kosong. Pindahkan atau hapus anggotanya dahulu.\n";
        return;
    }

    if (prev == nullptr) headDivisi = cur->next;
    else prev->next = cur->next;

    if (cur == tailDivisi) tailDivisi = prev;

    delete cur;
    cout << "Divisi kosong berhasil dihapus.\n";
}

} // namespace

bool cariAnggotaByNim(const string& nim, string& nama, string& namaDivisi) {
    for (Divisi* div = headDivisi; div != nullptr; div = div->next) {
        for (Anggota* anggota = div->firstAnggota;
             anggota != nullptr;
             anggota = anggota->next) {
            if (anggota->nim == nim) {
                nama = anggota->nama;
                namaDivisi = div->namaDivisi;
                return true;
            }
        }
    }
    return false;
}

void menuAnggota(const ListTugas& daftarTugas) {
    int pilihan = -1;

    do {
        cout << "\n================================\n";
        cout << "       MANAJEMEN ANGGOTA\n";
        cout << "================================\n";
        cout << "1. Tambah Divisi\n";
        cout << "2. Tambah Anggota ke Divisi\n";
        cout << "3. Tampilkan Divisi dan Anggota\n";
        cout << "4. Cari Anggota berdasarkan NIM\n";
        cout << "5. Ubah Nama Anggota\n";
        cout << "6. Pindah Divisi Anggota\n";
        cout << "7. Hapus Anggota\n";
        cout << "8. Hapus Divisi Kosong\n";
        cout << "0. Kembali ke Dashboard\n";

        if (!bacaAngka("Pilih menu: ", pilihan)) continue;

        switch (pilihan) {
            case 1: tambahDivisi(); break;
            case 2: tambahAnggota(); break;
            case 3: tampilkanDivisi(); break;
            case 4: cariAnggota(); break;
            case 5: ubahNamaAnggota(); break;
            case 6: pindahAnggota(); break;
            case 7: hapusAnggota(daftarTugas); break;
            case 8: hapusDivisiKosong(); break;
            case 0: cout << "Kembali ke Dashboard.\n"; break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}

void hapusSemuaDivisi() {
    Divisi* div = headDivisi;

    while (div != nullptr) {
        Anggota* anggota = div->firstAnggota;
        while (anggota != nullptr) {
            Anggota* hapusAnggota = anggota;
            anggota = anggota->next;
            delete hapusAnggota;
        }

        Divisi* hapusDivisi = div;
        div = div->next;
        delete hapusDivisi;
    }

    headDivisi = nullptr;
    tailDivisi = nullptr;
}

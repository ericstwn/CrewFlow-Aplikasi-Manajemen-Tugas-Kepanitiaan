#include <iostream>
#include <fstream>
#include <limits>
#include <string>
#include "data.h"
#include "Anggota.h"
#include "Tugas.h"
#include "Queue.h"
#include "Menu.h"
#include "searching.h"

using namespace std;

static NodeAkun* headAkun = nullptr;
static NodeAkun* tailAkun = nullptr;

static ListTugas daftarTugas{};
static Queue antreanTugas{};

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

bool simpanAkun(string username, string password)
{
    ofstream file("akun.txt", ios::app);

    if (!file.is_open())
    {
        cout << "File akun.txt gagal dibuka!\n";
        return false;
    }

    file << username << "|" << password << endl;

    bool berhasil = file.good();
    file.close();

    return berhasil;
}

void bacaDataAkun()
{
    ifstream file("akun.txt");

    if (!file.is_open())
    {
        cout << "File akun.txt tidak ditemukan!\n";
        return;
    }

    string username, password;
    int jumlahAkun = 0;

    while (getline(file, username, '|') && getline(file, password))
    {
        tambahAkunMemori(username, password);
        jumlahAkun++;
    }

    file.close();

    cout << "Berhasil memuat " << jumlahAkun << " akun.\n";
}

bool usernameTerdaftar(const string& username) {
    for (NodeAkun* cur = headAkun; cur != nullptr; cur = cur->next) {
        if (cur->data.username == username) return true;
    }
    return false;
}

bool validasiLogin(const string& username, const string& password) {
    for (NodeAkun* cur = headAkun; cur != nullptr; cur = cur->next) {
        if (cur->data.username == username && cur->data.password == password) {
            return true;
        }
    }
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
            case 1:
                menuAnggota(daftarTugas);
                break;
            case 2:
                menuTugas(daftarTugas, antreanTugas);
                break;
            case 3:
                cout << "Fitur Manajemen Jadwal belum tersedia.\n";
                break;
            case 4:
                menuAntrean(daftarTugas, antreanTugas);
                break;
            case 5:
                menuSearching(daftarSeraching);
                break;
            case 6:
                cout << "Fitur Riwayat Kerja / Stack belum tersedia.\n";
                break;
            case 7:
                cout << "Fitur Notifikasi Tugas belum tersedia.\n";
                break;
            case 8:
                cout << "Berhasil Logout.\n";
                return 1;
            case 9:
                cout << "Terima kasih sudah menggunakan CrewFlow.\n";
                return 0;
            default:
                cout << "Pilihan tidak valid.\n";
        }
    } while (true);
}

}

int main() {
    int pilihan = -1;
    bool programBerjalan = true;

    initListTugas(daftarTugas);
    initQueue(antreanTugas);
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
    kosongkanQueue(antreanTugas);
    hapusSemuaTugas(daftarTugas);
    hapusSemuaDivisi();
    hapusSemuaAkun();

    return 0;
}

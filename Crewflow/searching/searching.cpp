#include "Searching.h"
#include "Sorting.h"   // berisi toLower, bacaString, bacaInt, tugasKeVector
#include "Tugas.h"
#include "Anggota.h"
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

// ===== BST: ID lebih kecil -> kiri, lebih besar -> kanan =====
static NodeBST* buatNodeBST(NodeTugas* tugas) {
    NodeBST* baru = new NodeBST;
    baru->id = tugas->data.id;
    baru->nama = tugas->data.nama;
    baru->ptrTugas = tugas;
    baru->left = nullptr;
    baru->right = nullptr;
    return baru;
}

NodeBST* insertBST(NodeBST* root, NodeTugas* tugas) {
    if (tugas == nullptr) return root;
    if (root == nullptr) return buatNodeBST(tugas);
    if (tugas->data.id < root->id)
        root->left = insertBST(root->left, tugas);
    else if (tugas->data.id > root->id)
        root->right = insertBST(root->right, tugas);
    return root;
}

NodeBST* buatBST(const ListTugas& daftarTugas) {
    NodeBST* root = nullptr;
    for (NodeTugas* p = daftarTugas.head; p != nullptr; p = p->next)
        root = insertBST(root, p);
    return root;
}

NodeBST* cariBST(NodeBST* root, int id) {
    if (root == nullptr) return nullptr;
    if (id == root->id) return root;
    if (id < root->id) return cariBST(root->left, id);
    return cariBST(root->right, id);
}

void tampilkanBSTInOrder(NodeBST* root) {
    if (root == nullptr) return;
    tampilkanBSTInOrder(root->left);
    if (root->ptrTugas != nullptr)
        tampilkanBarisTugas(root->ptrTugas->data);
    tampilkanBSTInOrder(root->right);
}

void hapusBST(NodeBST* root) {
    if (root == nullptr) return;
    hapusBST(root->left);
    hapusBST(root->right);
    delete root;
}

// ===== Pencarian =====
static void cariAnggota() {
    cout << "\n=== PENCARIAN ANGGOTA ===\n";
    string nim = bacaString("Masukkan NIM anggota: ");
    string nama, divisi;
    if (cariAnggotaByNim(nim, nama, divisi)) {
        cout << "\nAnggota ditemukan!\n";
        cout << "NIM   : " << nim << "\n";
        cout << "Nama  : " << nama << "\n";
        cout << "Divisi: " << divisi << "\n";
    } else {
        cout << "\nAnggota dengan NIM " << nim << " tidak ditemukan.\n";
    }
}

static void cariTugasBST(NodeBST* root) {
    cout << "\n=== PENCARIAN TUGAS DENGAN BST ===\n";
    int id = bacaInt("Masukkan ID tugas: ", 1, 1000000);
    NodeBST* hasil = cariBST(root, id);
    if (hasil == nullptr || hasil->ptrTugas == nullptr) {
        cout << "\nTugas dengan ID " << id << " tidak ditemukan.\n";
    } else {
        cout << "\nTugas ditemukan!\n";
        tampilkanDetailTugas(hasil->ptrTugas->data);
    }
}

// Linear search berdasarkan nama tugas
static void cariTugasNama(const ListTugas& daftarTugas) {
    cout << "\n=== PENCARIAN TUGAS BERDASARKAN NAMA ===\n";
    string kunci = bacaString("Masukkan nama tugas (boleh sebagian): ");
    vector<Tugas> vt = tugasKeVector(daftarTugas);
    vector<int> idx = linearSearch(vt, [&](const Tugas &t) { return mengandung(t.nama, kunci); });
    vector<Tugas> hasil;
    for (int i : idx) hasil.push_back(vt[i]);
    tampilTugas(hasil);
}

// ===== Filter =====
static void menuFilter(const ListTugas& daftarTugas) {
    int pilihan;
    do {
        cout << "\n=== FILTER TUGAS ===\n"
             << "1. Berdasarkan status\n"
             << "2. Berdasarkan prioritas\n"
             << "3. Berdasarkan divisi\n"
             << "4. Berdasarkan penanggung jawab\n"
             << "0. Kembali\n";
        pilihan = bacaInt("Pilih menu: ", 0, 4);
        if (pilihan == 0) break;

        vector<Tugas> vt = tugasKeVector(daftarTugas);
        if (pilihan == 1) {
            int k = bacaInt("Status (1=Pending 2=In Progress 3=Done): ", 1, 3);
            string st = (k == 1) ? STATUS_PENDING : (k == 2) ? STATUS_IN_PROGRESS : STATUS_DONE;
            tampilTugas(saring(vt, [&](const Tugas &t) { return t.status == st; }));
        } else if (pilihan == 2) {
            int pr = bacaInt("Prioritas (1=Tinggi 2=Sedang 3=Rendah): ", 1, 3);
            tampilTugas(saring(vt, [&](const Tugas &t) { return t.prioritas == pr; }));
        } else if (pilihan == 3) {
            string kunci = bacaString("Divisi: ");
            tampilTugas(saring(vt, [&](const Tugas &t) { return mengandung(t.divisi, kunci); }));
        } else {
            string kunci = bacaString("Penanggung jawab: ");
            tampilTugas(saring(vt, [&](const Tugas &t) { return mengandung(t.penanggungJawab, kunci); }));
        }
    } while (pilihan != 0);
}

// ===== Menu utama Searching =====
void menuPencarianFilter(const ListTugas& daftarTugas) {
    // BST dibuat dari DLL tiap menu dibuka, supaya perubahan data ikut terbaca
    NodeBST* root = buatBST(daftarTugas);
    int pilihan;

    do {
        cout << "\n================================\n";
        cout << "       SEARCHING CREWFLOW\n";
        cout << "================================\n";
        cout << "1. Cari anggota berdasarkan NIM\n";
        cout << "2. Cari tugas berdasarkan ID (BST)\n";
        cout << "3. Tampilkan tugas urut ID (Inorder BST)\n";
        cout << "4. Cari tugas berdasarkan nama\n";
        cout << "5. Filter tugas\n";
        cout << "0. Kembali\n";
        cout << "================================\n";

        pilihan = bacaInt("Pilih menu: ", 0, 5);

        switch (pilihan) {
            case 1: cariAnggota(); break;
            case 2: cariTugasBST(root); break;
            case 3:
                if (root == nullptr) {
                    cout << "Belum ada data tugas.\n";
                } else {
                    cout << "\n=== DATA TUGAS (INORDER BST) ===\n";
                    tampilkanHeaderTugas();
                    tampilkanBSTInOrder(root);
                }
                break;
            case 4: cariTugasNama(daftarTugas); break;
            case 5: menuFilter(daftarTugas); break;
            case 0: cout << "Kembali ke Dashboard.\n"; break;
        }
    } while (pilihan != 0);

    hapusBST(root);
}
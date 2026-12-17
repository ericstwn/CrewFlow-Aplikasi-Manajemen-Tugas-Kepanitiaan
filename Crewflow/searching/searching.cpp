
#include "Searching.h"
<<<<<<< HEAD
#include "Anggota.h"
#include "Tugas.h"
=======
#include "Sorting.h"
#include "Tugas.h"
#include "Anggota.h"
>>>>>>> 631cffebe18cfc47ffeb9f07ce52c579e5212c9f
#include "utils.h"
#include <iostream>
#include <string>

using namespace std;

static NodeBST* buatNodeBST(NodeTugas* tugas)
{
    NodeBST* baru = new NodeBST;

    baru->id = tugas->data.id;
    baru->nama = tugas->data.nama;
    baru->ptrTugas = tugas;

    baru->left = nullptr;
    baru->right = nullptr;

    return baru;
}

<<<<<<< HEAD
// =====================================================
// INSERT BST
// ID lebih kecil -> kiri
// ID lebih besar -> kanan
// =====================================================

NodeBST* insertBST(NodeBST* root, NodeTugas* tugas)
{
    if (tugas == nullptr)
        return root;

    if (root == nullptr)
        return buatNodeBST(tugas);

    if (tugas->data.id < root->id)
    {
        root->left = insertBST(root->left, tugas);
    }
    else if (tugas->data.id > root->id)
    {
        root->right = insertBST(root->right, tugas);
    }

    return root;
}

// =====================================================
// MEMBANGUN BST DARI DOUBLY LINKED LIST
// =====================================================

NodeBST* buatBST(const ListTugas& daftarTugas)
{
    NodeBST* root = nullptr;

    NodeTugas* bantu = daftarTugas.head;

    while (bantu != nullptr)
    {
        root = insertBST(root, bantu);
        bantu = bantu->next;
    }

    return root;
}

// =====================================================
// SEARCH BST BERDASARKAN ID
// =====================================================

NodeBST* cariBST(NodeBST* root, int id)
{
    if (root == nullptr)
        return nullptr;

    if (id == root->id)
        return root;

    if (id < root->id)
        return cariBST(root->left, id);

    return cariBST(root->right, id);
}

// =====================================================
// TAMPILKAN BST DENGAN INORDER TRAVERSAL
// =====================================================

void tampilkanBSTInOrder(NodeBST* root)
{
    if (root == nullptr)
        return;

    tampilkanBSTInOrder(root->left);

    if (root->ptrTugas != nullptr)
        tampilkanBarisTugas(root->ptrTugas->data);

    tampilkanBSTInOrder(root->right);
}

// =====================================================
// MENGHAPUS SELURUH NODE BST
// =====================================================

void hapusBST(NodeBST* root)
{
    if (root == nullptr)
        return;

    hapusBST(root->left);
    hapusBST(root->right);

    delete root;
}

// =====================================================
// MENU PENCARIAN ANGGOTA
// =====================================================

static void cariAnggota()
{
    cout << "\n=== PENCARIAN ANGGOTA ===\n";

    string nim = bacaString("Masukkan NIM anggota: ");

    string nama;
    string divisi;

    if (cariAnggotaByNim(nim, nama, divisi))
    {
        cout << "\nAnggota ditemukan!\n";
        cout << "NIM   : " << nim << "\n";
        cout << "Nama  : " << nama << "\n";
        cout << "Divisi: " << divisi << "\n";
    }
    else
    {
        cout << "\nAnggota dengan NIM " << nim << " tidak ditemukan.\n";
    }
}

// =====================================================
// MENU PENCARIAN TUGAS BERDASARKAN ID (BST)
// =====================================================

static void cariTugasBST(NodeBST* root)
{
    cout << "\n=== PENCARIAN TUGAS DENGAN BST ===\n";

    int id = bacaInt("Masukkan ID tugas: ", 1, 1000000);

    NodeBST* hasil = cariBST(root, id);

    if (hasil == nullptr)
    {
        cout << "\nTugas dengan ID " << id << " tidak ditemukan.\n";
    }
    else
    {
        cout << "\nTugas ditemukan!\n";

        if (hasil->ptrTugas != nullptr)
            tampilkanDetailTugas(hasil->ptrTugas->data);
    }
}

// =====================================================
// PENCARIAN TUGAS BERDASARKAN NAMA (LINEAR SEARCH)
// =====================================================

static void cariTugasNama(const ListTugas& daftarTugas)
{
    cout << "\n=== PENCARIAN TUGAS BERDASARKAN NAMA ===\n";

    string kunci = toLower(bacaString("Masukkan nama tugas: "));

    bool ditemukan = false;

    NodeTugas* bantu = daftarTugas.head;

    while (bantu != nullptr)
    {
        string nama = toLower(bantu->data.nama);

        if (nama.find(kunci) != string::npos)
        {
            if (!ditemukan)
            {
                tampilkanHeaderTugas();
                ditemukan = true;
            }

            tampilkanBarisTugas(bantu->data);
        }

        bantu = bantu->next;
    }

    if (!ditemukan)
        cout << "Tugas tidak ditemukan.\n";
}

// =====================================================
// FILTER TUGAS BERDASARKAN STATUS
// =====================================================

static void filterStatus(const ListTugas& daftarTugas)
{
    cout << "\n=== FILTER STATUS TUGAS ===\n";
    cout << "1. Pending\n";
    cout << "2. In Progress\n";
    cout << "3. Done\n";

    int pilihan = bacaInt("Pilih status: ", 1, 3);

    string status;

    if (pilihan == 1)
        status = STATUS_PENDING;
    else if (pilihan == 2)
        status = STATUS_IN_PROGRESS;
    else
        status = STATUS_DONE;

    bool ditemukan = false;

    for (NodeTugas* bantu = daftarTugas.head;
         bantu != nullptr;
         bantu = bantu->next)
    {
        if (bantu->data.status == status)
        {
            if (!ditemukan)
            {
                tampilkanHeaderTugas();
                ditemukan = true;
            }

            tampilkanBarisTugas(bantu->data);
=======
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
>>>>>>> 631cffebe18cfc47ffeb9f07ce52c579e5212c9f
        }
    }

    if (!ditemukan)
        cout << "Tidak ada tugas dengan status tersebut.\n";
}

<<<<<<< HEAD
// =====================================================
// FILTER TUGAS BERDASARKAN PRIORITAS
// =====================================================

static void filterPrioritas(const ListTugas& daftarTugas)
{
    cout << "\n=== FILTER PRIORITAS TUGAS ===\n";
    cout << "1. Tinggi\n";
    cout << "2. Sedang\n";
    cout << "3. Rendah\n";

    int pilihan = bacaInt("Pilih prioritas: ", 1, 3);

    int prioritas;

    if (pilihan == 1)
        prioritas = PRIORITAS_TINGGI;
    else if (pilihan == 2)
        prioritas = PRIORITAS_SEDANG;
    else
        prioritas = PRIORITAS_RENDAH;

    bool ditemukan = false;

    for (NodeTugas* bantu = daftarTugas.head; bantu != nullptr; bantu = bantu->next)
    {
        if (bantu->data.prioritas == prioritas)
        {
            if (!ditemukan)
            {
                tampilkanHeaderTugas();
                ditemukan = true;
            }

            tampilkanBarisTugas(bantu->data);
=======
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
>>>>>>> 631cffebe18cfc47ffeb9f07ce52c579e5212c9f
        }
    }

    if (!ditemukan)
        cout << "Tidak ada tugas dengan prioritas tersebut.\n";
}

<<<<<<< HEAD
// =====================================================
// FILTER BERDASARKAN PENANGGUNG JAWAB
// =====================================================

static void filterPenanggungJawab(const ListTugas& daftarTugas)
{
    cout << "\n=== FILTER PENANGGUNG JAWAB ===\n";

    string kunci = toLower(
        bacaString("Masukkan nama penanggung jawab: ")
    );

    bool ditemukan = false;

    for (NodeTugas* bantu = daftarTugas.head; bantu != nullptr; bantu = bantu->next)
    {
        string namaPJ = toLower(bantu->data.penanggungJawab);

        if (namaPJ.find(kunci) != string::npos)
        {
            if (!ditemukan)
            {
                tampilkanHeaderTugas();
                ditemukan = true;
            }

            tampilkanBarisTugas(bantu->data);
        }
=======
void menuPencarianFilter(const ListTugas &daftarTugas) {
    while (true) {
        cout << "\n=== PENCARIAN & FILTER ===\n1. Pencarian\n2. Filter\n0. Kembali\n";
        int p = bacaInt("Pilih: ", 0, 2);
        if (p == 0) return;
        if (p == 1) menuPencarian(daftarTugas);
        else menuFilter(daftarTugas);
>>>>>>> 631cffebe18cfc47ffeb9f07ce52c579e5212c9f
    }

    if (!ditemukan)
        cout << "Tugas tidak ditemukan.\n";
}

// =====================================================
// MENU FILTER
// =====================================================

static void menuFilter(const ListTugas& daftarTugas)
{
    int pilihan;

    do
    {
        cout << "\n=== FILTER TUGAS ===\n";
        cout << "1. Filter berdasarkan status\n";
        cout << "2. Filter berdasarkan prioritas\n";
        cout << "3. Filter berdasarkan penanggung jawab\n";
        cout << "0. Kembali\n";

        pilihan = bacaInt("Pilih menu: ", 0, 3);

        switch (pilihan)
        {
            case 1:
                filterStatus(daftarTugas);
                break;

            case 2:
                filterPrioritas(daftarTugas);
                break;

            case 3:
                filterPenanggungJawab(daftarTugas);
                break;

            case 0:
                break;
        }

    } while (pilihan != 0);
}

// =====================================================
// MENU UTAMA SEARCHING DAN FILTER
// =====================================================

void menuPencarianFilter(const ListTugas& daftarTugas)
{
    // BST dibuat dari DLL setiap kali menu dibuka.
    // Dengan demikian, perubahan data tugas akan ikut terbaca.
    NodeBST* root = buatBST(daftarTugas);

    int pilihan;

    do
    {
        cout << "\n================================\n";
        cout << "       SEARCHING CREWFLOW\n";
        cout << "================================\n";
        cout << "1. Cari anggota berdasarkan NIM\n";
        cout << "2. Cari tugas berdasarkan ID (BST)\n";
        cout << "3. Tampilkan tugas berdasarkan ID (Inorder BST)\n";
        cout << "4. Cari tugas berdasarkan nama\n";
        cout << "5. Filter tugas\n";
        cout << "0. Kembali\n";
        cout << "================================\n";

        pilihan = bacaInt("Pilih menu: ", 0, 5);

        switch (pilihan)
        {
            case 1:
                cariAnggota();
                break;

            case 2:
                cariTugasBST(root);
                break;

            case 3:
                if (root == nullptr)
                {
                    cout << "Belum ada data tugas.\n";
                }
                else
                {
                    cout << "\n=== DATA TUGAS (INORDER BST) ===\n";
                    tampilkanHeaderTugas();
                    tampilkanBSTInOrder(root);
                }
                break;

            case 4:
                cariTugasNama(daftarTugas);
                break;

            case 5:
                menuFilter(daftarTugas);
                break;

            case 0:
                cout << "Kembali ke Dashboard.\n";
                break;
        }

    } while (pilihan != 0);
    hapusBST(root);
}

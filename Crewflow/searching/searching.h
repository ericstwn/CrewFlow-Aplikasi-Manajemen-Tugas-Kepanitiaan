#ifndef SEARCHING_H
#define SEARCHING_H

#include <vector>
#include <string>
#include "data.h"
using namespace std;

// Linear search: mengembalikan indeks semua elemen yang cocok
template <typename T, typename Pred>
vector<int> linearSearch(const vector<T> &a, Pred cocok) {
    vector<int> hasil;
    for (int i = 0; i < (int)a.size(); i++)
        if (cocok(a[i])) hasil.push_back(i);
    return hasil;
}

// Filter: ambil semua elemen yang memenuhi syarat
template <typename T, typename Pred>
vector<T> saring(const vector<T> &a, Pred cocok) {
    vector<T> hasil;
    for (const T &x : a)
        if (cocok(x)) hasil.push_back(x);
    return hasil;
}

// ---- BST (kunci: id tugas) ----
NodeBST* insertBST(NodeBST* root, NodeTugas* tugas);
NodeBST* buatBST(const ListTugas& daftarTugas);
NodeBST* cariBST(NodeBST* root, int id);
void tampilkanBSTInOrder(NodeBST* root);
void hapusBST(NodeBST* root);

// Menu utama Searching & Filter
void menuPencarianFilter(const ListTugas& daftarTugas);

#endif
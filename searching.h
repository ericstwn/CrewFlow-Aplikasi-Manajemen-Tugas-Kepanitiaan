
#ifndef SEARCHING_H
#define SEARCHING_H
#include "data.h"

NodeBST* buatBST(const ListTugas& daftarTugas);
NodeBST* insertBST(NodeBST* root, NodeTugas* tugas);
NodeBST* cariBST(NodeBST* root, int id);
void tampilkanBSTInOrder(NodeBST* root);
void hapusBST(NodeBST* root);
void menuPencarianFilter(const ListTugas& daftarTugas);

#endif

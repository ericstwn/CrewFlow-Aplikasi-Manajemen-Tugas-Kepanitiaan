#ifndef TUGAS_H
#define TUGAS_H

#include <string>
#include "data.h"

void initListTugas(ListTugas &list);
bool isEmptyTugas(const ListTugas &list);
int buatIdTugas();

void tambahTugas(ListTugas &list, const Tugas &data);
NodeTugas* cariTugasById(const ListTugas &list, int id);
bool editTugas(ListTugas &list, int id, const Tugas &dataBaru);
bool hapusTugas(ListTugas &list, int id, Tugas &dataDihapus);
void hapusSemuaTugas(ListTugas &list);

void tampilkanTugas(const ListTugas &list);
void tampilkanTugasMundur(const ListTugas &list);
void tampilkanDetailTugas(const Tugas &t);
void tampilkanHeaderTugas();
void tampilkanBarisTugas(const Tugas &t);
std::string teksPrioritas(int prioritas);

#endif

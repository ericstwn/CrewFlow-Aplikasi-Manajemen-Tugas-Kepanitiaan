#ifndef ANGGOTA_H
#define ANGGOTA_H
using namespace std;

#include "data.h"
#include <string>

bool cariAnggotaByNim(const string &nim, string &nama, string &namaDivisi);
void menuAnggota(const ListTugas& daftarTugas);
void hapusSemuaDivisi();

#endif

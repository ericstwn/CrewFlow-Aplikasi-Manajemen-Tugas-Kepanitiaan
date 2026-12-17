#ifndef JADWAL_H
#define JADWAL_H

#include <string>
using namespace std;

struct Jadwal {
    int id;
    string jenis;            // Rapat / Briefing / Gladi Bersih / Hari-H Acara / Lainnya
    string namaKegiatan;
    string tanggal;          // DD-MM-YYYY
    string waktu;            // HH:MM
    string lokasi;
    string penanggungJawab;  // NIM anggota
    string divisi;           // Otomatis dari data anggota
    string status;           // Terjadwal / Berlangsung / Selesai / Dibatalkan
    string keterangan;
};

struct NodeJadwal {
    Jadwal data;
    NodeJadwal* prev;
    NodeJadwal* next;
};

struct ListJadwal {
    NodeJadwal* head;
    NodeJadwal* tail;
    int jumlah;
};

void initListJadwal(ListJadwal& list);
bool isEmptyJadwal(const ListJadwal& list);
int buatIdJadwal();

void tambahJadwal(ListJadwal& list, const Jadwal& data);
NodeJadwal* cariJadwalById(const ListJadwal& list, int id);
bool editJadwal(ListJadwal& list, int id, const Jadwal& dataBaru);
bool hapusJadwal(ListJadwal& list, int id, Jadwal& dataDihapus);
void hapusSemuaJadwal(ListJadwal& list);

void tampilkanHeaderJadwal();
void tampilkanBarisJadwal(const Jadwal& j);
void tampilkanJadwal(const ListJadwal& list);
void tampilkanDetailJadwal(const Jadwal& j);

void menuJadwal(ListJadwal& list);

#endif
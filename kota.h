#ifndef KOTA_H
#define KOTA_H

#include "jalan.h" // Include ADT Child

// Struktur Data Relasi (Child di dalam Parent)
typedef struct ElmRelasi *adrRelasi;

struct ElmRelasi {
    adrJalan nextJalan; // Pointer ke node Jalan
    adrRelasi next;
};

struct ListRelasi {
    adrRelasi first;
};

// Struktur Data Kota
struct InfotypeKota {
    string namaKota;
    int kodePos;
    float luasWilayah;
};

typedef struct ElmKota *adrKota;

struct ElmKota {
    InfotypeKota info;
    ListRelasi relasi; // List Relasi
    adrKota next;
};

struct ListKota {
    adrKota first;
};

// Primitif Relasi
void createListRelasi(ListRelasi &L);
adrRelasi alokasiRelasi(adrJalan P_Jalan);
void insertRelasi(ListRelasi &L, adrRelasi R);
void deleteRelasi(ListRelasi &L, adrRelasi &R, string namaJalan);

// Primitif Kota
void createListKota(ListKota &L);
adrKota alokasiKota(string nama, int pos, float luas);
void insertFirstKota(ListKota &L, adrKota P);
void deleteFirstKota(ListKota &L, adrKota &P);
adrKota findKota(ListKota L, string nama);
void hapusKota(ListKota &LK, string namaKota);

// Fungsionalitas Kompleks (Relasi & Global)
void hubungkanKotaJalan(ListKota &LK, ListJalan LJ, string namaKota, string namaJalan);
void putusRelasi(ListKota &LK, string namaKota, string namaJalan);
void printAllData(ListKota LK);
void cariJalanDiKota(ListKota LK, string namaKota, string namaJalan);
void hitungJalanDiKota(ListKota LK, string namaKota);
void showKotaByTipeJalan(ListKota LK, string tipe);

// Fungsi Spesial: Menghapus jalan secara global dan membersihkan relasi di semua kota
void hapusJalanGlobal(ListKota &LK, ListJalan &LJ, string namaJalan);

#endif
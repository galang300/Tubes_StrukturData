#ifndef JALAN_H
#define JALAN_H

#include <iostream>
#include <string>
using namespace std;

// Definisi Struktur Data
struct InfotypeJalan {
    string namaJalan;
    string tipeJalan; // toll, fly-over, jalan utama, dll
    int lebarJalan;   // meter
};

typedef struct ElmJalan *adrJalan;

struct ElmJalan {
    InfotypeJalan info;
    adrJalan next;
    adrJalan prev;
};

struct ListJalan {
    adrJalan first;
    adrJalan last;
};

// Primitif
void createListJalan(ListJalan &L);
adrJalan alokasiJalan(string nama, string tipe, int lebar);
void insertLastJalan(ListJalan &L, adrJalan P);
void deleteLastJalan(ListJalan &L, adrJalan &P);
void deleteSpecificJalan(ListJalan &L, adrJalan P); // Tambahan untuk hapus global
adrJalan findJalan(ListJalan L, string nama);
void showAllJalan(ListJalan L);

#endif
#include "jalan.h"

void createListJalan(ListJalan &L) {
    L.first = NULL;
    L.last = NULL;
}

adrJalan alokasiJalan(string nama, string tipe, int lebar) {
    adrJalan P = new ElmJalan;
    P->info.namaJalan = nama;
    P->info.tipeJalan = tipe;
    P->info.lebarJalan = lebar;
    P->next = NULL;
    P->prev = NULL;
    return P;
}

void insertLastJalan(ListJalan &L, adrJalan P) {
    if (L.first == NULL) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void deleteLastJalan(ListJalan &L, adrJalan &P) {
    P = L.last;
    if (L.first == NULL) {
        return; 
    }
    if (L.first == L.last) {
        L.first = NULL;
        L.last = NULL;
    } else {
        L.last = L.last->prev;
        L.last->next = NULL;
        P->prev = NULL;
    }
}

// Menghapus node spesifik (di tengah/depan/belakang) untuk keperluan global
void deleteSpecificJalan(ListJalan &L, adrJalan P) {
    if (P == NULL) return;
    
    if (P == L.first && P == L.last) { // Satu elemen
        L.first = NULL;
        L.last = NULL;
    } else if (P == L.first) { // Depan
        L.first = P->next;
        L.first->prev = NULL;
    } else if (P == L.last) { // Belakang
        L.last = P->prev;
        L.last->next = NULL;
    } else { // Tengah
        P->prev->next = P->next;
        P->next->prev = P->prev;
    }
    P->next = NULL;
    P->prev = NULL;
}

adrJalan findJalan(ListJalan L, string nama) {
    adrJalan P = L.first;
    while (P != NULL) {
        if (P->info.namaJalan == nama) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

void showAllJalan(ListJalan L) {
    cout << "\n=== DAFTAR JALAN (DLL) ===\n";
    adrJalan P = L.first;
    if (P == NULL) cout << "(Kosong)" << endl;
    while (P != NULL) {
        cout << "- " << P->info.namaJalan 
             << " (" << P->info.tipeJalan << ", " << P->info.lebarJalan << "m)" << endl;
        P = P->next;
    }
}
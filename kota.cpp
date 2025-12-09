#include "kota.h"

// === IMPLEMENTASI RELASI ===
void createListRelasi(ListRelasi &L) {
    L.first = NULL;
}

adrRelasi alokasiRelasi(adrJalan P_Jalan) {
    adrRelasi R = new ElmRelasi;
    R->nextJalan = P_Jalan;
    R->next = NULL;
    return R;
}

void insertRelasi(ListRelasi &L, adrRelasi R) {
    R->next = L.first;
    L.first = R;
}

void deleteRelasi(ListRelasi &L, adrRelasi &R, string namaJalan) {
    adrRelasi P = L.first;
    adrRelasi prev = NULL;
    R = NULL;
    while (P != NULL) {
        if (P->nextJalan->info.namaJalan == namaJalan) {
            R = P;
            if (prev == NULL) { 
                L.first = P->next;
            } else {
                prev->next = P->next;
            }
            R->next = NULL;
            return;
        }
        prev = P;
        P = P->next;
    }
}

// === IMPLEMENTASI KOTA ===
void createListKota(ListKota &L) {
    L.first = NULL;
}

adrKota alokasiKota(string nama, int pos, float luas) {
    adrKota P = new ElmKota;
    P->info.namaKota = nama;
    P->info.kodePos = pos;
    P->info.luasWilayah = luas;
    createListRelasi(P->relasi); 
    P->next = NULL;
    return P;
}

void insertFirstKota(ListKota &L, adrKota P) {
    P->next = L.first;
    L.first = P;
}

void deleteFirstKota(ListKota &L, adrKota &P) {
    P = L.first;
    if (L.first != NULL) {
        L.first = L.first->next;
        P->next = NULL;
        
        // Dealokasi semua relasi
        adrRelasi R = P->relasi.first;
        while (R != NULL) {
            adrRelasi temp = R;
            R = R->next;
            delete temp;
        }
    }
}

adrKota findKota(ListKota L, string nama) {
    adrKota P = L.first;
    while (P != NULL) {
        if (P->info.namaKota == nama) return P;
        P = P->next;
    }
    return NULL;
}

void hapusKota(ListKota &LK, string namaKota) {
    adrKota P = LK.first;
    adrKota prev = NULL;
    bool found = false;

    while (P != NULL && !found) {
        if (P->info.namaKota == namaKota) {
            found = true;
        } else {
            prev = P;
            P = P->next;
        }
    }

    if (found) {
        if (P == LK.first) {
            adrKota temp;
            deleteFirstKota(LK, temp);
        } else {
            prev->next = P->next;
            // Bersihkan relasi manual
            adrRelasi R = P->relasi.first;
            while (R != NULL) {
                adrRelasi tempR = R;
                R = R->next;
                delete tempR;
            }
            delete P;
        }
        cout << "Kota " << namaKota << " berhasil dihapus." << endl;
    } else {
        cout << "Kota tidak ditemukan." << endl;
    }
}

// === IMPLEMENTASI FUNGSIONALITAS ===

void hubungkanKotaJalan(ListKota &LK, ListJalan LJ, string namaKota, string namaJalan) {
    adrKota P_Kota = findKota(LK, namaKota);
    adrJalan P_Jalan = findJalan(LJ, namaJalan);

    if (P_Kota != NULL && P_Jalan != NULL) {
        // Cek duplikasi
        adrRelasi cek = P_Kota->relasi.first;
        while(cek != NULL) {
            if(cek->nextJalan == P_Jalan) {
                cout << "Relasi sudah ada!" << endl;
                return;
            }
            cek = cek->next;
        }
        adrRelasi R = alokasiRelasi(P_Jalan);
        insertRelasi(P_Kota->relasi, R);
        cout << "Berhasil menghubungkan." << endl;
    } else {
        cout << "Kota atau Jalan tidak ditemukan." << endl;
    }
}

void putusRelasi(ListKota &LK, string namaKota, string namaJalan) {
    adrKota P = findKota(LK, namaKota);
    if (P != NULL) {
        adrRelasi R;
        deleteRelasi(P->relasi, R, namaJalan);
        if (R != NULL) {
            delete R;
            cout << "Relasi diputus." << endl;
        } else cout << "Relasi tidak ditemukan." << endl;
    } else cout << "Kota tidak ditemukan." << endl;
}

void printAllData(ListKota LK) {
    cout << "\n=== DATA KOTA DAN RELASI JALAN ===" << endl;
    adrKota P = LK.first;
    while (P != NULL) {
        cout << "Kota: " << P->info.namaKota << endl;
        adrRelasi R = P->relasi.first;
        if (R == NULL) cout << "   -> Tidak ada data jalan." << endl;
        while (R != NULL) {
            cout << "   -> Jalan: " << R->nextJalan->info.namaJalan << endl;
            R = R->next;
        }
        cout << "---------------------------" << endl;
        P = P->next;
    }
}

void cariJalanDiKota(ListKota LK, string namaKota, string namaJalan) {
    adrKota P = findKota(LK, namaKota);
    if (P == NULL) return;
    
    adrRelasi R = P->relasi.first;
    bool found = false;
    while (R != NULL) {
        if (R->nextJalan->info.namaJalan == namaJalan) {
            cout << "Ditemukan di " << namaKota << endl;
            found = true;
            break;
        }
        R = R->next;
    }
    if (!found) cout << "Tidak ditemukan di kota ini." << endl;
}

void hitungJalanDiKota(ListKota LK, string namaKota) {
    adrKota P = findKota(LK, namaKota);
    if (P == NULL) return;
    int count = 0;
    adrRelasi R = P->relasi.first;
    while(R != NULL) { count++; R = R->next; }
    cout << "Jumlah jalan: " << count << endl;
}

void showKotaByTipeJalan(ListKota LK, string tipe) {
    cout << "\n=== KOTA DENGAN TIPE JALAN: " << tipe << " ===" << endl;
    adrKota P = LK.first;
    while (P != NULL) {
        adrRelasi R = P->relasi.first;
        while (R != NULL) {
            if (R->nextJalan->info.tipeJalan == tipe) {
                cout << "- " << P->info.namaKota << endl;
                break; // Cukup tampilkan kota sekali
            }
            R = R->next;
        }
        P = P->next;
    }
}

void hapusJalanGlobal(ListKota &LK, ListJalan &LJ, string namaJalan) {
    // 1. Hapus relasi di semua kota
    adrKota P_Kota = LK.first;
    while (P_Kota != NULL) {
        adrRelasi R;
        deleteRelasi(P_Kota->relasi, R, namaJalan);
        if (R != NULL) delete R;
        P_Kota = P_Kota->next;
    }
    // 2. Hapus fisik data jalan
    adrJalan P_Jalan = findJalan(LJ, namaJalan);
    if (P_Jalan != NULL) {
        deleteSpecificJalan(LJ, P_Jalan);
        delete P_Jalan;
        cout << "Jalan Global terhapus." << endl;
    } else {
        cout << "Jalan tidak ditemukan." << endl;
    }
}
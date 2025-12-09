#include <iostream>
#include "kota.h" 
// Tidak perlu include "jalan.h" di sini karena sudah di-include di dalam "kota.h"
// Tapi jika ingin eksplisit boleh: #include "jalan.h"

using namespace std;

int main() {
    ListKota LK;
    ListJalan LJ;
    createListKota(LK);
    createListJalan(LJ);

    int pilihan;
    string s1, s2, s3; 
    int i1; float f1;

    do {
        cout << "\n=== MENU TUGAS BESAR (ADT) ===" << endl;
        cout << "1. Tambah Kota (Insert First)" << endl;
        cout << "2. Tambah Jalan (Insert Last)" << endl;
        cout << "3. Hubungkan Kota dengan Jalan" << endl;
        cout << "4. Tampilkan Semua Data" << endl;
        cout << "5. Cari Jalan di Kota Tertentu" << endl;
        cout << "6. Hapus Jalan dari Kota (Putus Relasi)" << endl;
        cout << "7. Hapus Kota" << endl;
        cout << "8. Hapus Data Jalan (Global)" << endl;
        cout << "9. Hitung Jalan di Kota" << endl;
        cout << "10. Cari Kota berdasarkan Tipe Jalan" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: "; cin >> pilihan;

        switch(pilihan) {
            case 1:
                cout << "Nama Kota: "; cin.ignore(); getline(cin, s1);
                cout << "Kode Pos: "; cin >> i1;
                cout << "Luas: "; cin >> f1;
                insertFirstKota(LK, alokasiKota(s1, i1, f1));
                break;
            case 2:
                cout << "Nama Jalan: "; cin.ignore(); getline(cin, s1);
                cout << "Tipe Jalan: "; getline(cin, s2);
                cout << "Lebar: "; cin >> i1;
                insertLastJalan(LJ, alokasiJalan(s1, s2, i1));
                break;
            case 3:
                cout << "Kota Target: "; cin.ignore(); getline(cin, s1);
                cout << "Jalan Target: "; getline(cin, s2);
                hubungkanKotaJalan(LK, LJ, s1, s2);
                break;
            case 4:
                printAllData(LK);
                showAllJalan(LJ); // Opsional: tampilkan list jalan master juga
                break;
            case 5:
                cout << "Kota: "; cin.ignore(); getline(cin, s1);
                cout << "Jalan: "; getline(cin, s2);
                cariJalanDiKota(LK, s1, s2);
                break;
            case 6:
                cout << "Kota: "; cin.ignore(); getline(cin, s1);
                cout << "Jalan: "; getline(cin, s2);
                putusRelasi(LK, s1, s2);
                break;
            case 7:
                cout << "Hapus Kota: "; cin.ignore(); getline(cin, s1);
                hapusKota(LK, s1);
                break;
            case 8:
                cout << "Hapus Jalan Global: "; cin.ignore(); getline(cin, s1);
                hapusJalanGlobal(LK, LJ, s1);
                break;
            case 9:
                cout << "Kota: "; cin.ignore(); getline(cin, s1);
                hitungJalanDiKota(LK, s1);
                break;
            case 10:
                cout << "Tipe Jalan: "; cin.ignore(); getline(cin, s1);
                showKotaByTipeJalan(LK, s1);
                break;
        }

    } while (pilihan != 0);

    return 0;
}
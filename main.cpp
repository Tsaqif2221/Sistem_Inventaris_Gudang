#include <iostream>
#include "Inventaris.h"
using namespace std;

int main()
{
NodeParent* inventarisGudang;
    createList(inventarisGudang);
    int pilihan;
    string kode, nama, id_batch, tgl, lokasi;
    int stok;

    cout << "--- Memasukkan Data Awal untuk Pengujian ---" << endl;
    insertParent(inventarisGudang, "S001", "Semen Tiga Roda");
    insertParent(inventarisGudang, "P002", "Pipa PVC Rucika");
    insertParent(inventarisGudang, "C003", "Cat Tembok Jotun");

    insertChild(inventarisGudang, "S001", "B-SR-001", "2025-10-01", 100, "RAK-A1");
    insertChild(inventarisGudang, "S001", "B-SR-002", "2025-10-15", 50, "RAK-A2");

    insertChild(inventarisGudang, "P002", "B-PV-A", "2025-09-20", 30, "ZONA-B");
    insertChild(inventarisGudang, "P002", "B-PV-B", "2025-11-05", 25, "ZONA-B");

    cout << "--- Data Awal Selesai ---" << endl << endl;

    do {
        cout << "\n===============================" << endl;
        cout << "    SISTEM INVENTARIS GUDANG     " << endl;
        cout << "===============================" << endl;
        cout << "1. Tambah Jenis Barang (Parent)" << endl;
        cout << "2. Tambah Detail Batch (Child)" << endl;
        cout << "3. Tampilkan Semua Inventaris (Traversal)" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan Anda: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                cout << "Masukkan Kode Barang (ex: K001): "; getline(cin, kode);
                cout << "Masukkan Nama Barang: "; getline(cin, nama);
                insertParent(inventarisGudang, kode, nama);
                break;
            case 2:
                cout << "Kode Barang Parent: "; getline(cin, kode);
                cout << "ID Batch: "; getline(cin, id_batch);
                cout << "Tanggal Masuk (YYYY-MM-DD): "; getline(cin, tgl);
                cout << "Jumlah Stok: "; cin >> stok;
                cout << "Lokasi Rak: "; getline(cin, lokasi);
                insertChild(inventarisGudang, kode, id_batch, tgl, stok, lokasi);
                break;
            case 3:
                displayAll(inventarisGudang);
                break;
            case 0:
                cout << "Program selesai. Sampai jumpa!" << endl;
                break;
            default:
                cout << "Pilihan tidak valid." << endl;
        }
    } while (pilihan != 0);

    return 0;
}
